# Device-Registry: Konzept „Fakten statt Schalter“

**Konzept und Autor:** Erkan Çolak

> **Konzept, nicht aktiv.** Die Device-Registry ist ein Vorschlag und wird weder gebaut noch ausgeführt. Ihre Dateien liegen
> als Prototyp unter [`prototype/`](prototype/): `devices/`, `families/`, `editor/`, `generator/`, `include/Generated/`,
> `include/Code/`, `tests/`. Die Pfade in diesem Text beschreiben das Ziel-Layout im Repo (z. B. `devices/` statt
> `doc/device-registry/prototype/devices/`). Quelle der Board-Header sind weiter die Handheader unter `include/HardwareConfig/`.

**Stand:** Entwurf vom 2026-11-25 (erste Fassung 2026-11-17). Gegenvorschlag zur Device-Registry auf `origin/v1-registry`
(`devices/*.json`, `devices/schema.json`, `scripts/registry/check_devices.py`).

**Vorbild:** Erkan Çolak hat die QMK „Data Driven Configuration“ (Board-Datei + Schema + Mapping-Tabelle + allgemeiner Generator) als Schablone gewählt, siehe `ARCHITEKTUR.md`.

**Idee:** Eine Gerätedatei beschreibt die Fakten der Hardware mit typisierten Feldern (Pins, LEDs, Ports, Relais, Busse,
Bauteile, Gerätekarte, Bestückungsoptionen). Der Board-Header wird daraus erzeugt, mit denselben Makronamen wie heute. Was
Code ist und kein Fakt, bleibt C in einer kleinen C-Datei je Gerät; die meisten Geräte brauchen keine. Die CI prüft nur.

Dateien im Repo:

| Datei | Inhalt |
|---|---|
| `doc/device-registry/GERAETEDATEI.md` | einfach erklärt: was in einer Gerätedatei steht, neue Hardware in 6 Schritten, alle Fälle abgedeckt, Versionen, Agenten |
| `doc/device-registry/ARCHITEKTUR.md` | Vorbild QMK, Datenfluss, Schichten, Grundsätze, Fakt oder Code, Ablauf einer Änderung, Migration, Phase 2, Abgrenzung zu `v1-registry` |
| `doc/device-registry/mapping.md` | JSON-Feld bzw. Bauteiltyp → Makro mit Quellen; die Tabellen am Ende schreibt der Generator aus `devices/mapping.json` |
| `doc/device-registry/trace.md` | Belegliste der ersten Fassung: jeder Wert der damaligen Beispieldateien → Header-Datei:Zeile (Stand 2026-11-17) |
| `doc/device-registry/rules.md` | Regeln für additive Erweiterungen und die 30 Prüfungen mit Ort (Schema, Editor, Generator, CI) |
| `doc/device-registry/device-registry.yml.pending` | Beispiel-CI (noch nicht aktiv, Ziel `.github/workflows/`): Schema, Gleichlauf Editor/ajv, Regeln, Referenzen (`-Test`), Header aktuell (`-Check`), HW-Profiler; schreibt nie, bietet veraltete Header als Download an |
| `devices/<id>.json` | 127 Gerätedateien (126 aus den Board-Headern migriert, dazu AB-IP-1TP-V14); die 24 REG2-PiPico-Geräte setzen sich über `extends` aus Modul und Bausteinen zusammen |
| `devices/schema.json` | JSON Schema 2020-12 mit deutschen Titeln, Beschreibungen und Beispielen |
| `devices/mapping.json` | die Tabelle Feld → Makro, Werttyp, Bedingung; der Generator liest sie (Vorbild QMK `info_config.hjson`) |
| `devices/mcu-pins.json` | Pins je Prozessor (Anzahl, ungültig, Flash, nur Eingang) mit Quelle in den SDK-Headern |
| `devices/AGENTS.md`, `devices/SKILL.md` | Anweisung und Skill für KI-Agenten (gleiche Regeln wie für Menschen) |
| `families/*.json` | `REFERENCE-Family.json` und 12 REG2-Bausteine: Grundplatine, Save-Interrupt, Module PP/PPW/PP2/PP2W, Gerätedisplay (mit Pico-LED, mit Applikationsboard), Ethernet, RTC, Meter |
| `editor/device-editor.html` | Editor (eine HTML-Datei, offline): bestehende Geräte bearbeiten oder als Kopie neu anlegen; Feldhilfe mit Beispielen; Prüfung beim Tippen |
| `generator/Build-DeviceHeaders.ps1` | Generator (PowerShell 5.1): schreibt die Header, `-Check`, `-Test`, `-Compare` (Nachweis gegen die Handheader), `-Rules [-Base]` |
| `include/HardwareConfig/Generated/` | 127 erzeugte Board-Header und `Devices.h` |
| `include/HardwareConfig/Code/` | C-Dateien: `REFERENCE-All.h` und 22 aus den Handheadern übernommene |
| `tests/device-registry/valid/` | `reference-all.json`, `reference-leds.json` (jedes Feld, jeder Bauteiltyp, jede LED-Art) und die Header, die der Generator daraus schreibt |
| `tests/device-registry/invalid/` | 39 Dateien mit je genau einem Fehler |

