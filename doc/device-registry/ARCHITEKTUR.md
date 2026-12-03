# Architektur: Gerätedatei, Board-Header, HW-Profiler

**Konzept und Autor:** Erkan Çolak · Entwurf vom 2026-11-25

> **Konzept, nicht aktiv.** Die Device-Registry ist ein Vorschlag und wird weder gebaut noch ausgeführt. Ihre Dateien liegen
> als Prototyp unter [`prototype/`](prototype/): `devices/`, `families/`, `editor/`, `generator/`, `include/Generated/`,
> `include/Code/`, `tests/`. Die Pfade in diesem Text beschreiben das Ziel-Layout im Repo (z. B. `devices/` statt
> `doc/device-registry/prototype/devices/`). Quelle der Board-Header sind weiter die Handheader unter `include/HardwareConfig/`.

Eine Gerätedatei beschreibt die Fakten eines Geräts. Daraus entstehen der Board-Header (Firmware), das Hardware-Profil
jeder OAM (ETS, Firmware) und der Gerätekatalog (Wiki, Toolbox). Jeder Fakt steht an genau einer Stelle. Was Code ist und
kein Fakt, bleibt C, in einer kleinen C-Datei je Gerät; die meisten Geräte brauchen keine.

## Vorbild: QMK Data Driven Configuration

