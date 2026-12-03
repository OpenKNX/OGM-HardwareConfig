#Requires -Version 5.1
<#
Open =
-----+  Registry
= KNX   2026 OpenKNX - Erkan Colak

FILEPATH: OGM-HardwareConfig/generator/core/Registry.ps1

.SYNOPSIS
    Device registry: read the device files, merge families, write the board headers (doc/device-registry/mapping.md).

.DESCRIPTION
    Part of Build-DeviceHeaders.ps1, dot-sourced into its script scope.
    Functions: ConvertTo-RegData, Read-RegFile, Get-RegFiles, Merge-RegData, Get-RegMerged, Format-RegPin, Format-RegColor,
    Format-RegString, New-RegBlock, Get-RegHeaderText, Get-RegPreludeText.

.NOTES
    AUTHOR : Erkan Colak
    Windows PowerShell 5.1 compatible, pure ASCII.
#>

# ------------------------------------------------------------------------------------------------
# Data: JSON as ordered dictionaries and lists (one access style, no PSCustomObject quirks)
# ------------------------------------------------------------------------------------------------
function ConvertTo-RegData($Value) {
  if ($null -eq $Value) { return $null }
  if ($Value -is [System.Management.Automation.PSCustomObject]) {
    $d = New-Object System.Collections.Specialized.OrderedDictionary
    foreach ($p in $Value.PSObject.Properties) { $d[$p.Name] = ConvertTo-RegData $p.Value }
    return ,$d
  }
  if ($Value -is [System.Array]) {
    $l = New-Object System.Collections.ArrayList
    foreach ($x in $Value) { [void]$l.Add((ConvertTo-RegData $x)) }
    return ,$l
  }
  return $Value
}
function Get-RegValue($Obj, [string]$Key) {
  if ($null -eq $Obj -or -not ($Obj -is [System.Collections.IDictionary])) { return $null }
  if ($Obj.Contains($Key)) { return ,$Obj[$Key] }
  return $null
}
# @brief A list value as an array, never $null and never a list with a $null element (missing key = empty)
function Get-RegList($Obj, [string]$Key) {
  if (-not (Test-RegKey $Obj $Key) -or $null -eq $Obj[$Key]) { return ,@() }
  $v = $Obj[$Key]
  if ($v -is [System.Collections.IList]) { return ,@($v | Where-Object { $null -ne $_ }) }
  return ,@($v)
}
function Test-RegKey($Obj, [string]$Key) { return ($null -ne $Obj -and $Obj -is [System.Collections.IDictionary] -and $Obj.Contains($Key)) }

# @brief One device or family file: data, path, folder
function Read-RegFile([string]$Path) {
  $text = [System.IO.File]::ReadAllText($Path, [System.Text.Encoding]::UTF8)
  try { $json = $text | ConvertFrom-Json }
  catch { Stop-WithError (T "{0}: not valid JSON: {1}" $Path $_.Exception.Message) }
  return @{ Path = $Path; Name = [System.IO.Path]::GetFileNameWithoutExtension($Path); Dir = [System.IO.Path]::GetFileName([System.IO.Path]::GetDirectoryName($Path)); Data = (ConvertTo-RegData $json) }
}
# @brief Every device file (devices/*.json with schemaVersion) and family file (families/*.json)
function Get-RegFiles([string]$Root) {
  $out = New-Object System.Collections.ArrayList
  foreach ($dir in @("devices", "families")) {
    $p = [System.IO.Path]::Combine($Root, $dir)
    if (-not (Test-Path -LiteralPath $p)) { continue }
    foreach ($f in @(Get-ChildItem -LiteralPath $p -Filter "*.json" | Sort-Object Name)) {
      if ($f.Name -eq "schema.json" -or $f.Name -eq "mcu-pins.json" -or $f.Name -eq "mapping.json") { continue }
      $r = Read-RegFile $f.FullName
      if (Test-RegKey $r.Data "schemaVersion") { [void]$out.Add($r) }
    }
  }
  return ,$out
}

# ------------------------------------------------------------------------------------------------
# extends: objects key by key, lists of objects by id (entries without id are added), other lists replaced;
# id, abstract, reference, $schema and source belong to the file itself
# ------------------------------------------------------------------------------------------------
function Copy-RegData($V) {
  if ($V -is [System.Collections.IDictionary]) { $d = New-Object System.Collections.Specialized.OrderedDictionary; foreach ($k in $V.Keys) { $d[$k] = Copy-RegData $V[$k] }; return ,$d }
  if ($V -is [System.Collections.IList]) { $l = New-Object System.Collections.ArrayList; foreach ($x in $V) { [void]$l.Add((Copy-RegData $x)) }; return ,$l }
  return $V
}
function Merge-RegData($A, $B) {
  if ($A -is [System.Collections.IList] -and $B -is [System.Collections.IList] -and $B.Count -gt 0 -and
      @($B | Where-Object { -not ($_ -is [System.Collections.IDictionary]) }).Count -eq 0) {
    $out = Copy-RegData $A
    foreach ($x in $B) {
      $i = -1
      if (Test-RegKey $x "id") { for ($j = 0; $j -lt $out.Count; $j++) { if ((Get-RegValue $out[$j] "id") -eq $x["id"]) { $i = $j; break } } }
      if ($i -ge 0) { $out[$i] = Merge-RegData $out[$i] $x } else { [void]$out.Add((Copy-RegData $x)) }
    }
    return ,$out
  }
  if ($A -is [System.Collections.IDictionary] -and $B -is [System.Collections.IDictionary]) {
    $out = Copy-RegData $A
    foreach ($k in $B.Keys) { if ($out.Contains($k)) { $out[$k] = Merge-RegData $out[$k] $B[$k] } else { $out[$k] = Copy-RegData $B[$k] } }
    return ,$out
  }
  return ,(Copy-RegData $B)
}
function Get-RegMerged($File, $Files, $Seen = $null) {
  if ($null -eq $Seen) { $Seen = @{} }
  $base = New-Object System.Collections.Specialized.OrderedDictionary
  foreach ($id in (Get-RegList $File.Data "extends")) {
    $fam = @($Files | Where-Object { (Get-RegValue $_.Data "id") -eq $id -and (Get-RegValue $_.Data "abstract") -eq $true }) | Select-Object -First 1
    if (-not $fam) { Stop-WithError (T "{0}: extends {1}, no family with this id" $File.Path $id) }
    if ($Seen.ContainsKey($id)) { Stop-WithError (T "{0}: extends forms a cycle over {1}" $File.Path $id) }
    $Seen[$id] = $true
    $base = Merge-RegData $base (Get-RegMerged $fam $Files $Seen)
  }
  foreach ($k in @("id", "abstract", "reference", '$schema', "source")) { if ($base.Contains($k)) { $base.Remove($k) } }
  return ,(Merge-RegData $base $File.Data)
}