**Stand 2026-12-03:** Die Handheader sind nach der Migration weitergelaufen, die Gerätedateien noch nicht. `-Compare`: 81 von
127 Geräten gleich. Abweichend: 18 OpenKNXiao, 18 QuinLED, 2 Gledopto und UP1-GW-UART (Eingangslisten und Modul-Pads aus
a5a2b35 in den Handheadern),
7 Shelly (Modul-Defines, `DEVICE_ID` in Großbuchstaben, Pins des 2PM Gen3 aus 3c957a4). Die Shelly 1PM Mini Gen3, PM Mini Gen3
und Multicolor Bulb Gen3 (0x2512–0x2514) haben noch keine Gerätedatei. `-Check`, `-Test` und `-Rules` (0 Fehler) sind grün.
Bis zum Abgleich gelten die Handheader; die Builds binden nur sie ein.

**Geprüft am 2026-11-25** (Arbeitsstand, nichts committet):
- ajv 8 (2020-12): alle 141 Dateien gültig (126 Geräte, 13 Familien, 2 Referenzen), alle 39 Fehlerdateien abgelehnt.
- Editor-Prüfer und ajv entscheiden bei allen 180 Dateien gleich.
- Editor im Browser (Chrome headless) mit dem ganzen Ordner (126 Geräte, 13 Familien): Liste, Prüfung beim Tippen, Kopie,
  Speichern an Ort und Stelle, id-Änderung abgelehnt, doppelte hwId, Nur-Eingang- und Flash-GPIO, GPIO doppelt, verschobene
  Nummer, Wechsel der LED-Art, JSON-Ansicht, Feldhilfe: alle grün. Jede der 141 Dateien einzeln geöffnet, mit den Familien
  als Nachbarn (`extends`): alle ohne Fehler (161 von 161 Prüfschritten).
- `-Test`: beide Referenz-Header byte-gleich. `-Check`: alle 127 erzeugten Dateien und die Tabellen in `mapping.md` aktuell.
- `-Compare` (Präprozessor, je Gerät ohne Build-Flag, mit `KNX_IP_LAN`/`KNX_IP_WIFI`, mit jedem Flag der Handheader, das das
  Gerät betrifft, und mit jedem Makro, das ein Handheader als Vorgabe schreibt, `#ifndef X` bzw. `#if !defined(X)` vor
  `#define X`, dazu die Alias-Namen aus `#if !defined(X) && !defined(Y)`): **126 von 126 Geräten gleich.**
  14 Hinweise: `DEVICE_FLASH_SIZE_MB` (7 Shelly) und `PROG_LED_PIN_ACTIVE_ON` (7 Shelly) schreibt der Generator in `#ifndef`,
  die Handheader fest; mit einem Build-Flag dafür gilt jetzt das Flag statt einer Neudefinition.
- `-Rules`: 0 Fehler. 195 Hinweise: 122× `defines`, 22× C-Datei, 32× `mcu` fehlt,
  19× Pin, den ein ESP32 mit PSRAM bzw. ein ESP32-S3 mit Octal-Flash/PSRAM selbst braucht: GPIO 16 bei Gledopto 017WL/309WL/
  620WL, QuinLED Uno/Quad V3 und Dig2Go, GPIO 17 bei Gledopto 017WL und den V3 AE-Plus, SPI 35-37 bei REG2-ESP (nur ein Hinweis:
  ohne PSRAM bzw. Octal-Bauform sind die Pins frei).
- CI lokal (siehe unten): alle Schritte grün. Die drei Gegenproben schlagen wie erwartet an.

**Migration:** einmalig mit einem internen Werkzeug aus den Handheadern erzeugt (nicht im Repo). Der Nachweis im Repo ist
`-Compare`; die Handheader bleiben, bis ein Gerät umgestellt ist (Grundsatz 3 in `ARCHITEKTUR.md`).

