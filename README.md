# OGM-HardwareConfig

Hardware-Definitionen für die OpenKNX-Firmware und Registry der Geräte und Applikationen. Aus `devices/` und
`applications/` auf `v1` entsteht der Katalog auf catalog.openknx.de, für die Verwendung in Tools (z.B. OpenKNX Toolbox) und zur automatisierten Dokumentationserstellung (z.B. OpenKNX Anwedner Wiki)

| Pfad | Inhalt |
| --- | --- |
| `include/HardwareConfig.h`, `include/HardwareConfig/` | Header: je Gerät ein Block mit `DEVICE_ID`, `DEVICE_NAME`, `DEVICE_NO` und den Pins, siehe [doc/header.md](doc/header.md) |
| `devices/` | eine JSON-Datei je veröffentlichtem Gerät, siehe [devices/README.md](devices/README.md) |
| `applications/` | eine JSON-Datei je Applikation, siehe [applications/README.md](applications/README.md) |
| `release/schema.json` | Schema von `data/openknx-release.json` im Release-Zip; die Datei erzeugt der Release-Build in OGM-Common |
| `scripts/registry/` | Prüfungen der CI, auch lokal lauffähig |

Firmware-Repos binden dieses Repo als `lib/OGM-HardwareConfig` ein.

## Branches

- `v1`: maßgeblicher Stand. Änderungen nur per Pull Request; der Maintainer merged.
- `v1dev`: wird bei jedem Push auf `v1` automatisch auf `v1` vorgespult.

## Änderungen beitragen

Anleitung mit allen Fällen (neues Gerät, Gerät ändern, neue Applikation oder AppId …):
[doc/aenderungen.md](doc/aenderungen.md).
