#Requires -Version 5.1
<#
Open =
-----+  Build-DeviceHeaders
= KNX   2026 OpenKNX - Erkan Colak

FILEPATH: OGM-HardwareConfig/generator/Build-DeviceHeaders.ps1
#>

<#
.SYNOPSIS
    Writes the board headers of the device registry: one header per device file, from devices/*.json and families/*.json.

.DESCRIPTION
    The device file is the only source of the facts of a board. This script writes include/HardwareConfig/Generated/<id>.h
    for every device file and include/HardwareConfig/Generated/Devices.h (level shifter constants and one #include per
    device). Field -> macro: devices/mapping.json; the tables of doc/device-registry/mapping.md are written from it. A file
    is written only when its text changes, so an unchanged header keeps its time stamp and nothing is built again.

    -Check  : render every header and compare it with the file on disk; write nothing; exit 1 when one differs (CI).
    -Test   : render the reference files in tests/device-registry/valid and compare each with its *.generated.h.
    -Compare: proof of the migration: the generated block of a device defines the same macros with the same values as the
              hand-written header (HardwareConfig.h), without a build flag, with each build flag of the headers and with each
              overridable macro set by the build (rules.md check 24). Needs a C++ preprocessor.
    -Rules  : the checks across files the schema cannot make (rules.md section 2); with -Base also the append-only checks.

.PARAMETER Check
    Compare the generated headers with the files on disk, write nothing; exit 1 when one is out of date.

.PARAMETER Test
    Render tests/device-registry/valid/*.json and compare with the *.generated.h next to them.

.PARAMETER Compare
    Compare the generated headers with the hand-written board headers (migration proof).

.PARAMETER Rules
    Check the rules across files (unique IDs, references, code files, options, pins).

.PARAMETER Base
    With -Rules: git revision to compare the device files with (numbers never move, a device file is never deleted).

.PARAMETER Device
    Only these device ids (file names without .json); default: all.

.PARAMETER Compiler
    C++ compiler used as preprocessor for -Compare (default: PlatformIO toolchain, else clang++/g++/cpp in PATH).

.PARAMETER Language
    Output language: de (default) or en.

.PARAMETER Help
    Show this help.

.EXAMPLE
    powershell -File generator/Build-DeviceHeaders.ps1
    powershell -File generator/Build-DeviceHeaders.ps1 -Check
    powershell -File generator/Build-DeviceHeaders.ps1 -Compare -Device QuinLED-Dig-Uno-V3-Ethernet

.NOTES
    AUTHOR : Erkan Colak
    Concept and author of the device registry: Erkan Colak
    Windows PowerShell 5.1 compatible, pure ASCII.
#>
[CmdletBinding()]
param(
  [switch]$Check,
  [switch]$Test,
  [switch]$Compare,
  [switch]$Rules,
  [string]$Base = "",
  [string[]]$Device = @(),
  [string]$Compiler = "",
  [ValidateSet("de", "en")][string]$Language = "de",
  [Alias("h", "?")][switch]$Help
)
$ErrorActionPreference = "Stop"
$SCRIPT_VERSION = "1.0"

# -Device a,b over "powershell -File" arrives as one string
$Device = @($Device | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
$script:GeneratorDir = $PSScriptRoot
foreach ($corePart in @("Console", "Text", "Toolchain", "Language", "Registry", "RegistryCheck")) {
  . ([System.IO.Path]::Combine($PSScriptRoot, "core", $corePart + ".ps1"))
}
Remove-Variable corePart
$script:WarningCount = 0
$script:Compact = $false
Set-OutputLanguage $Language

if ($Help) {
  Show-OpenKNXLogo ("Build-DeviceHeaders " + $SCRIPT_VERSION)
  Write-Host (T "USAGE:") -ForegroundColor Yellow
  Write-Host "  powershell -File generator/Build-DeviceHeaders.ps1 [-Check | -Test | -Compare | -Rules [-Base <rev>]] [-Device <id>,...] [-Language de|en]"
  Write-Host ""
  Write-Host (T "  (no option)  write include/HardwareConfig/Generated/*.h, only files whose text changes")
  Write-Host (T "  -Check       compare with the files on disk, write nothing; exit 1 when one is out of date")
  Write-Host (T "  -Test        render the reference files of tests/device-registry/valid and compare with *.generated.h")
  Write-Host (T "  -Compare     migration proof: same macros and values as the hand-written headers")
  Write-Host (T "  -Rules       checks across files; with -Base <rev> also numbers and deleted files against that revision")
  exit 0
}

$root = [System.IO.Path]::GetFullPath([System.IO.Path]::Combine($PSScriptRoot, ".."))
$script:RegRoot = $root
$genDir = [System.IO.Path]::Combine($root, "include", "HardwareConfig", "Generated")
$script:TempDir = [System.IO.Path]::Combine([System.IO.Path]::GetTempPath(), "openknx-device-headers-" + [System.Diagnostics.Process]::GetCurrentProcess().Id)
$exitCode = 0
try {
  Show-OpenKNXLogo ("Build-DeviceHeaders " + $SCRIPT_VERSION)
  $files = Get-RegFiles $root
  $devices = @($files | Where-Object { $_.Dir -eq "devices" -and (Get-RegValue $_.Data "abstract") -ne $true })
  if ($Device.Count -gt 0) { $devices = @($devices | Where-Object { $Device -contains $_.Name }) }
  Write-Step (T "{0} device file(s), {1} family file(s)" $devices.Count @($files | Where-Object { $_.Dir -eq "families" }).Count)

  if ($Test) {
    $vdir = [System.IO.Path]::Combine($root, "tests", "device-registry", "valid")
    $fail = 0
    foreach ($f in @(Get-ChildItem -LiteralPath $vdir -Filter "*.json" | Sort-Object Name)) {
      $r = Read-RegFile $f.FullName
      $exp = [System.IO.Path]::Combine($vdir, $r.Name + ".generated.h")
      $text = Get-RegHeaderText (Get-RegMerged $r $files) $f.FullName
      $old = ""; if (Test-Path -LiteralPath $exp) { $old = [System.IO.File]::ReadAllText($exp, [System.Text.Encoding]::UTF8) -replace "`r`n", "`n" }
      if ($old -ceq $text) { Write-Ok (T "{0}: same as {1}" $f.Name ([System.IO.Path]::GetFileName($exp))) }
      else {
        $fail++
        Write-Warn (T "{0}: differs from {1}" $f.Name ([System.IO.Path]::GetFileName($exp)))
        $a = $old -split "`n"; $b = $text -split "`n"
        for ($i = 0; $i -lt [Math]::Max($a.Count, $b.Count); $i++) {
          $x = if ($i -lt $a.Count) { $a[$i] } else { "<end>" }; $y = if ($i -lt $b.Count) { $b[$i] } else { "<end>" }
          if ($x -cne $y) { Write-Host ("    line {0}`n      expected: {1}`n      rendered: {2}" -f ($i + 1), $x, $y); break }
        }
      }
    }
    if ($fail -gt 0) { $exitCode = 1 }
  }
  elseif ($Compare) { $exitCode = Invoke-RegCompare $root $files $devices $Compiler }
  elseif ($Rules) { $exitCode = Invoke-RegRules $root $files $Base }
  else {
    # render all, write only changed files; -Check writes nothing
    $want = @{}
    foreach ($d in $devices) {
      $merged = Get-RegMerged $d $files
      # the header is named after the file; id = file name is a rule (-Rules), not a reason to stop writing
      $want[$d.Name + ".h"] = Get-RegHeaderText $merged $d.Path
    }
    if ($Device.Count -eq 0) {
      $all = @((Get-RegFiles $root) | Where-Object { $_.Dir -eq "devices" -and (Get-RegValue $_.Data "abstract") -ne $true } | ForEach-Object { $_.Name + ".h" } | Sort-Object)
      $want["Devices.h"] = Get-RegPreludeText $all
    }
    $stale = New-Object System.Collections.Generic.List[string]; $written = 0
    foreach ($name in @($want.Keys | Sort-Object)) {
      $path = [System.IO.Path]::Combine($genDir, $name)
      $old = $null; if (Test-Path -LiteralPath $path) { $old = [System.IO.File]::ReadAllText($path, [System.Text.Encoding]::UTF8) -replace "`r`n", "`n" }
      if ($old -ceq $want[$name]) { continue }
      [void]$stale.Add($name)
      if (-not $Check) { Write-Utf8File $path $want[$name]; $written++ }
    }
    # mapping.md: tables from devices/mapping.json
    if ($Device.Count -eq 0) {
      $docPath = [System.IO.Path]::Combine($root, "doc", "device-registry", "mapping.md")
      $docOld = ""; if (Test-Path -LiteralPath $docPath) { $docOld = [System.IO.File]::ReadAllText($docPath, [System.Text.Encoding]::UTF8) -replace "`r`n", "`n" }
      $docNew = Get-RegMappingDoc $docOld
      if ($docOld -cne $docNew) { [void]$stale.Add("doc/device-registry/mapping.md"); if (-not $Check) { Write-Utf8File $docPath $docNew; Write-Ok (T "{0} written from devices/mapping.json" "doc/device-registry/mapping.md") } }
    }
    # a header without device file (renamed or deleted device file)
    if ($Device.Count -eq 0 -and (Test-Path -LiteralPath $genDir)) {
      foreach ($h in @(Get-ChildItem -LiteralPath $genDir -Filter "*.h")) {
        if (-not $want.ContainsKey($h.Name)) { [void]$stale.Add($h.Name + " (" + (T "no device file") + ")"); if (-not $Check) { Remove-Item -LiteralPath $h.FullName; $written++ } }
      }
    }
    if ($Check) {
      if ($stale.Count -gt 0) { foreach ($s in $stale) { Write-Warn (T "not current: {0}" $s) }; $exitCode = 1 }
      else { Write-Ok (T "all {0} generated headers are current" $want.Count) }
    }
    else { Write-Ok (T "{0} header(s) written, {1} unchanged" $written ($want.Count - $written + 0)) }
  }
}
catch {
  Write-Host ("  X " + $_.Exception.Message) -ForegroundColor Red
  $exitCode = 1
}
finally {
  if (Test-Path -LiteralPath $script:TempDir) { Remove-Item -LiteralPath $script:TempDir -Recurse -Force -ErrorAction SilentlyContinue }
}
exit $exitCode