# ------------------------------------------------------------------------------------------------
# Values as the header writes them
# ------------------------------------------------------------------------------------------------
function Format-RegString([string]$Text) { return '"' + ($Text -replace '\\', '\\' -replace '"', '\"') + '"' }
function Format-RegScalar($V) {
  if ($V -is [bool]) { if ($V) { return "1" } else { return "0" } }
  return [string]$V
}
# @brief GPIO number, {name}, {expander, pin} -> 0x<i><pp>, {symbol}
function Format-RegPin($Pin, $Ctx) {
  if ($null -eq $Pin) { return $null }
  if ($Pin -is [System.Collections.IDictionary]) {
    if ($Pin.Contains("name")) {
      $names = Get-RegValue (Get-RegValue $Ctx.Dev "pinNames") "pins"
      if (-not (Test-RegKey $names $Pin["name"])) { Stop-WithError (T "{0}: pin name {1} is not in pinNames" $Ctx.Path $Pin["name"]) }
      return (Format-RegPin $names[$Pin["name"]] $Ctx)
    }
    if ($Pin.Contains("expander")) {
      $i = [array]::IndexOf($Ctx.Expanders, [string]$Pin["expander"])
      if ($i -lt 0) { Stop-WithError (T "{0}: expander {1} is no gpio-expander with standard macros" $Ctx.Path $Pin["expander"]) }
      return ("0x{0:X}{1:X2}" -f ($i + 1), [int]$Pin["pin"])
    }
    if ($Pin.Contains("symbol")) { return [string]$Pin["symbol"] }
    Stop-WithError (T "{0}: unknown pin form" $Ctx.Path)
  }
  if ([int]$Pin -eq -1) { return "(-1)" }
  return [string][int]$Pin
}
function Format-RegColor($C) {
  if ($C -is [System.Collections.IDictionary]) { return ("OPENKNX_SERIALLED_COLOR_" + $C["palette"]) }
  return ("OpenKNX::Led::Color::" + $C)
}

