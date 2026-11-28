#Requires -Version 5.1
<#
Open =
-----+  ConfigTransferMap
= KNX   2026 OpenKNX - Erkan Colak

FILEPATH: OGM-HardwareConfig/generator/core/ConfigTransferMap.ps1

.SYNOPSIS
    Board dependent parameters for OFM-ConfigTransfer: the object uctHardware in the generated script.

.DESCRIPTION
    Part of Build-HardwareProfile.ps1, dot-sourced into its script scope (uses its constants and $script: state).
    The import of OFM-ConfigTransfer reads uctHardware to adapt a transfer string to the selected board: a port of
    another board to the port with the same label, a value of a filtered list also into the short list of the selected
    board (<Filters>), a fixed setting (<Fixes>) to the value of the selected board.
    Port families come from templates: @hw/BoardParameter.xml with Part = 'Parameter' and Transfer = 'ports' registers
    the parameter name of every board (Register-TransferFamily, Add-TransferMember).
    Functions: Reset-TransferFamilies, Register-TransferFamily, Add-TransferMember, Add-TransferFiller, ConvertTo-TransferName,
    ConvertTo-TransferPattern, New-ConfigTransferMapJs.

.NOTES
    AUTHOR : Erkan Colak
    Windows PowerShell 5.1 compatible, pure ASCII.
#>

# @brief Forget the port families of an earlier product (one run renders the templates of one product)
function Reset-TransferFamilies {
  $script:TransferFamilies = New-Object System.Collections.Generic.List[object]
  $script:TransferFillers = New-Object System.Collections.Generic.List[string]
}
Reset-TransferFamilies

# @brief New port family of one template call; returns it for Add-TransferMember. Kind: ports (value = port number - 1);
#        List: the port list of the value (<Ports list="Name">), "" = the HW_PORT_* ports
function Register-TransferFamily([string]$Kind, [string]$List = "") {
  if (@("ports") -cnotcontains $Kind) { throw ("BoardParameter: Transfer must be 'ports', got '{0}'" -f $Kind) }
  $family = @{ Kind = $Kind; Names = [ordered]@{}; List = $List }
  $script:TransferFamilies.Add($family)
  return $family
}

# @brief Parameter name of one board in a port family; returns "" (used inside {{ }} of a template)
function Add-TransferMember($Family, [string]$Name, [int]$Slot) {
  if ($null -eq $Family) { return "" }
  $Family.Names["$Slot"] = ConvertTo-TransferName $Name
  return ""
}

# @brief Filler value of a port type of a board without ports (@hw/PortListTypes.xml EmptyFillerValue): no port on any
#        board; returns "" (used inside {{ }} of a template)
function Add-TransferFiller([string]$Value) {
  if ($Value -ne "" -and -not $script:TransferFillers.Contains($Value)) { $script:TransferFillers.Add($Value) }
  return ""
}

# @brief Name as OFM-ConfigTransfer lists it: the channel token of a channel template becomes "~"
function ConvertTo-TransferName([string]$Name) { return ($Name -replace '%C{1,3}%', '~') }

# @brief Regular expression (JavaScript source) for names with producer tokens (channel token "~", other tokens any text),
#        or for a ParameterRef id with module digits (Ref: from "_" after the application id to the end)
function ConvertTo-TransferPattern([string]$Text, [switch]$Ref) {
  # a ParameterRef id is matched from "_" after the application id (ETS: M-00FA_A-..._UP-..._R-...)
  if ($Ref) {
    $Text = $Text -replace '^%AID%', ''
    # a token names a number of a module or template the generator does not know: the pattern would match other modules
    if ($Text.Contains('%')) { throw ("ConfigTransferMap: ref with producer tokens is not supported: {0}" -f $Text) }
  }
  $parts = [regex]::Split($Text, '(%[A-Za-z_]+(?:[+-]\d+)?%)')
  $sb = New-Object System.Text.StringBuilder
  foreach ($part in $parts) {
    if ($part -cmatch '^%C{1,3}%$') { [void]$sb.Append($(if ($Ref) { '\d+' } else { '~' })) }
    elseif ($part -cmatch '^%[A-Za-z_]+(?:[+-]\d+)?%$') { [void]$sb.Append($(if ($Ref) { '\d+' } else { '.*' })) }
    else { [void]$sb.Append([regex]::Escape($part)) }
  }
  if ($Ref) { return $sb.ToString() + '$' }
  return '^' + $sb.ToString() + '$'
}

# @brief JavaScript number for a raw value, else a string
function ConvertTo-TransferValue([string]$Value) {
  $n = 0L
  if ([long]::TryParse($Value, [ref]$n)) { return [string]$n }
  return (ConvertTo-JsString $Value)
}