Erkan Çolak hat für dieses Konzept die „Data Driven Configuration“ der Tastatur-Firmware QMK als Schablone gewählt
([Dokumentation](https://docs.qmk.fm/data_driven_config), [info.json](https://docs.qmk.fm/reference_info_json)). QMK hatte dasselbe
Problem – jedes Board ein `config.h` voller `#define`s – und hat es so gelöst:

| QMK | hier |
|---|---|
| `info.json` je Board: die Fakten | `devices/<id>.json` |
| JSON-Schema der Board-Datei | `devices/schema.json` |
| Mapping-Dateien als Daten (`data/mappings/info_config.hjson`: JSON-Feld → `config.h`-Makro, Werttyp) | `devices/mapping.json` (Feld bzw. Bauteiltyp → Makro, Werttyp) |
| allgemeiner Generator, liest das Mapping und schreibt `config.h` | `generator/Build-DeviceHeaders.ps1` |
| `config.h` von Hand bleibt für Sonderfälle | `defines` und die C-Datei (`code`) |

Folge für die Erweiterung: Ein neues typisiertes Feld braucht einen Schema-Eintrag und eine Zeile in `devices/mapping.json`;
am Generator ändert sich nichts, Editor und Prüfung folgen dem Schema von selbst. Der Generator enthält nur, was für alle
Geräte gleich ist (erzeugtes `LED_INIT()`, Kodierung der Expander-Pins, `overridable`, `options`, Einbinden der C-Datei).
Die Tabellen am Ende von `mapping.md` schreibt der Generator aus `devices/mapping.json`; `-Check` meldet sie als veraltet,
wenn jemand die Tabelle ändert und den Generator nicht laufen lässt. Doku und Generator laufen so nicht auseinander.

## Datenfluss

```
 devices/<id>.json   families/<id>.json            Gerätedatei, Familie: Fakten (von Hand oder mit dem Editor, per PR)
 include/HardwareConfig/Code/<id>.h                C-Datei: Code, nur wo nötig (von Hand)
            |
            |  Registry-Generator (generator/Build-DeviceHeaders.ps1), vom Autor ausgeführt
            v
 include/HardwareConfig/Generated/<id>.h            Board-Header (erzeugt, nie von Hand; bindet die C-Datei ein)
            |
            +--> Firmware-Build der OAM             #ifdef <deviceMacro>, Makronamen wie heute
            |
            +--> HW-Profiler + Manifest der OAM --> Hardware-Profil (ETS-Teile, HardwareProfileData.h)

 devices/<id>.json --> Aggregator (OpenKNX.github.io) --> devices.json --> Wiki, Toolbox

 CI: prüft Gerätedateien, Header und Hardware-Profil der Demo; schreibt nie selbst.
```

## Schichten

| Schicht | Datei | Pflege | Inhalt | Nicht erlaubt |
|---|---|---|---|---|
| Gerätedatei | `devices/<id>.json` | von Hand / Editor | Katalog und Fakten: HW-ID, Pins, Bauteile, LEDs, Ports, Relais, Busse, Speicher, Gerätekarte, Bestückungsoptionen, Quellen | Code, Produktlogik, OAM-Namen, Build-Flags einer Env |
| Familie | `families/<id>.json` (`abstract`) | von Hand / Editor | gemeinsame Teile: MCU-Modul, Grundplatine, Pin-Namen | eigene HW-ID, Katalogeintrag |
| C-Datei | `include/HardwareConfig/Code/<id>.h` | von Hand | Code: LED-Auswahl beim Start, Startsequenzen, Schutzblöcke, `#error` | Fakten (ein Makro, das der Generator schreibt) |
| Schema | `devices/schema.json` | per PR | Felder, Wertebereiche, Hilfetexte und Beispiele | Gerätewerte |
| Pin-Daten | `devices/mcu-pins.json` | per PR | Pins je Prozessor aus den SDK-Headern | Board-Werte |
| Vertrag | `devices/mapping.json` (+ erzeugte Tabellen in `mapping.md`) | per PR | Feld bzw. Bauteiltyp → Makro, Werttyp, Bedingung | Sonderfälle je Gerät |
| Registry-Generator | `generator/Build-DeviceHeaders.ps1` | per PR | liest Gerätedateien, schreibt Board-Header, prüft die Regeln (`rules.md`) | Gerätenamen, Produktnamen, Funktionen im Code |
| Board-Header | `include/HardwareConfig/Generated/` | erzeugt, mit committet | ein Block je Gerät, Makronamen wie heute | Handänderung |
| Header von Hand | `include/HardwareConfig/<Hersteller>/` | von Hand | nur Geräte, die noch nicht migriert sind | ein Gerät, das auch eine Gerätedatei hat |
| HW-Profiler | `generator/Build-HardwareProfile.ps1` | per PR | liest Board-Header und Manifest, baut das Hardware-Profil | Sonderfälle je Gerät, Produkt oder Funktion |
| Manifest | `HardwareManifest.xml` der OAM | OAM | was das Produkt aus den Board-Daten braucht | Board-Fakten |
| Editor | `editor/device-editor.html` | per PR | Gerätedatei bearbeiten, Prüfung beim Tippen | eigene Regeln neben dem Schema (die CI vergleicht beide) |

## Grundsätze

1. **Eine Quelle je Fakt.** Die Gerätedatei ist die Quelle. Board-Header, Hardware-Profil und `devices.json` sind abgeleitet.
2. **Fakten in JSON, Code in C.** Das Schema beschreibt Fakten; es baut keine zweite Sprache für C-Code nach. Was Code ist,
   steht in der C-Datei; die Gerätedatei nennt sie (`code.file`) und die Makros, die sie liefert (`code.provides`).
3. **Ein Gerät an einer Stelle.** Ein Gerät steht entweder in einer Gerätedatei oder in einem Header von Hand, nie in beiden.
4. **Beide Generatoren sind allgemein.**
   - Keine Fachlogik eines Moduls oder Produkts. Der Generator weiß nicht, wofür ein Pin benutzt wird, er reicht nur Board-Daten weiter.
   - Keine Sonderfälle für einzelne Geräte, Produkte oder Funktionen im Generator-Code. Ein konkreter Fall wird in der Gerätedatei bzw. im Manifest der OAM konfiguriert.
   - Keine Kopie eines vorhandenen Bausteins für einen neuen Zweck. Fehlt etwas, wird der vorhandene Baustein allgemein erweitert, sodass jede OAM ihn nutzen kann.
   - Nichts, was in jeder OAM landet, ohne dass ihr Manifest es anfordert.
5. **Makronamen bleiben.** Der erzeugte Header schreibt die Namen von heute; jede OAM baut ohne Änderung weiter.
6. **Nur additiv erweitern.** Innerhalb einer Hauptversion des Schemas nur freiwillige Felder mit Vorgabe (`rules.md` 1).
7. **Nummern bleiben.** Port-, Relais-, Eingangs- und LED-Nummern `n` wandern nie (ETS speichert `n - 1`). Eine HW-ID wird
   nie neu vergeben, auch nicht nach dem Entfernen eines Geräts.
8. **Env-Fakten bleiben in der `platformio.ini`.** `MASK_VERSION` (Build-Flag je Env, OGM-Common `platformio.base.ini`),
   Feature-Schalter wie `NEOPIXEL_DISABLE_2D` und Flash-Layout sind keine Gerätefakten.
9. **Jeder Pin hat eine Quelle.** `source` an Gerät, Bauteil, Bus-Gerät und Option: Schaltplan, Datenblatt, Hersteller-Pinbelegung.
10. **Die CI prüft, sie schreibt nie.** Der Autor erzeugt die Header und committet sie mit; die CI vergleicht (`-Check`), wie
    beim HW-Profiler. Kein Bot-Commit, keine Schreibrechte, gleich für Forks und geschützte Branches.

## Was ist Fakt, was ist Code?

| Fakt (Gerätedatei) | Code (C-Datei) |
|---|---|
| LED an GPIO 15, aktiv bei HIGH, nicht dimmbar | LED-Auswahl beim Start je nach erkannter Frontplatine (REG1 Front) |
| RGB-LED an 16/17/18, aktiv bei LOW | Programmier-LED 2 nur, wenn ein Build-Flag ihren Pin setzt (Adafruit) |
| LED-Kette an GPIO 21 mit 4 LEDs, Versorgung an GPIO 2 | Versorgung der LED-Kette beim Start einschalten (Adafruit) |
| Taster an GPIO 0, INPUT_PULLUP, fallende Flanke | `pinMode` / `digitalWrite` in `DEVICE_INIT()` |
| Applikationsboard als Bestückungsoption mit seinen Pins | `#error` für eine unpassende Kombination von Build-Flags |
| Pin, den ein Build-Flag überschreiben darf (`overridable`) | ein ganzes `LED_INIT()`, das ein Build ersetzen darf (`#ifndef LED_INIT`) |

`LED_INIT()` für gemischte LEDs (Kette und GPIO, RGB, nicht dimmbar) erzeugt der Generator aus den Fakten; nur Sonderlogik
gehört in die C-Datei.

## Bauteile statt Sorten

Eine neue Art Anschluss braucht keinen neuen Code im Generator. Sie ist ein Bauteil in `components[]` (`type`, `n`, `pins`,
`props`), mit Standard-Vertrag (`mapping.md`) oder mit eigenen Makros (`macros`). Eingänge gibt es schon: Bauteil
`binary-inputs` → `OPENKNX_BI_GPIO_COUNT`, `OPENKNX_BI_GPIO_PINS`, `OPENKNX_BI_ONLEVEL` (heute in UP1, Smart-MF, Shelly,
AB-SmartHouse). Der HW-Profiler liest Listen über einen allgemeinen Mechanismus, nicht über eine zweite feste Sorte.

## Ablauf einer Änderung

1. Gerätedatei im Editor anlegen oder ändern, bis „✓ Alles gültig“; speichern. Einfach erklärt: `GERAETEDATEI.md`.
2. `generator/Build-DeviceHeaders.ps1` ausführen; Gerätedatei, erzeugte Header und ggf. C-Datei committen, PR.
3. CI: Schema, Gleichlauf Editor/ajv, Regeln, Header aktuell, Präprozessor, Hardware-Profil der Demo. Sind die Header nicht
   aktuell, liegt der Lauf mit dem Artefakt „generated-headers“ zum Herunterladen bereit.
4. Ändert sich das Hardware-Profil der Demo, schlägt `-Check` fehl: Demo neu erzeugen, ApplicationVersion anheben
   (Versionswache), committen.
5. OAM: Lib-Stand anheben, HW-Profiler laufen lassen, Hardware-Profil committen, bei geändertem ETS-Inhalt die
   Applikationsversion anheben.

## Gerätekarte und Katalog

| Inhalt | Quelle | Leser |
|---|---|---|
| Name, Text, zweiter Text, URL (QR-Code) | `name`, `info.text`, `info.text2`, `info.url` | Board-Header → HW-Profiler → ETS-Seite „Gerät“ |
| Hersteller-Logo | `info.logo` (PNG im Repo, Pfad wie bei `#include`) | Board-Header → HW-Profiler |
| Drittanbieter-Stempel | `thirdParty` | Board-Header → HW-Profiler |
| Gerätefoto | `OpenKNX.github.io`, `data/devices/img/<id>.jpg` | Aggregator → Wiki, Toolbox |
| Katalogfelder | Gerätedatei (Felder von `v1-registry` unverändert, der Aggregator liest sie weiter) | Aggregator → Wiki, Toolbox |

## HW-ID

Schema `0xHUVV` (README des Repos). Hauptgruppe 0x1 OpenKNX, 0x2 Drittanbieter, 0x3 Community, 0xF nur Referenzdateien.
`thirdParty` ist genau in Hauptgruppe 0x2 gesetzt (heute 54 IDs in 0x2 und 54 `DEVICE_THIRD_PARTY`). Die Untergruppe folgt
dem Hersteller (0x20 Gledopto, 0x21 QuinLED, …). Eine Gerätedatei wird nie gelöscht; ein entferntes Gerät bekommt
`status: deprecated` und hält seine ID.

## Migration

Das Migrationsskript arbeitet **halbautomatisch**: Es erzeugt je Gerät einen Vorschlag, ein Mensch prüft ihn, die
Vergleichsprüfung sichert ab. Aus der Präprozessor-Ausgabe lässt sich nicht jedes Feld eindeutig zurückgewinnen (Beispiel:
`INFO1_LED_PIN` ist ein GPIO oder eine Position in der LED-Kette, je nach `OPENKNX_SERIALLED_ENABLE`).

**Migrationsskript** `generator/Convert-HeaderToDevice.ps1` (PowerShell 5.1, liegt im Repo, solange migriert wird):

1. Je Board-Makro (`DEVICE_*`, wie `-ListIds`) den Header durch den Präprozessor (`-dM`), einmal ohne und einmal je
   Build-Flag-Kombination, die die `#if`-Zeilen des Board-Blocks nennen.
2. Gleiche Makros in allen Läufen → Fakten nach `mapping.md`; was keinen Vertrag hat → `defines`.
3. Vom Build-Flag abhängige Teile: Bestückungsoption → `options`; Vorgabe, die ein Flag überschreibt → `overridable`;
   alles andere (Code, `#error`, Schutzblöcke) → C-Datei mit `code.provides`.
4. `LED_INIT()` aus reinen LED-Anlagen (GPIO, GPIO_RGB, Serial) → LED-Fakten; mit Sonderlogik → C-Datei.
5. Katalogfelder aus der Katalogdatei von `v1-registry` übernehmen, falls vorhanden (`schemaVersion`, `deviceMacro`, `hwId`
   kommen dazu; getestet am 2026-11-17: 20/20 gültig).
6. Header aus der neuen Datei erzeugen und gegen den alten Header vergleichen (`rules.md` Prüfung 24: gleiche Makros, gleiche
   Werte, je Build-Flag-Kombination). Erst bei 0 Abweichungen wird der Block im Header von Hand gelöscht.

**Sonderfälle in den Headern heute** (gezählt in `include/HardwareConfig`, Stand 2026-11-25):

| Sonderfall | Anzahl | Ziel |
|---|---|---|
| funktionsartige Makros `LED_INIT()`, `DEVICE_INIT()`, `PROG_LED2_INIT()`, `PROG_LED3_INIT()` | 11, 11, 2, 2 Definitionen (6 weitere `DEVICE_INIT` in AB-SmartHouse sind auskommentiert) | reine LED-Anlagen → LED-Fakten, alles andere → C-Datei |
| `#ifndef`-Vorgaben (Build-Flag darf überschreiben) | 97 `#ifndef` ohne `Helpers/`: `PROG_LED_PIN` 12, `PROG_LED_PIN_ACTIVE_ON` 11, `PROG_BUTTON_PIN` 11, `DEVICE_FLASH_SIZE_MB` 8, `SERIAL_DEBUG` 6, `KNX_UART_TX_PIN`/`_RX_PIN`/`_NUM`, `KNX_SERIAL`, `KNX_IP_LAN`/`_WIFI` je 4, `ETH_PHY_TYPE`/`_POWER`/`_MDIO`/`_MDC`/`_ADDR`, `ETH_CLK_MODE` je 2, 13 einzelne; die 8 `KNX_IP_*` stehen auch in der nächsten Zeile; 5 sind verschachtelt (`PROG_LED_PIN_ACTIVE_ON` nur mit der Vorgabe von `PROG_LED_PIN`); 1 Schutzblock (`#ifndef LED_INIT`, Adafruit) | `overridable` (verschachtelt: `{macro, with}`); Schutzblock → C-Datei |
| Teile je Build-Flag `KNX_IP_LAN` / `KNX_IP_WIFI` | je 19 Bedingungen | `knx.ip.default` (Vorgabe); übrige Teile → `options` oder C-Datei |
| Bestückungsoption per Build-Flag in einem Geräteblock (heute: `ARDUINO_ARCH_ESP32` bei REG2 ESP-S3-Pico, `PROG_LED_PIN2`/`3` bei Adafruit; gemessen 2026-11-25; `OKNXHW_OPENKNXIAO_ESP32S3_PLUS` ist gestrichen, die S3-Plus-Varianten kommen mit OpenKNXiao V2 als eigene Geräte) | 2 Boards | `options` (ESP32-Abschnitt von ESP-S3-Pico), C-Datei (Adafruit `PROG_LED2_INIT()`) |
| Abschnitte ohne Gerät, die ein Build-Flag schaltet (`OKNXHW_REG1_APP_GW_RF2G4`, `OPENKNX_EXTFLASH` / `EXTERNAL_FLASH_MODULE`) | 2 | gemeinsame Teile (siehe unten) |
| `#error` (PiPico.h:562-564, QuinLed/Devices.h:628-633, beide in gemeinsamen Abschnitten, nicht in einem Geräteblock) | 2 | C-Datei des betroffenen Geräts |
| Feature-Schalter per Define (z. B. `OPENKNX_SERIALLED_ENABLE`, `HW_POWER_METER`, `HW_TEMP_SENSOR`, `KNX_IP_*`) | - | Bauteil mit Vertrag, sonst `defines` (Wert `null`) |
| Hilfsmakros des Header-Aufbaus (`QUINLED_HAS_*`, `QUINLED_ESP32_AE_PLUS`, `OKNHW_HAS_SERIALLED_COLOR` mit seiner Auswahl in ESP-S3-Pico.h:66, `SOM_BASE`, `#include` von Teil-Headern) | - | entfallen, das Skript löst sie je Gerät auf; liest eine OAM eines davon, bleibt es über `macros` / `defines` |

Ablauf:

1. `HardwareConfig.h` bindet `Generated/Devices.h` ein.
2. Gerät für Gerät migrieren (Skript, Mensch prüft, Prüfung 24, Block von Hand löschen), ein Commit je Hersteller bzw. Familie.
3. Ist das letzte Gerät eines Headers von Hand migriert, wird der Header gelöscht. Am Ende gibt es nur noch Gerätedateien,
   C-Dateien und erzeugte Header.

## Gemeinsame Teile

Ohne ein Board definieren die Header heute nur die 5 Konstanten `HW_LEVELSHIFTER_*`; dazu kommen Abschnitte, die ein Build-Flag
schaltet, für jedes Board gleich (externer Flash REG2, Applikationsboard RF2G4 am REG1;
gemessen 2026-11-25 über alle 126 Board-Blöcke). Sie gehören zu keinem Gerät und bleiben in einer gemeinsamen Datei
`include/HardwareConfig/Common.h` (von Hand, klein); die Gerätedateien beschreiben nur, was ein Board selbst definiert.

## Release-Seite und Updater

Ziel: Ein Updater liest vom Gerät die HW-ID (Abfrage 158/4) und findet die passende Firmware.

- **OAM-Release:** jedes Release enthält eine erzeugte `supported-devices.json` (je Firmware-Datei `hwId`, `id`, Datei,
  Applikationsversion), geschrieben von `Build-Release` aus den Release-Envs (jede Env kennt ihr Board, die HW-ID kommt aus
  der Registry). Nichts davon wird von Hand gepflegt.
- **Registry:** die Gerätedateien definieren die Geräte (HW-ID, Name, Bild, Katalog). Welche OAM ein Gerät unterstützt, steht
  nicht in der Gerätedatei (das liefe bei jedem Release auseinander); ein Aggregator sammelt die `supported-devices.json` der
  Releases, wie heute `devices.json` fürs Wiki.
- **Updater:** HW-ID → Registry (welches Gerät) → Release-Listen (welche Firmware).
- **Gegenseite in OGM-Common:** der erzeugte Header schreibt die Schema-Version (neu: `HW_REGISTRY_SCHEMA_MAJOR` / `_MINOR`),
  OGM-Common prüft sie beim Übersetzen; ein Release von OGM-Common nimmt einen passenden Registry-Stand mit, eine OAM bekommt
  beides mit einem Update.

## Phase 2

Der HW-Profiler liest das zusammengeführte JSON direkt statt der erzeugten Header. Dann braucht das Lesen der Fakten weder
Präprozessor noch PlatformIO-Plattformen; der Header bleibt für die Firmware.

## Abgrenzung zu `v1-registry`

| | `v1-registry` | dieses Konzept |
|---|---|---|
| Quelle für Pins und IDs | Header von Hand | Gerätedatei |
| Gerätedatei | Katalog | Katalog (gleiche Felder) und Fakten |
| Code | im Header | C-Datei je Gerät, nur wo nötig |
| Prüfung | `check_devices.py` (Python): Schema, `DEVICE_ID`/`DEVICE_NAME` gegen Header | PowerShell 5.1 und ajv: Schema, Regeln, Pins je Chip, Header erzeugen, HW-Profiler |
| Board ohne Datei | kein Fehler | im Übergang Header von Hand; danach braucht jedes Board eine Datei (auch Entwicklungsboards, `status: planned`) |