# ------------------------------------------------------------------------------------------------
# One device block: an ordered list of entries, then the text (overridable, option replacements)
# ------------------------------------------------------------------------------------------------
function Add-RegDef($Ctx, [string]$Name, $Value) {
  if ($Ctx.Seen.ContainsKey($Name)) {
    if ($Ctx.Seen[$Name] -cne [string]$Value) { Stop-WithError (T "{0}: macro {1} written twice with different values ({2} / {3})" $Ctx.Path $Name $Ctx.Seen[$Name] $Value) }
    return
  }
  $Ctx.Seen[$Name] = [string]$Value
  [void]$Ctx.Items.Add(@{ Kind = "def"; Name = $Name; Value = $Value })
}
# @brief The macros of a component or bus device: "pins.<role>", "props.<key>", "address", "chip", optionally "@<id>."
function Add-RegMacros($Ctx, $Part, $Bus) {
  $macros = Get-RegValue $Part "macros"
  if ($null -eq $macros) { return }
  foreach ($name in $macros.Keys) {
    $src = [string]$macros[$name]; $obj = $Part; $objBus = $Bus
    if ($src -match '^@([a-z0-9][a-z0-9-]*)\.(.*)$') {
      $ref = $Ctx.ById[$Matches[1]]
      if ($null -eq $ref) { Stop-WithError (T "{0}: macro {1} reads @{2}, no part with this id" $Ctx.Path $name $Matches[1]) }
      $obj = $ref.Part; $objBus = $ref.Bus; $src = $Matches[2]
    }
    $val = $null
    if ($src -match '^pins\.(.+)$') { $val = Format-RegPin (Get-RegValue (Get-RegValue $obj "pins") $Matches[1]) $Ctx }
    elseif ($src -match '^props\.(.+)$') {
      $k = $Matches[1]; $pp = Get-RegValue $obj "props"
      if (Test-RegKey $pp $k) { $val = Format-RegScalar $pp[$k] }
      elseif ($objBus) { $bp = Get-RegValue $objBus "props"; if (Test-RegKey $bp $k) { $val = Format-RegScalar $bp[$k] } }
    }
    elseif ($src -eq "address" -or $src -eq "chip") { $val = Get-RegValue $obj $src }
    if ($null -eq $val) { Stop-WithError (T "{0}: macro {1}: source {2} has no value" $Ctx.Path $name $macros[$name]) }
    Add-RegDef $Ctx $name $val
  }
}
function Get-RegLedStatement($Led, [string]$PinMacro, [string]$Type) {
  # programming and info LEDs use their macros (a build flag that overrides the pin moves the LED), a user LED its values
  if ($Led["kind"] -eq "serial") {
    if ($PinMacro) { return ("new OpenKNX::Led::Serial({0}, OPENKNX_SERIALLED_PIN, {1}), OpenKNX::Led::{2}" -f $PinMacro, ($PinMacro -replace '_PIN$', '_COLOR'), $Type) }
    return ("new OpenKNX::Led::Serial({0}, OPENKNX_SERIALLED_PIN, {1}), OpenKNX::Led::{2}" -f $Led["index"], (Format-RegColor $Led["color"]), $Type)
  }
  $dim = ""; if ((Get-RegValue $Led "dimmable") -eq $false) { $dim = ", false" }
  if ($Led["kind"] -eq "rgb") {
    $col = ""; if (Test-RegKey $Led "color") { $col = ", " + (Format-RegColor $Led["color"]) }
    return ("new OpenKNX::Led::GPIO_RGB({0}, {1}, {2}, {3}{4}), OpenKNX::Led::{5}" -f (Format-RegPin $Led["r"] $script:RegCtx), (Format-RegPin $Led["g"] $script:RegCtx), (Format-RegPin $Led["b"] $script:RegCtx), $Led["activeOn"], $col, $Type)
  }
  if ($PinMacro) { return ("new OpenKNX::Led::GPIO({0}, {0}_ACTIVE_ON{1}), OpenKNX::Led::{2}" -f $PinMacro, $dim, $Type) }
  return ("new OpenKNX::Led::GPIO({0}, {1}{2}), OpenKNX::Led::{3}" -f (Format-RegPin $Led["pin"] $script:RegCtx), $Led["activeOn"], $dim, $Type)
}
function Add-RegLed($Ctx, $Led, [string]$Prefix) {
  if ($Led["kind"] -eq "serial") { Add-RegDef $Ctx ($Prefix + "_PIN") ([string]$Led["index"]); Add-RegDef $Ctx ($Prefix + "_COLOR") (Format-RegColor $Led["color"]) }
  else { Add-RegDef $Ctx ($Prefix + "_PIN") (Format-RegPin $Led["pin"] $Ctx); Add-RegDef $Ctx ($Prefix + "_PIN_ACTIVE_ON") ([string]$Led["activeOn"]) }
}