**REG2 PiPico aus Bausteinen:** hwId `0x11MV` = Modul M (0 Pico, 1 Pico W, 2 Pico 2, 3 Pico 2 W) und Variante V (0 Basis,
1 Display, 2 Display RTC, 3 Display Meter, 4 Ethernet, 5 Ethernet Display). ID und Name folgen demselben Schema:
`REG2-<PP|PPW|PP2|PP2W>-V1[-DD|-DD-RTC|-DD-Meter|-ETH|-ETH-DD]`, „OpenKNX REG2 <PiPico|PiPico W|PiPico2|PiPico2 W> V1
[Display|Display RTC|Display Meter|Ethernet|Ethernet Display]“ (Handheader `REG2/PiPico.h` gleich umgestellt). Eine
Gerätedatei enthält nur Identität und `extends`, z. B. Pico W mit Ethernet und Display: `REG2-PiPico-V1`,
`REG2-PiPico-SaveInterrupt`, `REG2-PPW`, `REG2-Front-DD`, `REG2-App-ETH`, `REG2-Front-DD-OnAppBoard`. Nachweis: die
zusammengesetzten Dateien ergeben dieselben Daten wie vorher (alle 24), die erzeugten Header unterscheiden sich nur in der
Reihenfolge der `defines`, `-Compare` 24 von 24 gleich.

**Stand der Typisierung (gemessen 2026-11-25):** Typisiert sind Kernfelder, Ports, Relais, Info-LEDs (auch am Expander),
LED-Kette, Funktionstaster, Binäreingänge, Status-LEDs, NeoPixel-LED, WLAN-LED, Ethernet (RMII und SPI), SD-Karte, I2C-Busse mit
Display, RTC und GPIO-Expandern, Temperatursensor, Leistungsmessung. Ein Pin, den der Handheader über ein überschreibbares
Makro schreibt, bleibt dieses Makro (`{"symbol": …}`), damit ein Build-Flag ihn weiter verschiebt. Noch in `defines`: 11
Dateien mit zusammen 25 Makros mit Vertrag (von 2949 `defines` in den zusammengeführten Geräten; in den Dateien selbst 2023,
davon 72 in Familien), jeweils mit Grund:
- AB-PRE, -MR16, -WALL, -WALL-OUT: `KNX_UART_RX/TX` ohne `KNX_UART_NUM` (das Schema verlangt `uart`),
- REG1-Base, -Eth, -SEN-Multi: `OPENKNX_SERIALLED_ENABLE` und `OPENKNX_LEDCOLOR_CALIBRATION` ohne Daten-Pin der LED-Kette,
- REG2-ESP-V1, -V1-DD: W5500 über die ESP-IDF-Namen `ETH_PHY_SPI_*` (kein Vertrag), dazu `ETH_PHY_TYPE`/`_ADDR`/`PIN_ETH_RES`,
- REG2-ESP-V1-DD: drei Info-LED-Labels; die LEDs selbst legt `LED_INIT()` in der C-Datei an,
- ADF-ESP32-FEATHER-V2: Vorgabe der Info-LED 1, die LED legt `LED_INIT()` in der C-Datei an,
- Shelly Plus i4: `HW_RELAY_COUNT 0` (kein Relais, also kein Bauteil).

32 Geräte haben kein `mcu`, weil weder Katalog noch Header den Chip nennen: QuinLED Octa und Dig-Next-2, die übrigen Smart-MF
und SOM, SEN-UP1-8xTH, AB-BUT-GIR, AB-PRE-WALL-OUT, AB-IP-1TP (ESP32-P4, fehlt im Schema) und die QuinLED Uno/Quad V4 (siehe
Offen). Die Pin-Prüfung gegen den Chip läuft für die übrigen 94 Geräte; `source` jeder Gerätedatei nennt die Quelle von `mcu`
(Katalog `v1-registry`, Modul-Makro, `HW_INFO_TEXT` oder Header-Zeile). Pins, die als Symbol stehen (`{"symbol": …}`, 19 in 16
Dateien, z. B. die Arduino-Namen D6-D9 bei UP1-WLAN-2xUART), prüft keine Pin-Regel.

