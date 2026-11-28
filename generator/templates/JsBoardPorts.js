@@# JavaScript object entries: the port labels of every board with ports, indexed by the port value
@@# (hardware port number - 1); a port that <Ports use> leaves out is null
@@#   <Indent><Key>: [  // <name>
@@#   <Indent>  'label',
@@#   <Indent>][,]
@@# List = a further port list (<Ports list="Name">) instead of the HW_PORT_* ports
@@# Params: Indent, Key (template with $b), List
@@params List
@@default Indent = "  "
@@default Key = '0x{{X4 $b.HwId}}'
@@set $list = Select-TBoards $Boards { @(Get-BoardPortList $_ $P.List).Count -gt 0 }
@@for $b in $list
@@set $entries = @(Get-BoardPortList $b $P.List)
{{$P.Indent}}{{Expand $P.Key}}: [  // {{$b.Name}}
@@for $n in (Range 1 (MaxOf $entries { $_.N } 0))
@@set $port = @($entries | Where-Object { $_.N -eq $n })
{{$P.Indent}}  {{ if ($port.Count -gt 0) { "'" + (JsSq $port[0].Label) + "'" } else { 'null' } }}{{ if (-not $last) { ',' } }}
@@end
{{$P.Indent}}]{{ if (-not $last) { ',' } }}
@@end