# ------------------------------------------------------------------------------------------------
# devices/mapping.json: field -> macro as data (QMK data driven configuration as template)
# ------------------------------------------------------------------------------------------------
# @brief The mapping table, read once per run
function Get-RegMapping {
  if ($null -eq $script:RegMapping) {
    $p = [System.IO.Path]::Combine($script:RegRoot, "devices", "mapping.json")
    if (-not (Test-Path -LiteralPath $p)) { Stop-WithError (T "{0} not found" $p) }
    $script:RegMapping = ConvertTo-RegData ([System.IO.File]::ReadAllText($p, [System.Text.Encoding]::UTF8) | ConvertFrom-Json)
    Test-RegMapping $script:RegMapping
  }
  return ,$script:RegMapping
}
# @brief Stops on a rule the evaluator would not apply as written: unknown key or value type, ifndef outside "device"
function Test-RegMapping($Map) {
  $keys = @("macro", "value", "flag", "when", "prefix", "ifndef", "map", "special", "path")
  $types = @("string", "int", "pin", "raw", "color", "list", "braces", "xpin")
  $check = {
    param($Rule, [string]$Where, [bool]$InDevice)
    foreach ($k in @($Rule.Keys)) { if ($keys -notcontains $k) { Stop-WithError (T "mapping.json {0}: unknown key {1}" $Where $k) } }
    if (-not $InDevice -and (Test-RegKey $Rule "ifndef")) { Stop-WithError (T "mapping.json {0}: ifndef is only read in device" $Where) }
    $v = [string](Get-RegValue $Rule "value")
    if ($v -cmatch ':([A-Za-z]+)\)?$' -and $types -cnotcontains $Matches[1]) { Stop-WithError (T "mapping.json {0}: unknown type {1}" $Where $Matches[1]) }
    # the evaluator reads "name(" without blanks: a blank before "(" would leave the line out without a word
    if ($v -cne $v.Trim()) { Stop-WithError (T "mapping.json {0}: blank at the start or end of {1}" $Where $v) }
    if ($v -match '^keys\(' -and $v -notmatch '^keys\((.*),\s*(.*)\)$') { Stop-WithError (T "mapping.json {0}: keys() needs two arguments: {1}" $Where $v) }
    if ($v -match '^[A-Za-z_]+\s+\(') { Stop-WithError (T "mapping.json {0}: no blank before ( in {1}" $Where $v) }
    if ($v -match '^([A-Za-z_]+)\(' -and @("count", "max", "join", "first", "keys") -cnotcontains $Matches[1]) { Stop-WithError (T "mapping.json {0}: unknown function {1}" $Where $Matches[1]) }
    $w = Get-RegValue $Rule "when"
    if ($w -and $w -notmatch '^\s*(\S+)\s*(==|!=)\s*(.*?)\s*$') { Stop-WithError (T "mapping.json: condition not understood: {0}" $w) }
  }
  foreach ($k in @($Map.Keys)) { if (@("`$comment", "mappingVersion", "device", "infoLed", "parts", "busDevices", "collect") -notcontains $k) { Stop-WithError (T "mapping.json: unknown key {0}" $k) } }
  foreach ($g in (Get-RegList $Map "collect")) {
    foreach ($k in @($g.Keys)) { if (@("busDevice", "part", "rules", "each") -notcontains $k) { Stop-WithError (T "mapping.json collect: unknown key {0}" $k) } }
    if (-not (Test-RegKey $g "busDevice") -and -not (Test-RegKey $g "part")) { Stop-WithError (T "mapping.json collect: busDevice or part missing") }
  }
  foreach ($r in (Get-RegList $Map "device")) { & $check $r "device" $true }
  foreach ($r in (Get-RegList $Map "infoLed")) { & $check $r "infoLed" $false }
  foreach ($sec in @("parts", "busDevices")) {
    $s = Get-RegValue $Map $sec
    if ($s) { foreach ($t in @($s.Keys)) { foreach ($r in (Get-RegList $s $t)) { & $check $r ("{0}.{1}" -f $sec, $t) $false } } }
  }
  foreach ($g in (Get-RegList $Map "collect")) { foreach ($r in @((Get-RegList $g "rules") + (Get-RegList $g "each"))) { & $check $r "collect" $false } }
}
# @brief Value of a path in a scope: "bus." = the bus of a bus device, "@" = the value of a map entry, else the part / device
function Resolve-RegPath($Scope, [string]$Path) {
  if ($Path -eq "@") { return ,$Scope.At }
  $obj = $Scope.Obj; $parts = $Path.Split('.')
  if ($parts[0] -eq "bus") { $obj = $Scope.Bus; $parts = $parts[1..($parts.Count - 1)] }
  foreach ($k in $parts) { if (-not (Test-RegKey $obj $k)) { return $null }; $obj = $obj[$k] }
  return ,$obj
}
# @brief "a|b|'x'" -> first value found; a quoted literal is returned with Literal = true (written as it is)
function Resolve-RegExpr($Scope, [string]$Expr) {
  foreach ($alt in $Expr.Split('|')) {
    if ($alt -match "^'(.*)'$") { return @{ Value = $Matches[1]; Literal = $true } }
    $v = Resolve-RegPath $Scope $alt
    if ($null -ne $v) { return @{ Value = $v; Literal = $false } }
  }
  return $null
}
function Format-RegTyped($V, [string]$Type, $Scope) {
  switch ($Type) {
    "string" { return (Format-RegString ([string]$V)) }
    "pin" { return (Format-RegPin $V $script:RegCtx) }
    "xpin" { return (Format-RegPin @{ expander = $Scope.Obj["id"]; pin = $V } $script:RegCtx) }
    "color" { return (Format-RegColor $V) }
    "list" { return (($V | ForEach-Object { [string]$_ }) -join ", ") }
    "braces" { return ("{" + (($V | ForEach-Object { [string]$_ }) -join ", ") + "}") }
    default { return (Format-RegScalar $V) }
  }
}
# @brief "path|alt:type" in a scope -> header text, or $null when the value is missing
function Get-RegTypedValue($Scope, [string]$Spec) {
  $type = "raw"; $expr = $Spec
  if ($Spec -match '^(.*):([a-z]+)$') { $expr = $Matches[1]; $type = $Matches[2] }
  $r = Resolve-RegExpr $Scope $expr
  if ($null -eq $r) { return $null }
  if ($r.Literal) { return [string]$r.Value }
  return (Format-RegTyped $r.Value $type $Scope)
}
# @brief A value of the table: count(), max(), join(), first(), keys() or "path:type"
function Get-RegRuleValue($Scope, [string]$Spec, $Items, [string]$Prefix) {
  if ($Spec -match '^count\((.*)\)$') {
    $a = $Matches[1]
    if ($a -eq "") { return [string]@($Items).Count }
    if ($a -match '^(.*)\.#$') { $m = Resolve-RegPath $Scope $Matches[1]; if ($null -eq $m) { return $null }; return [string]@($m.Keys | Where-Object { $_ -match '^\d+$' }).Count }
    $m = Resolve-RegPath $Scope $a; if ($null -eq $m) { return $null }; return [string]@($m.Keys).Count
  }
  if ($Spec -match '^max\((.*)\)$') { $p = $Matches[1]; return [string](@($Items | ForEach-Object { [int](Resolve-RegPath $_ $p) }) | Measure-Object -Maximum).Maximum }
  if ($Spec -match '^first\((.*)\)$') { return (Get-RegTypedValue @($Items)[0] $Matches[1]) }
  if ($Spec -match '^keys\((.*),\s*(.*)\)$') {
    $m = Resolve-RegPath $Scope $Matches[1]; $pfx = [string](Resolve-RegPath $Scope $Matches[2])
    if ($null -eq $m) { return $null }
    return ((@($m.Keys) | ForEach-Object { $pfx + $_ }) -join ", ")
  }
  if ($Spec -match '^join\((.*)\)$') {
    $inner = $Matches[1]
    if ($inner -match '^(.*)\.#:([a-z]+)$') {
      $m = Resolve-RegPath $Scope $Matches[1]; $type = $Matches[2]; if ($null -eq $m) { return $null }
      return ((@($m.Keys | Where-Object { $_ -match '^\d+$' } | Sort-Object { [int]$_ }) | ForEach-Object { $Prefix + (Format-RegTyped $m[$_] $type $Scope) }) -join ", ")
    }
    return ((@($Items) | ForEach-Object { $Prefix + (Get-RegTypedValue $_ $inner) }) -join ", ")
  }
  $v = Get-RegTypedValue $Scope $Spec
  if ($null -ne $v -and $Prefix) { return ($Prefix + $v) }
  return $v
}
# @brief "path == x" / "path != x" (x: true, false, '' or a word); a missing value is neither true nor a word
function Test-RegWhen($Scope, $When) {
  if (-not $When) { return $true }
  if ($When -notmatch '^\s*(\S+)\s*(==|!=)\s*(.*?)\s*$') { Stop-WithError (T "mapping.json: condition not understood: {0}" $When) }
  $v = Resolve-RegPath $Scope $Matches[1]; $op = $Matches[2]; $lit = $Matches[3]
  $eq = $false
  if ($lit -eq "true") { $eq = ($v -eq $true) }
  elseif ($lit -eq "false") { $eq = ($v -eq $false) }
  elseif ($lit -eq "''") { $eq = ($null -eq $v -or [string]$v -eq "") }
  else { $eq = ($null -ne $v -and [string]$v -ceq $lit) }
  if ($op -eq "==") { return $eq }
  return (-not $eq)
}
# @brief Macro name with {n}, {key} and {path} filled in
function Get-RegMacroName($Scope, [string]$Template, [string]$Key) {
  return ([regex]::Replace($Template, '\{([^}]+)\}', {
    param($m)
    $k = $m.Groups[1].Value
    if ($k -eq "key") { return $Key }
    if ($k -eq "n") { return [string](Resolve-RegPath $Scope "n") }
    return [string](Resolve-RegPath $Scope $k)
  }))
}
# @brief One rule of the table in a scope (map rules once per entry)
function Invoke-RegRule($Ctx, $Rule, $Scope, $Items) {
  if (-not (Test-RegWhen $Scope (Get-RegValue $Rule "when"))) { return }
  if (Test-RegKey $Rule "map") {
    $m = Resolve-RegPath $Scope $Rule["map"]
    if ($null -eq $m) { return }
    foreach ($k in @($m.Keys)) {
      $s2 = @{ Obj = $Scope.Obj; Bus = $Scope.Bus; At = $m[$k] }
      $v = Get-RegRuleValue $s2 $Rule["value"] $Items ""
      if ($null -ne $v) { Add-RegDef $Ctx (Get-RegMacroName $s2 $Rule["macro"] $k) $v }
    }
    return
  }
  $name = Get-RegMacroName $Scope $Rule["macro"] ""
  if ((Get-RegValue $Rule "flag") -eq $true) { Add-RegDef $Ctx $name $null; return }
  $pfx = [string](Get-RegValue $Rule "prefix")
  $v = Get-RegRuleValue $Scope $Rule["value"] $Items $pfx
  if ($null -ne $v) { Add-RegDef $Ctx $name $v }
}