**CI lokal getestet (2026-11-25):** Klon des Branches mit Historie, der Arbeitsstand als Wegwerf-Commit, jeder `run:`-Schritt
aus `device-registry.yml.pending` der Reihe nach wie auf GitHub (`$ErrorActionPreference = 'stop'` davor, `exit $LASTEXITCODE`
danach), OGM-Common als frischer Klon von `ec/v1dev-ec`. Abweichungen zu GitHub: macOS mit pwsh 7 statt Windows PowerShell 5.1,
Symlink statt Junction, PlatformIO lokal installiert. Gefunden und behoben: Schema- und Editor-Schritt endeten mit dem Exit-Code
des letzten ajv-Aufrufs (eine Fehlerdatei) und wären auf GitHub immer rot gewesen. Gegenproben: geänderte Gerätedatei ohne neue
Header → `-Check` rot, Artefakt mit dem neuen Header, Zusammenfassung nennt genau die Datei; Tippfehler-Schlüssel → Schema rot;
verschobene Portnummer → `-Rules` meldet Lücke und Verschiebung gegen den Vorgänger-Commit.

**Offen:**
- XIAO ESP32-S3 Plus: KNeoPix V1/V1.5 und Mini V1 führen die zusätzlichen Pins nicht heraus; die Plus-Varianten kommen mit
  OpenKNXiao V2 (KNeoPix und Mini) als eigene Geräte (eigene hwId, D11/D12 = GPIO 38/39, D13-D19, 16 MB Flash laut Seeed-Wiki). Das Flag
  `OKNXHW_OPENKNXIAO_ESP32S3_PLUS` ist aus Xiao.h gestrichen.
- OAM-NeoPixel `HardwareManifest.xml` nennt in `<ReservedPins>` noch `QUINLED_ETHERNET_TXEN_GPIO`. Alle QuinLED-Boards
  schreiben den TX_EN-Pin jetzt als `QUINLED_ETHERNET_TX_EN_GPIO` (Octa V1/V2 vorher fest `TXEN 21`, jetzt per Build-Flag
  überschreibbar wie V4). Kein Header definiert `TXEN` mehr; der Eintrag wirkt nur noch, wenn eine Env den alten Namen als
  Build-Flag setzt (dann sind dieser GPIO und 21 gesperrt). Er fällt mit dem nächsten NeoPixel-Stand weg.
- QuinLED Dig-Uno/Quad V4: das Board nutzt IO7, IO8 (Ethernet) und IO20 (quinled.info Pinout), die es beim ESP32 D0WD nicht
  bzw. nur als Flash-Bus gibt. Welche ESP32-Bauform verbaut ist, nennt keine Quelle; erst dann einen Eintrag in `mcu-pins.json`.
- Demo des HW-Profilers: passt zu OGM-Common `ec/v1dev-ec` auf GitHub (Spaltenbreite in `InfoLed.part.xml` 28 %). Der lokale
  Klon `OpenKNX_Clean/OGM-Common` ist 101 Commits hinter origin (20 %, Stand e721bd6); gegen ihn ist `-Check` der Demo rot.
- Windows PowerShell 5.1 ist nicht lokal gelaufen (nur pwsh 7 auf macOS); die Skripte sind ASCII und ohne PS7-Syntax geschrieben.
- REG2 Pico/Pico 2 ETH-DD (0x1105/0x1125): Save-Interrupt GP21 im Handheader auskommentiert, bei Pico W/Pico 2 W ETH-DD
  und allen ETH ohne Display aktiv; das Display nutzt dort I2C GP22/15, nicht GP21. Ob das Board GP21 belegt, ist offen;
  bis dahin 1:1 abgebildet (die beiden Geräte erben `REG2-PiPico-SaveInterrupt` nicht).
- REG2 Meter-Varianten (0x1103/0x1113/0x1123/0x1133): sollen entfallen. OAM-Meter baut noch auf drei davon
  (`platformio.custom.ini`, `src/main.cpp` mit `OKNXHW_REG2_MSENS_*`, `scripts/Build-Release.ps1`); erst OAM-Meter umstellen.
- REG2 ESP-S3-Pico: der Name von 0x1141 lautet noch „… DeviceDisplay“, bei den PiPico-Geräten jetzt „… Display“.
- Neue REG2-Namen in OAM-IP-Interface und OAM-IP-Router (OpenKNX-Router): ihre erzeugten Hardware-Profile enthalten die alten
  Namen (z. B. 0x1105, 0x1115, 0x1125). Mit diesem Stand verlangt die Versionswache des HW-Profilers dort eine höhere
  ApplicationVersion, wie bei der Demo (3.1 → 3.3); die Slot-Nummern hängen an der hwId und bleiben.
- Shelly Plus 1/1PM: `prog.button.pin` ist `{"symbol": "SHELLY_BUTTON_GPIO"}` (wie im Handheader); diesen Pin prüfen
  die Pin-Regeln deshalb nicht.
- `rules.md` Abschnitt 4.
