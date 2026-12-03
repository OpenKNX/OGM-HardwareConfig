#Requires -Version 5.1
<#
Open =
-----+  RegistryCheck
= KNX   2026 OpenKNX - Erkan Colak

FILEPATH: OGM-HardwareConfig/generator/core/RegistryCheck.ps1

.SYNOPSIS
    Device registry: migration proof (-Compare) and the checks across files (-Rules) of Build-DeviceHeaders.ps1.

.DESCRIPTION
    Part of Build-DeviceHeaders.ps1, dot-sourced into its script scope.
    Functions: Get-RegHandFlags, Get-RegMacroMap, Get-RegOwn, Get-RegExpanded, ConvertTo-RegStatements, Get-RegAutoLedInit,
    Compare-RegDevice, Invoke-RegCompare, Get-RegPinUses, Invoke-RegRules.

.NOTES
    AUTHOR : Erkan Colak
    Windows PowerShell 5.1 compatible, pure ASCII.
#>

# ------------------------------------------------------------------------------------------------
# Migration proof (rules.md check 24)
# ------------------------------------------------------------------------------------------------
# @brief Build flags of the hand-written headers: identifiers of #if lines that no header defines and that select no board
function Get-RegHandFlags([string]$HcDir, [string[]]$BoardMacros) {
  $cond = @{}; $defined = @{}
  foreach ($f in @(Get-ChildItem -LiteralPath $HcDir -Recurse -Filter "*.h")) {
    $rel = $f.FullName.Substring($HcDir.Length)
    if ($rel -match '[\\/](Helpers|Generated|Code)[\\/]') { continue }
    foreach ($line in [System.IO.File]::ReadAllLines($f.FullName)) {
      if ($line -match '^\s*#\s*(if|ifdef|ifndef|elif)\b(.*)$') { foreach ($m in [regex]::Matches($Matches[2], '\b[A-Z_][A-Z0-9_]{2,}\b')) { $cond[$m.Value] = $true } }
      elseif ($line -match '^\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)') { $defined[$Matches[1]] = $true }
    }
  }
  return ,@($cond.Keys | Where-Object { -not $defined.ContainsKey($_) -and $BoardMacros -notcontains $_ -and $_ -notmatch '^DEVICE_' -and $_ -ne "defined" } | Sort-Object)
}
# @brief Every #if/#elif/#ifdef/#ifndef line of the hand-written headers with the identifiers of the line and of all
#        conditions around it (a flag belongs to a device when one of these names the board or a macro the board defines)
function Get-RegCondLines([string]$HcDir) {
  $out = New-Object System.Collections.ArrayList
  foreach ($f in @(Get-ChildItem -LiteralPath $HcDir -Recurse -Filter "*.h")) {
    $rel = $f.FullName.Substring($HcDir.Length)
    if ($rel -match '[\\/](Helpers|Generated|Code)[\\/]') { continue }
    $stack = New-Object System.Collections.ArrayList
    foreach ($line in [System.IO.File]::ReadAllLines($f.FullName)) {
      if ($line -match '^\s*#\s*(if|ifdef|ifndef)\b(.*)$') {
        $ids = @([regex]::Matches($Matches[2], '\b[A-Za-z_][A-Za-z0-9_]{2,}\b') | ForEach-Object { $_.Value })
        [void]$stack.Add($ids)
        $all = @(); foreach ($x in $stack) { $all += $x }
        [void]$out.Add(@{ Ids = $ids; Context = $all })
      }
      elseif ($line -match '^\s*#\s*elif\b(.*)$') {
        $ids = @([regex]::Matches($Matches[1], '\b[A-Za-z_][A-Za-z0-9_]{2,}\b') | ForEach-Object { $_.Value })
        # an #elif also depends on the conditions before it in the same chain
        if ($stack.Count) { $stack[$stack.Count - 1] = @($stack[$stack.Count - 1]) + $ids }
        $all = @(); foreach ($x in $stack) { $all += $x }
        [void]$out.Add(@{ Ids = $ids; Context = $all })
      }
      elseif ($line -match '^\s*#\s*endif\b') { if ($stack.Count) { $stack.RemoveAt($stack.Count - 1) } }
    }
  }
  return ,$out
}
function Get-RegDeviceFlags($CondLines, [string[]]$Flags, [string]$Board, $OwnNames) {
  $mine = @{}; $mine[$Board] = $true; foreach ($k in $OwnNames) { $mine[($k -replace '\(\)$', '')] = $true }
  $res = @()
  foreach ($f in $Flags) {
    foreach ($c in $CondLines) {
      if ($c.Ids -notcontains $f) { continue }
      if (@($c.Context | Where-Object { $mine.ContainsKey($_) }).Count -gt 0) { $res += $f; break }
    }
  }
  return ,$res
}
# @brief name -> raw definition of every macro of a translation unit ("NAME" or "NAME()" for a function-like macro)
function Get-RegMacroMap([string]$Source, [string[]]$Defines) {
  $map = @{}
  foreach ($l in (Invoke-Preprocessor -Source $Source -Defines $Defines -MacroList)) {
    if ($l -match '^#define ([A-Za-z_][A-Za-z0-9_]*)(\([^)]*\))?(?: (.*))?$') {
      $name = $Matches[1]; if ($Matches[2]) { $name += "()" }
      $map[$name] = [string]$Matches[3]
    }
  }
  return $map
}
# @brief The macros a board adds or changes against the same unit without a board (both with the same flags)
function Get-RegOwn([string]$Source, [string]$Board, [string[]]$Flags, $BaseCache) {
  $key = $Source + "|" + ($Flags -join ",")
  if (-not $BaseCache.ContainsKey($key)) { $BaseCache[$key] = Get-RegMacroMap $Source $Flags }
  $base = $BaseCache[$key]
  $all = Get-RegMacroMap $Source (@($Board) + $Flags)
  $own = @{}
  foreach ($k in $all.Keys) { if (-not $base.ContainsKey($k) -or $base[$k] -cne $all[$k]) { $own[$k] = $all[$k] } }
  return @{ Own = $own; All = $all }
}
# @brief Fully expanded value of each name (a function-like macro by its call)
function Get-RegExpanded([string]$Source, [string[]]$Defines, [string[]]$Names, [hashtable]$Extra) {
  $lines = @($Source)
  $i = 0; $index = @{}
  foreach ($n in $Names) { $index["E$i"] = $n; $lines += ("@@E{0}@@ {1}" -f $i, $n); $i++ }
  if ($Extra) { foreach ($k in $Extra.Keys) { $index["E$i"] = $k; $lines += ("@@E{0}@@ {1}" -f $i, $Extra[$k]); $i++ } }
  $out = @{}
  foreach ($l in (Invoke-Preprocessor -Source ($lines -join "`n") -Defines $Defines)) {
    if ($l -match '^@@(E\d+)@@ ?(.*)$') { $out[$index[$Matches[1]]] = $Matches[2] }
  }
  return $out
}
# @brief Statements of an expanded function-like macro: split at ; and , outside parentheses, without blanks, comments,
#        do { } while (0) and the openknx.leds. prefix; addLed statements sorted (their order does not matter)
function ConvertTo-RegStatements([string]$Text) {
  # string and char literals are masked, so blanks and parentheses inside them stay as they are
  $lits = New-Object System.Collections.Generic.List[string]
  $t = [regex]::Replace($Text, '"(?:[^"\\]|\\.)*"|''(?:[^''\\]|\\.)*''', { param($m) $lits.Add($m.Value); return ("@L" + ($lits.Count - 1) + "@") })
  $t = ($t -replace '\s+', '')
  $t = $t -replace '^do\{', '' -replace '\}while\(0\);?$', ''
  $t = $t -replace 'openknx\.leds\.addLed\(', 'addLed('
  # one integer or name in parentheses (not a call, not a cast) is that token: GPIO((25), HIGH) = GPIO(25, HIGH), (D9) = D9
  $one = '(?<![A-Za-z0-9_@])\((-?(0[xX][0-9A-Fa-f]+|\d+)|[A-Za-z_][A-Za-z0-9_]*)\)(?=[,;)]|$)'
  while ($t -match $one) { $t = $t -replace $one, '$1' }
  $parts = New-Object System.Collections.Generic.List[string]
  $depth = 0; $cur = New-Object System.Text.StringBuilder
  foreach ($ch in $t.ToCharArray()) {
    if ($ch -eq '(' -or $ch -eq '{') { $depth++ } elseif ($ch -eq ')' -or $ch -eq '}') { $depth-- }
    if (($ch -eq ';' -or $ch -eq ',') -and $depth -eq 0) { if ($cur.Length) { [void]$parts.Add($cur.ToString()) }; [void]$cur.Clear(); continue }
    [void]$cur.Append($ch)
  }
  if ($cur.Length) { [void]$parts.Add($cur.ToString()) }
  # literals back before sorting, so the order of the addLed statements does not depend on the placeholder numbers
  $back = { param([string]$x) [regex]::Replace($x, '@L(\d+)@', { param($m) $lits[[int]$m.Groups[1].Value] }) }
  $all = @($parts | ForEach-Object { & $back $_ })
  $led = @($all | Where-Object { $_ -like 'addLed(*' } | Sort-Object)
  $other = @($all | Where-Object { $_ -notlike 'addLed(*' })
  return (($other + $led) -join ";")
}
# @brief Value of an expanded macro for the comparison: adjacent string literals as one string (C joins them), an integer
#        with or without parentheses as its number, otherwise the text without extra blanks
function ConvertTo-RegValue([string]$Text) {
  $t = $Text.Trim()
  if ($t -match '^("(?:[^"\\]|\\.)*"\s*)+$') { return ("str:" + (([regex]::Matches($t, '"((?:[^"\\]|\\.)*)"') | ForEach-Object { $_.Groups[1].Value }) -join "")) }
  # a cast changes the value ((uint8_t)256 is 0): compared as text, never as a number
  $cast = $t -match '\(\s*(unsigned\s+|signed\s+)?[A-Za-z_][A-Za-z0-9_]*\s*\*?\s*\)\s*[-(0-9A-Za-z_]'
  $u = $t; while ($u -match '^\((.*)\)$') { $u = $Matches[1].Trim() }
  if (-not $cast) {
    if ($u -match '^-\s*(.+)$') { $n = ConvertFrom-CInteger $Matches[1]; if ($null -ne $n) { return ("int:-" + $n) } }
    $n = ConvertFrom-CInteger $t
    if ($null -ne $n) { return ("int:" + $n) }
  }
  # one token in parentheses is that token: (D7) = D7
  while ($t -match '^\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)$') { $t = $Matches[1] }
  # blanks next to punctuation do not change the tokens (12,3 = 12, 3); blanks between two words do; literals stay as they are
  $lits = New-Object System.Collections.Generic.List[string]
  $m = [regex]::Replace($t, '"(?:[^"\\]|\\.)*"|''(?:[^''\\]|\\.)*''', { param($x) $lits.Add($x.Value); return ("@L" + ($lits.Count - 1) + "@") })
  $m = ($m -replace '\s+', ' ') -replace '\s*([,;(){}\[\]])\s*', '$1'
  return ([regex]::Replace($m, '@L(\d+)@', { param($x) $lits[[int]$x.Groups[1].Value] }))
}
# @brief LED_INIT() body the automatic wiring of OGM-Common runs when a header defines none (Led/Manager.cpp:20-50)
function Get-RegAutoLedInit($Names) {
  $s = @()
  if ($Names.ContainsKey("OPENKNX_SERIALLED_ENABLE")) {
    $s += "addLed(new OpenKNX::Led::Serial(PROG_LED_PIN, OPENKNX_SERIALLED_PIN, PROG_LED_COLOR), OpenKNX::Led::LED_TYPE_PROG);"
    foreach ($n in 1..3) { if ($Names.ContainsKey("INFO{0}_LED_PIN" -f $n)) { $s += ("addLed(new OpenKNX::Led::Serial(INFO{0}_LED_PIN, OPENKNX_SERIALLED_PIN, INFO{0}_LED_COLOR), OpenKNX::Led::LED_TYPE_INFO{0});" -f $n) } }
  }
  else {
    $s += "addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG);"
    foreach ($n in 1..3) { if ($Names.ContainsKey("INFO{0}_LED_PIN" -f $n)) { $s += ("addLed(new OpenKNX::Led::GPIO(INFO{0}_LED_PIN, INFO{0}_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO{0});" -f $n) } }
  }
  return ($s -join " ")
}
# @brief One device, one flag set: the differences between the hand-written and the generated header (empty = equal)
# The new side is HardwareConfig.h without an active board, then the board macro, then the generated block: the sections of
# the hand-written headers that belong to no device count the same on both sides (macro REG_COMPARE_BOARD switches it on).
function Compare-RegDevice([string]$Board, [string[]]$Flags, [string]$OldSrc, [string]$NewSrc, $Cache, [string]$Widened = "", $Notes = $null) {
  $diff = New-Object System.Collections.Generic.List[string]
  $o = $null; $n = $null; $oErr = $null; $nErr = $null
  try { $o = Get-RegOwn $OldSrc $Board $Flags $Cache } catch { $oErr = $_.Exception.Message }
  try { $n = Get-RegOwn $NewSrc "REG_COMPARE_BOARD" $Flags $Cache; [void]$n.Own.Remove("REG_COMPARE_BOARD"); [void]$n.All.Remove("REG_COMPARE_BOARD") } catch { $nErr = $_.Exception.Message }
  if ($oErr -or $nErr) {
    # a build flag combination that stops the old build must stop the new one too (#error), and the other way round
    if (-not ($oErr -and $nErr)) { [void]$diff.Add((T "only one side stops: old: {0} / new: {1}" ([string]$oErr) ([string]$nErr))) }
    return $diff
  }
  $names = @($o.Own.Keys + $n.Own.Keys | Sort-Object -Unique)
  $oNames = @{}; foreach ($k in $o.All.Keys) { $oNames[$k -replace '\(\)$', ''] = $true }
  $nNames = @{}; foreach ($k in $n.All.Keys) { $nNames[$k -replace '\(\)$', ''] = $true }
  # LED_INIT on one side only: compare with the automatic wiring on the other side
  $oExtra = @{}; $nExtra = @{}
  if ($o.Own.ContainsKey("LED_INIT()") -and -not $n.Own.ContainsKey("LED_INIT()")) { $nExtra["LED_INIT()"] = Get-RegAutoLedInit $nNames }
  if ($n.Own.ContainsKey("LED_INIT()") -and -not $o.Own.ContainsKey("LED_INIT()")) { $oExtra["LED_INIT()"] = Get-RegAutoLedInit $oNames }
  $oList = @($names | Where-Object { $o.Own.ContainsKey($_) } | ForEach-Object { if ($_ -like '*()') { $_ } else { $_ } })
  $nList = @($names | Where-Object { $n.Own.ContainsKey($_) })
  $oExp = Get-RegExpanded $OldSrc (@($Board) + $Flags) $oList $oExtra
  $nExp = Get-RegExpanded $NewSrc (@("REG_COMPARE_BOARD") + $Flags) $nList $nExtra
  foreach ($k in $names) {
    $inO = $o.Own.ContainsKey($k) -or $oExtra.ContainsKey($k); $inN = $n.Own.ContainsKey($k) -or $nExtra.ContainsKey($k)
    if (-not $inO) { [void]$diff.Add((T "only generated: {0} = {1}" $k $nExp[$k])); continue }
    # the generator writes this macro under #ifndef by the table (ifndef: true), the hand-written header without: a build
    # flag replaces it now; listed as a note, not as a difference
    if (-not $inN -and $k -eq $Widened -and $null -ne $Notes) { [void]$Notes.Add((T "{0}: now overridable by a build flag (hand-written: fixed {1})" $k $oExp[$k])); continue }
    if (-not $inN) { [void]$diff.Add((T "only hand-written: {0} = {1}" $k $oExp[$k])); continue }
    $a = $oExp[$k]; $b = $nExp[$k]
    if ($k -like '*()') { $a = ConvertTo-RegStatements $a; $b = ConvertTo-RegStatements $b }
    else { $a = ConvertTo-RegValue $a; $b = ConvertTo-RegValue $b }
    if ($a -cne $b) { [void]$diff.Add((T "{0}: hand-written {1} / generated {2}" $k $oExp[$k] $nExp[$k])) }
  }
  return $diff
}
function Invoke-RegCompare([string]$Root, $Files, $Devices, [string]$CompilerArg) {
  $inc = [System.IO.Path]::Combine($Root, "include")
  $script:IncludeDirs = @($inc)
  $script:DefaultCompiler = Find-Compiler
  $script:CompilerPath = $script:DefaultCompiler
  Write-Step (T "Preprocessor: {0}" $script:CompilerPath)
  $hc = [System.IO.Path]::Combine($inc, "HardwareConfig")
  $macros = @($Files | ForEach-Object { Get-RegValue $_.Data "deviceMacro" } | Where-Object { $_ })
  # board selectors of the hand-written headers (the guard before DEVICE_HW_ID), so they never count as build flags
  foreach ($f in @(Get-ChildItem -LiteralPath $hc -Recurse -Filter "*.h")) {
    $last = $null
    foreach ($line in [System.IO.File]::ReadAllLines($f.FullName)) {
      if ($line -match '^\s*#\s*(ifdef|(el)?if\s+defined\s*\(?)\s*((DEVICE|OKNXHW|BOARD)_[A-Za-z0-9_]+)') { $last = $Matches[3] }
      elseif ($line -match '^\s*#\s*define\s+DEVICE_HW_ID\s' -and $last) { $macros += $last }
    }
  }
  $flags = Get-RegHandFlags $hc $macros
  Write-Step (T "Build flags of the hand-written headers: {0}" ($flags -join ", "))
  $condLines = Get-RegCondLines $hc
  # names the hand-written headers guard with #ifndef: each is probed for every device that defines it (independent of
  # the overridable list of the device file, so a missing overridable entry shows up as a difference)
  $handIfndef = @{}; $guardAlias = @{}
  foreach ($f in @(Get-ChildItem -LiteralPath $hc -Recurse -Filter "*.h")) {
    if ($f.FullName.Substring($hc.Length) -match '[\\/](Helpers|Generated|Code)[\\/]') { continue }
    # only a default guard counts: #ifndef X with a #define X before its #endif (not #ifndef X used as a condition)
    # "#if !defined(A) && !defined(B)" guards A like "#ifndef A"; B is an alias name of A and is probed with it
    $open = New-Object System.Collections.ArrayList
    foreach ($line in [System.IO.File]::ReadAllLines($f.FullName)) {
      if ($line -match '^\s*#\s*ifndef\s+([A-Za-z_][A-Za-z0-9_]*)') { [void]$open.Add(@($Matches[1])) }
      elseif ($line -match '^\s*#\s*if\s+(!\s*defined\s*\(?\s*[A-Za-z_][A-Za-z0-9_]*\s*\)?(\s*&&\s*!\s*defined\s*\(?\s*[A-Za-z_][A-Za-z0-9_]*\s*\)?)*)\s*(//.*)?$') {
        [void]$open.Add(@([regex]::Matches($Matches[1], 'defined\s*\(?\s*([A-Za-z_][A-Za-z0-9_]*)') | ForEach-Object { $_.Groups[1].Value }))
      }
      elseif ($line -match '^\s*#\s*if') { [void]$open.Add(@()) }
      elseif ($line -match '^\s*#\s*endif') { if ($open.Count) { $open.RemoveAt($open.Count - 1) } }
      elseif ($line -match '^\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)') {
        $x = $Matches[1]
        foreach ($g in $open) {
          if (@($g) -notcontains $x) { continue }
          $handIfndef[$x] = $true
          foreach ($y in @($g)) { if ($y -ne $x) { if (-not $guardAlias.ContainsKey($x)) { $guardAlias[$x] = @() }; if ($guardAlias[$x] -notcontains $y) { $guardAlias[$x] += $y } } }
        }
      }
    }
  }
  $oldSrc = '#include "HardwareConfig.h"'
  $cache = @{}; $bad = 0; $done = 0
  $always = @((Get-RegList (Get-RegMapping) "device") | Where-Object { (Get-RegValue $_ "ifndef") -eq $true } | ForEach-Object { $_["macro"] })
  foreach ($d in $Devices) {
    $merged = Get-RegMerged $d $Files
    $board = [string]$merged["deviceMacro"]
    $newSrc = '#include "HardwareConfig.h"' + "`n#ifdef REG_COMPARE_BOARD`n#define " + $board + " 1`n#endif`n" + '#include "HardwareConfig/Generated/' + $d.Name + '.h"'
    $sets = @(, @())
    $own0 = (Get-RegOwn $oldSrc $board @() $cache).Own
    foreach ($f in @((Get-RegDeviceFlags $condLines $flags $board @($own0.Keys)) + @("KNX_IP_LAN", "KNX_IP_WIFI"))) { $sets += , @($f) }
    $probes = @{}
    # "with" macros of overridable: the generator writes each in its own #ifndef as well (mapping.md)
    $withNames = @(); foreach ($e in (Get-RegList $merged "overridable")) { if ($e -is [System.Collections.IDictionary]) { $withNames += (Get-RegList $e "with") } }
    foreach ($k in @($own0.Keys)) {
      if ($k -notmatch '\(' -and $handIfndef.ContainsKey($k)) { $probes[$k] = $true; if ($guardAlias.ContainsKey($k)) { foreach ($y in $guardAlias[$k]) { $probes[$y] = $true } } }
    }
    foreach ($e in (Get-RegList $merged "overridable")) {
      $m = if ($e -is [System.Collections.IDictionary]) { $e["macro"] } else { [string]$e }
      $probes[$m] = $true
    }
    foreach ($m in @($probes.Keys | Sort-Object)) { $sets += , @("$m=REG_OVERRIDE_PROBE") }
    $problems = New-Object System.Collections.Generic.List[string]; $notes = New-Object System.Collections.Generic.List[string]
    foreach ($s in $sets) {
      $wid = ""; if ($s.Count -eq 1 -and $s[0] -match '^(\w+)=REG_OVERRIDE_PROBE$' -and ($always -contains $Matches[1] -or $withNames -contains $Matches[1])) { $wid = $Matches[1] }
      foreach ($p in (Compare-RegDevice $board $s $oldSrc $newSrc $cache $wid $notes)) {
        $label = if ($s.Count) { "-D" + ($s -join " -D") } else { (T "no build flag") }
        [void]$problems.Add(("[{0}] {1}" -f $label, $p))
      }
    }
    $done++
    if ($problems.Count -eq 0) { Write-Ok (T "{0} ({1}): equal ({2} flag sets)" $d.Name $board $sets.Count) }
    else {
      $bad++
      Write-Warn (T "{0} ({1}): {2} difference(s)" $d.Name $board $problems.Count)
      foreach ($p in ($problems | Select-Object -First 12)) { Write-Host ("      " + $p) }
      # all differences counted per flag set (the list above is cut after 12 lines)
      foreach ($g in @($problems | ForEach-Object { ($_ -split '\] ', 2)[0] + "]" } | Group-Object | Sort-Object Name)) { Write-Host ("      " + (T "{0} difference(s) with {1}" $g.Count $g.Name)) }
    }
    foreach ($x in $notes) { Write-Host ("      " + (T "note: {0}" $x)) }
  }
  Write-Step (T "Compare: {0} of {1} device(s) equal" ($done - $bad) $done)
  if ($bad -gt 0) { return 1 }
  return 0
}