# @brief Render the block of one merged device (mapping.json); returns the entries inside #ifdef <deviceMacro>
function New-RegBlock($Dev, [string]$Path) {
  $ctx = @{ Dev = $Dev; Path = $Path; Items = (New-Object System.Collections.ArrayList); Seen = @{}; ById = @{}; Expanders = @() }
  $script:RegCtx = $ctx
  $map = Get-RegMapping
  $comps = Get-RegList $Dev "components"
  # parts by id (for @id.) and the standard gpio expanders in order (pin code 0x<i><pp>)
  foreach ($c in $comps) {
    if (Test-RegKey $c "id") { $ctx.ById[$c["id"]] = @{ Part = $c; Bus = $null } }
    foreach ($bd in (Get-RegList (Get-RegValue $c "props") "devices")) {
      $ctx.ById[$bd["id"]] = @{ Part = $bd; Bus = $c }
      if ($bd["type"] -eq "gpio-expander" -and (Get-RegValue $bd "standard") -ne $false) { $ctx.Expanders += [string]$bd["id"] }
    }
  }
  $collectParts = @((Get-RegList $map "collect") | ForEach-Object { Get-RegValue $_ "part" } | Where-Object { $_ })
  $devScope = @{ Obj = $Dev; Bus = $null; At = $null }
  # info LEDs by number (the deprecated infoLed is info LED 1)
  $infos = @()
  $old = Get-RegValue $Dev "infoLed"
  if ($old) { $infos += @{ N = 1; Led = @{ kind = "gpio"; pin = $old["pin"]; activeOn = $old["activeOn"] }; Comp = $null } }
  foreach ($c in $comps) { if ($c["type"] -eq "info-led" -and (Get-RegValue $c "standard") -ne $false) { $infos += @{ N = [int]$c["n"]; Led = $c["led"]; Comp = $c } } }
  $infos = @($infos | Sort-Object { $_.N })
  foreach ($rule in (Get-RegList $map "device")) {
    $sp = Get-RegValue $rule "special"
    if (-not $sp) { Invoke-RegRule $ctx $rule $devScope $null; continue }
    switch ($sp) {
      "knx-ip-default" {
        $ipDef = Resolve-RegPath $devScope $rule["path"]
        if ($ipDef) { [void]$ctx.Items.Add(@{ Kind = "knxip"; Name = ("KNX_IP_" + $ipDef.ToUpperInvariant()) }) }
      }
      "led" { $l = Resolve-RegPath $devScope $rule["path"]; if ($l) { Add-RegLed $ctx $l $rule["prefix"] } }
      "info-leds" {
        foreach ($i in $infos) {
          Add-RegLed $ctx $i.Led ("INFO{0}_LED" -f $i.N)
          if ($i.Comp) {
            $sc = @{ Obj = $i.Comp; Bus = $null; At = $null }
            foreach ($r in (Get-RegList $map "infoLed")) { Invoke-RegRule $ctx $r $sc $null }
            Add-RegMacros $ctx $i.Comp $null
          }
        }
      }
      "parts" {
        # every part in file order: the rules of its type, then its own macros; bus devices of a bus after it
        foreach ($c in $comps) {
          $t = $c["type"]
          if ($t -eq "info-led") { continue }
          $sc = @{ Obj = $c; Bus = $null; At = $null }
          if ((Get-RegValue $c "standard") -ne $false) { foreach ($r in (Get-RegList (Get-RegValue $map "parts") $t)) { Invoke-RegRule $ctx $r $sc $null } }
          if ($collectParts -notcontains $t) { Add-RegMacros $ctx $c $null }
          foreach ($bd in (Get-RegList (Get-RegValue $c "props") "devices")) {
            $bs = @{ Obj = $bd; Bus = $c; At = $null }
            if ((Get-RegValue $bd "standard") -ne $false) { foreach ($r in (Get-RegList (Get-RegValue $map "busDevices") $bd["type"])) { Invoke-RegRule $ctx $r $bs $null } }
            Add-RegMacros $ctx $bd $c
          }
        }
      }
      "collect" {
        # macros over all parts of a type (counts, lists, numbered entries), then the own macros of those parts
        foreach ($g in (Get-RegList $map "collect")) {
          $items = @()
          if (Test-RegKey $g "busDevice") {
            foreach ($c in $comps) { foreach ($bd in (Get-RegList (Get-RegValue $c "props") "devices")) { if ($bd["type"] -eq $g["busDevice"] -and (Get-RegValue $bd "standard") -ne $false) { $items += @{ Obj = $bd; Bus = $c; At = $null } } } }
          }
          else {
            $items = @($comps | Where-Object { $_["type"] -eq $g["part"] -and (Get-RegValue $_ "standard") -ne $false } | Sort-Object { [int]$_["n"] } | ForEach-Object { @{ Obj = $_; Bus = $null; At = $null } })
          }
          if ($items.Count -eq 0) { continue }
          foreach ($r in (Get-RegList $g "rules")) { Invoke-RegRule $ctx $r $items[0] $items }
          foreach ($it in $items) { foreach ($r in (Get-RegList $g "each")) { Invoke-RegRule $ctx $r $it $items } }
        }
        foreach ($c in $comps) { if ($collectParts -contains $c["type"]) { Add-RegMacros $ctx $c $null } }
      }
      "defines" { $defs = Get-RegValue $Dev "defines"; if ($defs) { foreach ($k in $defs.Keys) { Add-RegDef $ctx $k $defs[$k] } } }
      "led-init" {
        # generated LED_INIT() when the automatic wiring of OGM-Common does not fit (mapping.md)
        $prog = Get-RegValue $Dev "prog"
        $provides = Get-RegList (Get-RegValue $Dev "code") "provides"
        if ($provides -notcontains "LED_INIT") {
          $leds = @()
          if (Test-RegKey $prog "led") { $leds += @{ Led = $prog["led"]; Macro = "PROG_LED_PIN"; Type = "LED_TYPE_PROG" } }
          foreach ($i in $infos) { $leds += @{ Led = $i.Led; Macro = ("INFO{0}_LED_PIN" -f $i.N); Type = ("LED_TYPE_INFO{0}" -f $i.N) } }
          $users = @($comps | Where-Object { $_["type"] -eq "user-led" } | Sort-Object { [int]$_["n"] })
          foreach ($u in $users) { $leds += @{ Led = $u["led"]; Macro = $null; Type = ("LED_TYPE_USER + {0}" -f ([int]$u["n"] - 1)) } }
          $kinds = @($leds | Where-Object { $_.Macro } | ForEach-Object { $_.Led["kind"] } | Sort-Object -Unique)
          $need = ($kinds.Count -gt 1) -or ($users.Count -gt 0) -or (@($leds | Where-Object { $_.Led["kind"] -eq "rgb" -or (Get-RegValue $_.Led "dimmable") -eq $false }).Count -gt 0)
          if ($need) { [void]$ctx.Items.Add(@{ Kind = "fn"; Name = "LED_INIT"; Lines = @($leds | ForEach-Object { "openknx.leds.addLed({0});" -f (Get-RegLedStatement $_.Led $_.Macro $_.Type) }) }) }
        }
      }
      "options" {
        # options: their defines replace a device value in #ifndef/#else, the rest goes into #ifdef <flag>
        foreach ($o in (Get-RegList $Dev "options")) {
          $oc = @{ Dev = $Dev; Path = $Path; Items = (New-Object System.Collections.ArrayList); Seen = @{}; ById = $ctx.ById; Expanders = $ctx.Expanders }
          $od = Get-RegValue $o "defines"
          if ($od) { foreach ($k in $od.Keys) { Add-RegDef $oc $k $od[$k] } }
          foreach ($c in (Get-RegList $o "components")) { if ($c) { $ctx.ById[$c["id"]] = @{ Part = $c; Bus = $null }; Add-RegMacros $oc $c $null } }
          [void]$ctx.Items.Add(@{ Kind = "option"; Flag = $o["flag"]; Items = $oc.Items })
        }
      }
      "code" { $code = Get-RegValue $Dev "code"; if ($code) { [void]$ctx.Items.Add(@{ Kind = "include"; File = $code["file"] }) } }
      default { Stop-WithError (T "mapping.json: unknown special entry {0}" $sp) }
    }
  }
  return ,$ctx.Items
}

