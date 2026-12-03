# ToDo — OGM-HardwareConfig

**Die eine Liste.** Alles Offene zum Hardware-Generator und den Board-Headern steht hier. Erledigtes wird gelöscht,
nicht abgehakt — was hier steht, steht noch aus.

Stand: **2026-12-03** (Branch `ec/feat-hw-profiler`) · **3 offene Punkte**. Nummeriert nach Priorität; kommt ein
Punkt dazu oder fällt einer weg, wird neu nummeriert.

Regeln: Der Generator gilt für alle OAMs (keine produktspezifischen Sonderwege). Eine Änderung darf bestehende OAMs nicht
brechen: gleiche Parameter-IDs, gleiches Speicherlayout, gleiche Bit-Reihenfolge der Geräteabfrage; ändert sich der
ETS-Inhalt eines OAM, braucht es dort einen Versions-Bump. Skripte bleiben PowerShell 5.1 und ASCII.

## Übersicht, sortiert

Prio 1 = vor dem Push/Merge des Branches, 2 = bald. Aufwand: S = Stunden, M = 1-2 Tage, L = mehr.

| Nr | Thema | Prio | Risiko | Aufwand | Stand |
|---|---|---|---|---|---|
| 1 | PSRAM ESP32: ETS und Firmware-Header reservieren verschieden; PSRAM-Suche an GPIO 16/17 | 1 | hoch | S-M | am Board messen |
| 2 | Windows PowerShell 5.1: CI-Lauf nach dem Push prüfen, dann CI ausbauen | 2 | mittel | S / M | wartet auf Push |
| 3 | Geräte-Editor ohne Ordnerdialog: Startskript mit lokalem Server auf den eigenen Repo-Ordner | 2 | niedrig | M | wenn die Registry beschlossen ist |

### 1 — PSRAM ESP32: ETS und Firmware-Header reservieren verschieden

Gemessen an framework-arduinoespressif32 3.3.7 (2026-11-16, aus den Dateien gelesen):
- Alle vorkompilierten sdkconfigs (esp32, esp32s3, esp32c5) setzen `CONFIG_SPIRAM 1`; `esp32-hal-psram.h` löscht es nur im
  Lib-Builder. `psramInit()` läuft deshalb bei jedem Build (`esp32-hal-misc.c:296-298`), mit oder ohne `BOARD_HAS_PSRAM`.
- Der Firmware-Header (`isReservedGpio`) zählt CS1 (S3: 26, C5: 15) bei `CONFIG_SPIRAM`, also immer; ETS
  (`$CHIP_RESERVED` Cs1) nur mit `BOARD_HAS_PSRAM` in den Build-Flags. Auf einem S3/C5 ohne das Flag bietet ETS den Pin an,
  die Firmware lehnt ihn ab.
- Klassischer ESP32: PSRAM-CS 16, -CLK 17 (`CONFIG_D0WD_PSRAM_CS_IO 16`, `CLK_IO 17`), auf keiner Seite reserviert.
  Gledopto und QuinLED nutzen GPIO 16 als LED-Daten 1, GPIO 17 als Taster, LED7 oder Ethernet-Takt.

Offen: am Board messen, ob die PSRAM-Suche ohne PSRAM die Pins belegt lässt (Spur zum Absturz in NeoPixel-TODO 1). Danach
entscheiden: beide Seiten nach dem tatsächlichen Verhalten angleichen, oder die PSRAM-Suche auf Boards ohne PSRAM abschalten.
GPIO 16 zu sperren nähme Gledopto und QuinLED den ersten LED-Port.

### 2 — Windows PowerShell 5.1: CI-Lauf nach dem Push prüfen, dann CI ausbauen

Der Stand lief nur unter PowerShell 7.6 (macOS). Unter 5.1 nicht belegt sind unter anderem: `Get-OrdinalSorted`
(`foreach` statt `@()` auf einer generischen List, die unter 7.6 wirft), `SHA256CryptoServiceProvider`, die Attributprüfung.
Die CI ruft dafür den Selbsttest auf (`-SelfTest`: Bit-Reihenfolge, Versionswache, Manifest, `<Fixes>`, `-Init`, Sortierung,
PNG, `HardwarePorts.h` mit `-Wextra -Werror`, Demo `-Check`). Danach noch: XSD-Prüfung und Producer-Lauf, Kompilieren von
`HardwareProfileData.h`, ES3-Prüfung der Scripts.

### 3 — Geräte-Editor ohne Ordnerdialog

`doc/device-registry/prototype/editor/device-editor.html` (Konzept, nicht aktiv) liest die Gerätedateien über den Ordnerdialog des Browsers (`showDirectoryPicker`, nur Chrome und
Edge). Wählt man den Repo-Ordner über einen symbolischen Link (z. B. `OpenKNX_Clean/OGM-HardwareConfig` oder
`lib/OGM-HardwareConfig` eines OAM), findet der Editor keine Dateien (gemessen 2026-12-03); erst der echte Ordner geht. Heute
weist der Editor darauf hin. Vorschlag, wenn die Registry kommt: `editor/Start-DeviceEditor.ps1` (PowerShell 5.1) startet einen lokalen HTTP-Server auf
den Ordner, in dem das Skript liegt, und öffnet den Editor; der lädt die Geräteliste über `http://localhost` (Ansatz
`?schema=&file=` gibt es schon) und speichert über den Server in die Datei. Links sind dann egal, und der Ordnerdialog
entfällt.