# @brief Script part: var uctHardware = { select, boards, families, filters, fixes } (ES3: no trailing commas)
function New-ConfigTransferMapJs($M, $Boards) {
  $p = $M.Prefix
  $sb = New-Object System.Text.StringBuilder
  [void]$sb.AppendLine("// OFM-ConfigTransfer: board dependent parameters, read by the import to adapt a transfer string to the selected board")
  [void]$sb.AppendLine("var uctHardware = {")
  [void]$sb.AppendLine("    select: " + (ConvertTo-JsString "${p}_HardwareSelect") + ",")
  # boards: slot, name, port labels by port value (port number - 1; a port <Ports use> leaves out is null); lists: the same for
  # every further port list (<Ports list="Name">)
  $labelsOf = {
    param($Entries)
    $max = 0; foreach ($port in @($Entries)) { if ($port.N -gt $max) { $max = $port.N } }
    $labels = @()
    for ($n = 1; $n -le $max; $n++) {
      $port = @(@($Entries) | Where-Object { $_.N -eq $n })
      $labels += $(if ($port.Count -gt 0) { ConvertTo-JsString $port[0].Label } else { "null" })
    }
    "[" + ($labels -join ", ") + "]"
  }
  $rows = @()
  foreach ($b in $Boards) {
    $lists = ""
    if (@($M.PortLists).Count -gt 0) {
      $parts = @($M.PortLists | ForEach-Object { "{0}: {1}" -f $_, (& $labelsOf (Get-BoardPortList $b $_)) })
      $lists = ", lists: { " + ($parts -join ", ") + " }"
    }
    $rows += ("        {0}: {{ slot: {1}, name: {2}, ports: {3}{4} }}" -f $b.HwId, $b.Slot, (ConvertTo-JsString $b.Name), (& $labelsOf $b.Ports), $lists)
  }
  [void]$sb.AppendLine("    boards: {")
  if ($rows.Count -gt 0) { [void]$sb.AppendLine(($rows -join ",`n")) }
  [void]$sb.AppendLine("    },")
  # port families: one parameter per board (templates with Transfer = 'ports')
  $rows = @()
  foreach ($f in $script:TransferFamilies) {
    $names = @($f.Names.Keys | ForEach-Object { "{0}: {1}" -f $_, (ConvertTo-JsString $f.Names[$_]) })
    $list = $(if ($f.List) { ", list: " + (ConvertTo-JsString $f.List) } else { "" })
    if ($names.Count -gt 0) { $rows += ("        {{ names: {{ {0} }}{1} }}" -f ($names -join ", "), $list) }
  }
  [void]$sb.AppendLine("    families: [")
  if ($rows.Count -gt 0) { [void]$sb.AppendLine(($rows -join ",`n")) }
  [void]$sb.AppendLine("    ],")
  # filler values of port types of boards without ports: no port, valid only on such a board
  [void]$sb.AppendLine("    fillers: [" + (@($script:TransferFillers | ForEach-Object { ConvertTo-TransferValue $_ }) -join ", ") + "],")
  # filtered lists: the short list (slot) of every board that has one, and the values of each short list
  $rows = @()
  if ($M.Filters) {
    foreach ($f in $M.Filters.Items) {
      $slots = @(); $values = [ordered]@{}
      foreach ($b in $Boards) {
        $key = $b.FilterKeys[$f.Name]
        if (-not $key) { continue }
        $slot = $f.SetSlots[$key]
        $slots += ("{0}: {1}" -f $b.HwId, $slot)
        if (-not $values.Contains("$slot")) { $values["$slot"] = (@($f.KeySets[$key]) | ForEach-Object { [string]$_ }) -join ", " }
      }
      if ($slots.Count -eq 0) { continue }
      $vals = @($values.Keys | ForEach-Object { "{0}: [{1}]" -f $_, $values[$_] })
      $rows += ("        {{ carrier: {0}, slots: {{ {1} }}, values: {{ {2} }} }}" -f (ConvertTo-JsString (ConvertTo-TransferPattern $f.Carrier.Name)), ($slots -join ", "), ($vals -join ", "))
    }
  }
  [void]$sb.AppendLine("    filters: [")
  if ($rows.Count -gt 0) { [void]$sb.AppendLine(($rows -join ",`n")) }
  [void]$sb.AppendLine("    ],")
  # fixed settings: the value of every board with a fix (show="editable" is a default the user may change: not fixed).
  # Only refs with module digits: a ref with producer tokens names a parameter number of a module or template the generator
  # does not know, its pattern would also match that number in every other module and channel.
  $rows = @()
  if ($M.Fixes) {
    foreach ($f in $M.Fixes.Items) {
      if ($f.Show -ceq "editable" -or $f.Tokens) { continue }
      $values = @()
      foreach ($g in (Get-FixGroups $M $Boards $f)) {
        foreach ($id in ("$($g.Ids)" -split ' ')) {
          if ($id -and $id -cne $NEVER_MATCH) { $values += ("{0}: {1}" -f $id, (ConvertTo-TransferValue $g.Value)) }
        }
      }
      if ($values.Count -eq 0) { continue }
      $rows += ("        {{ ref: {0}, values: {{ {1} }} }}" -f (ConvertTo-JsString (ConvertTo-TransferPattern $f.Ref -Ref)), ($values -join ", "))
    }
  }
  [void]$sb.AppendLine("    fixes: [")
  if ($rows.Count -gt 0) { [void]$sb.AppendLine(($rows -join ",`n")) }
  [void]$sb.AppendLine("    ]")
  [void]$sb.AppendLine("};")
  return $sb.ToString()
}