# ------------------------------------------------------------------------------------------------
# mapping.md: the tables between the markers are written from devices/mapping.json
# ------------------------------------------------------------------------------------------------
$script:RegDocBegin = "<!-- BEGIN generated from devices/mapping.json by generator/Build-DeviceHeaders.ps1; do not edit -->"
$script:RegDocEnd = "<!-- END generated from devices/mapping.json -->"
function Get-RegDocRow($Rule) {
  $sp = Get-RegValue $Rule "special"
  if ($sp) {
    $p = Get-RegValue $Rule "path"; $v = ""; if ($p) { $v = '`' + $p + '`' }
    return ('| (generator: `{0}`) | {1} | |' -f $sp, $v)
  }
  $m = '`' + $Rule["macro"] + '`'
  if (Test-RegKey $Rule "map") { $m += (' (one per entry of `{0}`)' -f $Rule["map"]) }
  if ((Get-RegValue $Rule "flag") -eq $true) { $v = "(no value)" }
  else {
    $v = '`' + $Rule["value"] + '`'
    $pfx = Get-RegValue $Rule "prefix"; if ($pfx) { $v = ('`{0}` + {1}' -f $pfx, $v) }
  }
  $c = @()
  $w = Get-RegValue $Rule "when"; if ($w) { $c += ('`' + $w + '`') }
  if ((Get-RegValue $Rule "ifndef") -eq $true) { $c += 'inside `#ifndef`' }
  return ('| {0} | {1} | {2} |' -f $m, ($v -replace '\|', '\|'), (($c -join ", ") -replace '\|', '\|'))
}
function Get-RegDocTable([string]$Title, $Rules) {
  $out = @("", $Title, "", "| Macro | Value | Condition |", "|---|---|---|")
  foreach ($r in $Rules) { $out += (Get-RegDocRow $r) }
  return $out
}
# @brief The generated part of mapping.md (markers included)
function Get-RegMappingDocText {
  $map = Get-RegMapping
  $l = @($script:RegDocBegin, "", ("## Table (devices/mapping.json, mapping version " + $map["mappingVersion"] + ")"), "",
    'Read by the generator; order = order in the header. Value: `path:type`, `a|b` = first value found, `''x''` = fixed text;',
    'a missing value leaves the line out. Paths of a bus device: `bus.` = its bus. `{n}`, `{key}`, `{path}` in a macro name',
    'are filled in. `count()`, `max()`, `join()`, `first()` run over all parts of the type, `keys(map, prefix)` over a map.')
  $l += Get-RegDocTable '### Device (`device`)' (Get-RegList $map "device")
  $l += Get-RegDocTable '### Info LED n (`infoLed`, per standard `info-led` part)' (Get-RegList $map "infoLed")
  $parts = Get-RegValue $map "parts"
  foreach ($t in @($parts.Keys)) { $l += Get-RegDocTable ('### Part `{0}`' -f $t) (Get-RegList $parts $t) }
  $bus = Get-RegValue $map "busDevices"
  foreach ($t in @($bus.Keys)) { $l += Get-RegDocTable ('### Bus device `{0}`' -f $t) (Get-RegList $bus $t) }
  foreach ($g in (Get-RegList $map "collect")) {
    $what = ""; if (Test-RegKey $g "busDevice") { $what = 'bus devices `' + $g["busDevice"] + '`' } else { $what = 'parts `' + $g["part"] + '`' }
    $l += Get-RegDocTable ('### All {0} (`collect`)' -f $what) (Get-RegList $g "rules")
    if (Test-RegKey $g "each") { $l += Get-RegDocTable ('#### Each of the {0}, by number' -f $what) (Get-RegList $g "each") }
  }
  $l += @("", $script:RegDocEnd)
  return ($l -join "`n")
}
# @brief mapping.md with the generated part replaced (appended when both markers are missing)
function Get-RegMappingDoc([string]$Old) {
  $gen = Get-RegMappingDocText
  $nb = ([regex]::Matches($Old, [regex]::Escape($script:RegDocBegin))).Count
  $ne = ([regex]::Matches($Old, [regex]::Escape($script:RegDocEnd))).Count
  if ($nb -eq 0 -and $ne -eq 0) { return ($Old.TrimEnd("`n") + "`n`n" + $gen + "`n") }
  $a = $Old.IndexOf($script:RegDocBegin); $e = $Old.IndexOf($script:RegDocEnd)
  # a missing, doubled or swapped marker would cut hand-written text
  if ($nb -ne 1 -or $ne -ne 1 -or $e -lt $a) { Stop-WithError (T "mapping.md: a marker of the generated part is missing, doubled or out of order") }
  return ($Old.Substring(0, $a) + $gen + $Old.Substring($e + $script:RegDocEnd.Length))
}