# ------------------------------------------------------------------------------------------------
# Checks across files (rules.md section 2, G)
# ------------------------------------------------------------------------------------------------
# @brief Pin uses of a merged device: key (GPIO n / expander pin), GPIO number, owner, role, path text
function Get-RegPinUses($Dev, $Comps) {
  $uses = New-Object System.Collections.ArrayList
  $names = Get-RegValue (Get-RegValue $Dev "pinNames") "pins"
  $add = {
    param($Pin, [string]$Owner, [string]$Role, $Part)
    if ($null -eq $Pin) { return }
    $g = $null; $key = $null
    if ($Pin -is [System.Collections.IDictionary]) {
      if ($Pin.Contains("name") -and (Test-RegKey $names $Pin["name"])) { $g = [int]$names[$Pin["name"]] }
      elseif ($Pin.Contains("expander")) { $key = "expander " + $Pin["expander"] + " pin " + $Pin["pin"] }
      else { return }
    }
    else { $g = [int]$Pin }
    if ($null -ne $g) { if ($g -eq -1) { return }; $key = "GPIO $g" }
    $sw = @(); $sh = $false
    if ($Part) { $sw = Get-RegList $Part "sharedWith"; $sh = ((Get-RegValue $Part "shared") -eq $true) }
    [void]$uses.Add(@{ Key = $key; Gpio = $g; Owner = $Owner; Role = $Role; Shared = $sh; SharedWith = $sw })
  }
  $led = {
    param($L, [string]$Owner, $Part)
    if ($null -eq $L) { return }
    if ($L["kind"] -eq "gpio") { & $add $L["pin"] $Owner "led" $Part }
    if ($L["kind"] -eq "rgb") { foreach ($k in @("r", "g", "b")) { & $add $L[$k] $Owner $k $Part } }
  }
  $prog = Get-RegValue $Dev "prog"
  & $led (Get-RegValue $prog "led") "prog.led" $null
  $btn = Get-RegValue $prog "button"; if ($btn) { & $add $btn["pin"] "prog.button" "input" $null }
  $tp = Get-RegValue (Get-RegValue $Dev "knx") "tp"; if ($tp) { & $add $tp["rx"] "knx.tp" "rx" $null; & $add $tp["tx"] "knx.tp" "tx" $null }
  $pf = Get-RegValue $Dev "powerFail"
  if ($pf) { & $add (Get-RegValue $pf "saveInterrupt") "powerFail" "saveInterrupt" $null; $sp = Get-RegValue $pf "savePower"; if ($sp) { & $add $sp["pin"] "powerFail" "savePower" $null } }
  $il = Get-RegValue $Dev "infoLed"; if ($il) { & $add $il["pin"] "infoLed" "led" $null }
  $i = 0
  foreach ($c in $Comps) {
    $i++
    $owner = Get-RegValue $c "id"; if (-not $owner) { $owner = "{0} #{1}" -f $c["type"], $i }
    $pins = Get-RegValue $c "pins"
    if ($pins) { foreach ($r in $pins.Keys) { & $add $pins[$r] $owner $r $c } }
    & $led (Get-RegValue $c "led") $owner $c
    foreach ($bd in (Get-RegList (Get-RegValue $c "props") "devices")) { $bp = Get-RegValue $bd "pins"; if ($bp) { foreach ($r in $bp.Keys) { & $add $bp[$r] ([string]$bd["id"]) $r $bd } } }
  }
  return ,$uses
}
function Invoke-RegRules([string]$Root, $Files, [string]$BaseRev) {
  $errors = New-Object System.Collections.Generic.List[string]; $warns = New-Object System.Collections.Generic.List[string]
  $inc = [System.IO.Path]::Combine($Root, "include")
  $mcuPath = [System.IO.Path]::Combine($Root, "devices", "mcu-pins.json")
  $mcu = $null; if (Test-Path -LiteralPath $mcuPath) { $mcu = ConvertTo-RegData ([System.IO.File]::ReadAllText($mcuPath, [System.Text.Encoding]::UTF8) | ConvertFrom-Json) }
  $outRoles = @("data", "coil", "power", "led", "tx", "sck", "mosi", "sda", "scl", "cs", "rst", "reset", "clk", "mdc", "mdio", "txd0", "txd1", "tx_en", "r", "g", "b", "savepower")
  $hwIds = @{}; $macros = @{}
  foreach ($f in $Files) {
    $d = $f.Data; $who = $f.Dir + "/" + $f.Name + ".json"
    # check 2: file name = id
    if ((Get-RegValue $d "id") -cne $f.Name) { [void]$errors.Add((T "{0}: id {1} is not the file name" $who (Get-RegValue $d "id"))) }
    if ((Get-RegValue $d "abstract") -eq $true) { continue }
    try { $m = Get-RegMerged $f $Files } catch { [void]$errors.Add(("{0}: {1}" -f $who, $_.Exception.Message)); continue }
    # check 3: unique hwId and deviceMacro
    foreach ($pair in @(@("hwId", $hwIds), @("deviceMacro", $macros))) {
      $v = Get-RegValue $m $pair[0]
      if ($v) { if ($pair[1].ContainsKey($v)) { [void]$errors.Add((T "{0}: {1} {2} also in {3}" $who $pair[0] $v $pair[1][$v])) } else { $pair[1][$v] = $who } }
    }
    # checks 9, 10, 23 and the contracts: rendering the header stops on a missing reference or a macro twice
    $text = $null
    try { $text = Get-RegHeaderText $m $f.Path } catch { [void]$errors.Add(("{0}: {1}" -f $who, $_.Exception.Message)) }
    $comps = Get-RegList $m "components"
    # check 18: main group 0x2 = third party
    $hw = [string](Get-RegValue $m "hwId")
    if ($hw -match '^0x([0-9A-F])' -and (Get-RegValue $m "reference") -ne $true) {
      $tp = ((Get-RegValue $m "thirdParty") -eq $true)
      if ($Matches[1] -eq "2" -and -not $tp) { [void]$errors.Add((T "{0}: hwId {1} is main group 0x2, thirdParty must be true" $who $hw)) }
      if ($Matches[1] -ne "2" -and $tp) { [void]$errors.Add((T "{0}: thirdParty is set, hwId {1} is not in main group 0x2" $who $hw)) }
    }
    # check 5 (GPIO twice) and 25 (pin fits the chip), for the base and for each option
    $sets = @(@{ Name = ""; Comps = $comps })
    foreach ($o in (Get-RegList $m "options")) {
      # Merge-RegData returns the list as one object (no @() around it); an option without parts keeps the base parts
      $oc = Get-RegList $o "components"
      $optComps = $comps; if ($oc.Count -gt 0) { $optComps = (Merge-RegData $comps $oc) }
      $sets += @{ Name = (" (" + (T "option {0}" $o["flag"]) + ")"); Comps = $optComps }
    }
    $caps = $null; $mc = Get-RegValue $m "mcu"; if ($mcu -and $mc) { $caps = Get-RegValue $mcu $mc }
    if (-not $mc) { [void]$warns.Add((T "{0}: mcu missing, pins not checked against the processor" $who)) }
    $seen = @{}
    foreach ($s in $sets) {
      $uses = Get-RegPinUses $m $s.Comps
      $byKey = @{}
      foreach ($u in $uses) { if (-not $byKey.ContainsKey($u.Key)) { $byKey[$u.Key] = New-Object System.Collections.ArrayList }; [void]$byKey[$u.Key].Add($u) }
      foreach ($k in $byKey.Keys) {
        $l = $byKey[$k]
        for ($a = 0; $a -lt $l.Count; $a++) { for ($b = $a + 1; $b -lt $l.Count; $b++) {
          $x = $l[$a]; $y = $l[$b]
          $ok = ($x.Owner -ne $y.Owner) -and ($x.Shared -or $y.Shared -or ($x.SharedWith -contains $y.Owner) -or ($y.SharedWith -contains $x.Owner))
          $msg = T "{0}: {1} twice: {2} ({3}) and {4} ({5}){6}" $who $k $x.Owner $x.Role $y.Owner $y.Role $s.Name
          if (-not $ok -and -not $seen.ContainsKey($msg)) { $seen[$msg] = $true; [void]$errors.Add($msg) }
        } }
      }
      if ($caps) {
        foreach ($u in $uses) {
          if ($null -eq $u.Gpio) { continue }
          $g = $u.Gpio; $where = "{0} ({1})" -f $u.Owner, $u.Role
          if ($g -ge [int]$caps["count"] -or (Get-RegList $caps "invalid") -contains $g) { $msg = T "{0}: GPIO {1} does not exist on {2}: {3}" $who $g $mc $where; if (-not $seen.ContainsKey($msg)) { $seen[$msg] = $true; [void]$errors.Add($msg) } }
          elseif ((Get-RegList $caps "flash") -contains $g) { $msg = T "{0}: GPIO {1} is on the flash bus of {2}: {3}" $who $g $mc $where; if (-not $seen.ContainsKey($msg)) { $seen[$msg] = $true; [void]$errors.Add($msg) } }
          else {
            if ((Get-RegList $caps "inputOnly") -contains $g -and $outRoles -contains $u.Role.ToLowerInvariant()) { $msg = T "{0}: GPIO {1} is input only on {2}, {3} drives it" $who $g $mc $where; if (-not $seen.ContainsKey($msg)) { $seen[$msg] = $true; [void]$errors.Add($msg) } }
            if ((Get-RegList $caps "flashOptional") -contains $g) { $msg = T "{0}: GPIO {1} is used by PSRAM or octal flash on {2}: {3}" $who $g $mc $where; if (-not $seen.ContainsKey($msg)) { $seen[$msg] = $true; [void]$warns.Add($msg) } }
          }
        }
      }
    }
    # check 6: port, relay 1..N without gaps, every n once; binary inputs 1..N
    foreach ($t in @("port", "relay", "info-led", "user-led", "status-led", "button")) {
      $ns = @($comps | Where-Object { $_["type"] -eq $t -and (Test-RegKey $_ "n") } | ForEach-Object { [int]$_["n"] } | Sort-Object)
      $dup = @($ns | Group-Object | Where-Object { $_.Count -gt 1 } | ForEach-Object { $_.Name })
      foreach ($x in $dup) { [void]$errors.Add((T "{0}: {1} number {2} twice" $who $t $x)) }
      if (($t -eq "port" -or $t -eq "relay") -and $ns.Count -and $ns[-1] -ne @($ns | Sort-Object -Unique).Count) { [void]$errors.Add((T "{0}: {1} numbers need 1..N without gap ({2})" $who $t ($ns -join ", "))) }
    }
    foreach ($c in @($comps | Where-Object { $_["type"] -eq "binary-inputs" })) {
      $ns = @((Get-RegValue $c "pins").Keys | Where-Object { $_ -match '^\d+$' } | ForEach-Object { [int]$_ } | Sort-Object)
      if ($ns.Count -and $ns[-1] -ne $ns.Count) { [void]$errors.Add((T "{0}: binary inputs need 1..N without gap ({1})" $who ($ns -join ", "))) }
    }
    # check 11: serial LEDs need a serial LED chain, index below its count
    $chain = @($comps | Where-Object { $_["type"] -eq "serial-led-chain" }) | Select-Object -First 1
    $serial = @()
    $pl = Get-RegValue (Get-RegValue $m "prog") "led"; if ($pl) { $serial += $pl }
    foreach ($c in $comps) { $l = Get-RegValue $c "led"; if ($l) { $serial += $l } }
    foreach ($l in @($serial | Where-Object { $_["kind"] -eq "serial" })) {
      if (-not $chain) { [void]$errors.Add((T "{0}: serial LED without serial-led-chain" $who)); break }
      $cnt = Get-RegValue (Get-RegValue $chain "props") "count"
      if ($null -ne $cnt -and [int]$l["index"] -ge [int]$cnt) { [void]$errors.Add((T "{0}: serial LED index {1} not below the chain count {2}" $who $l["index"] $cnt)) }
    }
    # check 12: more than one Ethernet interface
    $eth = @($comps | Where-Object { $_["type"] -eq "ethernet-rmii" }).Count
    foreach ($c in $comps) { $eth += @((Get-RegList (Get-RegValue $c "props") "devices") | Where-Object { $_["type"] -eq "ethernet-spi" }).Count }
    if ($eth -gt 1) { [void]$warns.Add((T "{0}: {1} Ethernet interfaces" $who $eth)) }
    # check 13: listed uses of defines, code files and deprecated fields
    $defs = Get-RegValue $m "defines"; if ($defs) { [void]$warns.Add((T "{0}: defines {1}" $who (@($defs.Keys) -join ", "))) }
    if (Test-RegKey $m "infoLed") { [void]$warns.Add((T "{0}: deprecated field infoLed" $who)) }
    # check 16: default function of the info LEDs (OGM-Common PT-SLEDFunc 0..4)
    foreach ($c in @($comps | Where-Object { $_["type"] -eq "info-led" })) { $df = Get-RegValue (Get-RegValue $c "props") "defaultFunction"; if ($null -ne $df -and [int]$df -gt 4) { [void]$warns.Add((T "{0}: info LED {1} default function {2} is outside 0..4" $who $c["n"] $df)) } }
    # check 21: logo file
    $logo = Get-RegValue (Get-RegValue $m "info") "logo"
    if ($logo -and -not (Test-Path -LiteralPath ([System.IO.Path]::Combine($inc, $logo)))) { [void]$errors.Add((T "{0}: logo {1} not found under include/" $who $logo)) }
    # checks 26, 27: code file exists, defines exactly the function-like macros of provides, no generated macro
    $code = Get-RegValue $m "code"
    if ($code) {
      $cf = [System.IO.Path]::Combine($inc, $code["file"])
      if (-not (Test-Path -LiteralPath $cf)) { [void]$errors.Add((T "{0}: code file {1} not found" $who $code["file"])) }
      else {
        [void]$warns.Add((T "{0}: code file {1}" $who $code["file"]))
        $src = [System.IO.File]::ReadAllText($cf)
        $fn = @([regex]::Matches($src, '(?m)^\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)\(') | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
        $prov = @((Get-RegList $code "provides") | Sort-Object -Unique)
        if (($fn -join ",") -cne ($prov -join ",")) { [void]$errors.Add((T "{0}: code file defines {1}, provides names {2}" $who ($fn -join ", ") ($prov -join ", "))) }
        if ($text) {
          $gen = @([regex]::Matches($text, '(?m)^\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)') | ForEach-Object { $_.Groups[1].Value })
          foreach ($o in @([regex]::Matches($src, '(?m)^\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)[^(]') | ForEach-Object { $_.Groups[1].Value })) {
            if ($gen -contains $o) { [void]$errors.Add((T "{0}: code file redefines {1}, a macro the generator writes for this device" $who $o)) }
          }
        }
      }
    }
    # check 23: an overridable name once (as entry or in a "with" list)
    $ovn = @(); foreach ($e in (Get-RegList $m "overridable")) { if ($e -is [System.Collections.IDictionary]) { $ovn += $e["macro"]; $ovn += (Get-RegList $e "with") } else { $ovn += [string]$e } }
    foreach ($x in @($ovn | Group-Object -CaseSensitive | Where-Object { $_.Count -gt 1 } | ForEach-Object { $_.Name })) { [void]$errors.Add((T "{0}: overridable {1} twice" $who $x)) }
    # check 28: option flags once, not a device macro, option parts with own ids
    $flags = @((Get-RegList $m "options") | ForEach-Object { [string]$_["flag"] })
    foreach ($x in @($flags | Group-Object -CaseSensitive | Where-Object { $_.Count -gt 1 } | ForEach-Object { $_.Name })) { [void]$errors.Add((T "{0}: option {1} twice" $who $x)) }
    $baseIds = @($comps | ForEach-Object { Get-RegValue $_ "id" } | Where-Object { $_ })
    foreach ($o in (Get-RegList $m "options")) { foreach ($c in (Get-RegList $o "components")) { if ($baseIds -contains $c["id"]) { [void]$errors.Add((T "{0}: option {1}: part {2} exists in the device already" $who $o["flag"] $c["id"])) } } }
  }
  $allMacros = @($macros.Keys)
  foreach ($f in $Files) { foreach ($o in (Get-RegList $f.Data "options")) { if ($allMacros -contains $o["flag"]) { [void]$errors.Add((T "{0}: option {1} is the build flag of a device" $f.Name $o["flag"])) } } }
  # checks 14, 17 against a base revision: numbers never move, a device file is never deleted
  if ($BaseRev) {
    $prevEap = $ErrorActionPreference; $ErrorActionPreference = "Continue"
    try {
      $list = @(& git -C $Root ls-tree -r --name-only $BaseRev -- devices families 2>$null | Where-Object { $_ -match '\.json$' -and $_ -notmatch '(^|/)(schema|mcu-pins|mapping)\.json$' })
      foreach ($p in $list) {
        $now = [System.IO.Path]::Combine($Root, $p)
        if (-not (Test-Path -LiteralPath $now)) { [void]$errors.Add((T "{0}: deleted against {1}; a device file stays (status deprecated)" $p $BaseRev)); continue }
        $old = (& git -C $Root show ("{0}:{1}" -f $BaseRev, $p) 2>$null) -join "`n"
        if (-not $old) { continue }
        $od = ConvertTo-RegData ($old | ConvertFrom-Json); $nd = (Read-RegFile $now).Data
        foreach ($c in (Get-RegList $od "components")) {
          if (-not (Test-RegKey $c "id") -or -not (Test-RegKey $c "n")) { continue }
          $hit = @((Get-RegList $nd "components") | Where-Object { (Get-RegValue $_ "id") -eq $c["id"] }) | Select-Object -First 1
          if (-not $hit) { [void]$errors.Add((T "{0}: {1} {2} (number {3}) removed against {4}" $p $c["type"] $c["id"] $c["n"] $BaseRev)) }
          elseif ([int](Get-RegValue $hit "n") -ne [int]$c["n"]) { [void]$errors.Add((T "{0}: {1} {2}: number {3} -> {4} against {5}" $p $c["type"] $c["id"] $c["n"] (Get-RegValue $hit "n") $BaseRev)) }
        }
        if ((Get-RegValue $od "hwId") -and (Get-RegValue $od "hwId") -ne (Get-RegValue $nd "hwId")) { [void]$errors.Add((T "{0}: hwId {1} -> {2} against {3}" $p (Get-RegValue $od "hwId") (Get-RegValue $nd "hwId") $BaseRev)) }
      }
    }
    finally { $ErrorActionPreference = $prevEap }
  }
  foreach ($w in $warns) { Write-Warn $w }
  foreach ($e in $errors) { Write-Host ("  X " + $e) -ForegroundColor Red }
  Write-Step (T "Rules: {0} error(s), {1} note(s)" $errors.Count $warns.Count)
  if ($errors.Count -gt 0) { return 1 }
  return 0
}