# ------------------------------------------------------------------------------------------------
# Text of the entries: overridable (#ifndef, nested "with"), always-#ifndef macros, option replacements
# ------------------------------------------------------------------------------------------------
function Get-RegDefLine([string]$Name, $Value, [int]$Level) {
  $ind = "    " * $Level
  if ($null -eq $Value -or [string]$Value -eq "") { return ($ind + "#define " + $Name) }
  return ($ind + "#define " + $Name + " " + [string]$Value)
}
function Get-RegHeaderText($Dev, [string]$Path) {
  $items = New-RegBlock $Dev $Path
  $over = @{}; $withOf = @{}
  foreach ($e in (Get-RegList $Dev "overridable")) {
    if ($e -is [System.Collections.IDictionary]) { $over[$e["macro"]] = Get-RegList $e "with"; foreach ($w in (Get-RegList $e "with")) { $withOf[$w] = $e["macro"] } }
    else { $over[[string]$e] = @() }
  }
  # written under #ifndef by the table (ifndef: true), also without overridable
  $always = @((Get-RegList (Get-RegMapping) "device") | Where-Object { (Get-RegValue $_ "ifndef") -eq $true } | ForEach-Object { $_["macro"] })
  foreach ($a in $always) { if (-not $over.ContainsKey($a) -and -not $withOf.ContainsKey($a)) { $over[$a] = @() } }
  $values = @{}; foreach ($e in $items) { if ($e.Kind -eq "def") { $values[$e.Name] = $e.Value } }
  # option defines that replace a device value
  $replaced = @{}
  foreach ($e in $items) { if ($e.Kind -eq "option") { foreach ($oe in $e.Items) { if ($values.ContainsKey($oe.Name)) { $replaced[$oe.Name] = @{ Flag = $e.Flag; Value = $oe.Value } } } } }
  $lines = New-Object System.Collections.Generic.List[string]
  [void]$lines.Add("#ifdef " + $Dev["deviceMacro"])
  $emitDef = {
    param([string]$Name, $Value, [int]$Level)
    $out = @()
    if ($replaced.ContainsKey($Name)) {
      $r = $replaced[$Name]
      $out += ("    " * $Level) + "#ifndef " + $r.Flag
      $out += (Get-RegDefLine $Name $Value ($Level + 1))
      $out += ("    " * $Level) + "#else"
      $out += (Get-RegDefLine $Name $r.Value ($Level + 1))
      $out += ("    " * $Level) + "#endif"
      return $out
    }
    return @(Get-RegDefLine $Name $Value $Level)
  }
  foreach ($e in $items) {
    switch ($e.Kind) {
      "def" {
        if ($withOf.ContainsKey($e.Name)) { continue }
        if ($over.ContainsKey($e.Name)) {
          [void]$lines.Add("    #ifndef " + $e.Name)
          foreach ($l in (& $emitDef $e.Name $e.Value 2)) { [void]$lines.Add($l) }
          foreach ($w in $over[$e.Name]) {
            if (-not $values.ContainsKey($w)) { Stop-WithError (T "{0}: overridable {1} with {2}: the device writes no {2}" $Path $e.Name $w) }
            [void]$lines.Add("        #ifndef " + $w)
            foreach ($l in (& $emitDef $w $values[$w] 3)) { [void]$lines.Add($l) }
            [void]$lines.Add("        #endif")
          }
          [void]$lines.Add("    #endif")
        }
        else { foreach ($l in (& $emitDef $e.Name $e.Value 1)) { [void]$lines.Add($l) } }
      }
      "knxip" {
        [void]$lines.Add("    #if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)")
        [void]$lines.Add("        #define " + $e.Name)
        [void]$lines.Add("    #endif")
      }
      "fn" {
        [void]$lines.Add("    #define " + $e.Name + "() \")
        for ($i = 0; $i -lt $e.Lines.Count; $i++) {
          $tail = ""; if ($i -lt $e.Lines.Count - 1) { $tail = " \" }
          [void]$lines.Add("        " + $e.Lines[$i] + $tail)
        }
      }
      "option" {
        $rest = @($e.Items | Where-Object { -not $replaced.ContainsKey($_.Name) -or $replaced[$_.Name].Flag -ne $e.Flag })
        if ($rest.Count -eq 0) { continue }
        [void]$lines.Add("    #ifdef " + $e.Flag)
        foreach ($oe in $rest) { [void]$lines.Add((Get-RegDefLine $oe.Name $oe.Value 2)) }
        [void]$lines.Add("    #endif")
      }
      "include" { [void]$lines.Add("    #include " + (Format-RegString $e.File)) }
    }
  }
  # every overridable name must be a macro the device writes (rules.md check 23)
  foreach ($k in $over.Keys) { if (-not $values.ContainsKey($k) -and $always -notcontains $k) { Stop-WithError (T "{0}: overridable {1}: the device writes no {1}" $Path $k) } }
  [void]$lines.Add("#endif")
  return ("#pragma once`n// Generated from the device registry (devices/*.json). Do not edit.`n`n" + ($lines -join "`n") + "`n")
}
# @brief Devices.h: the level shifter constants and one #include per device
function Get-RegPreludeText([string[]]$HeaderNames) {
  $t = "#pragma once`n// Generated from the device registry (devices/*.json). Do not edit.`n" +
    "#define HW_LEVELSHIFTER_NONE 0`n#define HW_LEVELSHIFTER_TXS0108E 1`n#define HW_LEVELSHIFTER_SN74HCT125 2`n" +
    "#define HW_LEVELSHIFTER_SN74AHCT125 3`n#define HW_LEVELSHIFTER_SN74LV8T245 4`n`n"
  foreach ($h in $HeaderNames) { $t += ('#include "HardwareConfig/Generated/' + $h + '"' + "`n") }
  return $t
}
