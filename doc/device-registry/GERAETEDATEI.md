# Gerätedatei – einfach erklärt

**Konzept und Autor:** Erkan Çolak · Entwurf vom 2026-11-25

> **Konzept, nicht aktiv.** Die Device-Registry ist ein Vorschlag und wird weder gebaut noch ausgeführt. Ihre Dateien liegen
> als Prototyp unter [`prototype/`](prototype/): `devices/`, `families/`, `editor/`, `generator/`, `include/Generated/`,
> `include/Code/`, `tests/`. Die Pfade in diesem Text beschreiben das Ziel-Layout im Repo (z. B. `devices/` statt
> `doc/device-registry/prototype/devices/`). Quelle der Board-Header sind weiter die Handheader unter `include/HardwareConfig/`.

Für alle, die eine neue Hardware zu OpenKNX bringen und sich nicht mit Headern, Makros oder JSON Schema beschäftigen wollen.

## Vereinfacht erklärt

Jedes Gerät hat **eine Datei**: `devices/<Gerätename>.json`. Darin steht, was auf der Platine ist: welcher Chip, welche
LED an welchem Pin, welche Taster, Ports, Relais, Busse. Mehr nicht.

Braucht ein Board später weitere Eigenschaften, wird die Gerätedatei erweitert – dafür ist das Schema vorgesehen (siehe
„Erweitern und Versionen“ unten). Beispiel: ein Bauteil, das der Generator noch nicht kennt, steht sofort mit eigenem `type`
und seinen Makros in der Datei, ohne neue Schema-Version (`tests/device-registry/valid/reference-all.json`, Bauteil
`vendor-sensor`):

```json
{ "id": "vendor-sensor", "type": "x-vendor-sensor", "pins": { "DATA": 13 }, "standard": false,
  "macros": { "REFHW_VENDOR_SENSOR_GPIO": "pins.DATA" } }
```

Daraus wird im Header `#define REFHW_VENDOR_SENSOR_GPIO 13`. Bewährt sich die Art Bauteil, bekommt sie einen festen Vertrag
in einer neuen Unterversion des Schemas (z. B. 1.0 → 1.1); alte Dateien bleiben gültig.

Alles andere entsteht **automatisch** daraus:

- der Board-Header, den die Firmware braucht,
- die Geräteauswahl und die Port-Listen in ETS (über den HW-Profiler jeder Applikation),
- der Eintrag in Wiki und Toolbox.

Du schreibst nie einen Header von Hand und musst keine Makronamen kennen. Nur wenn ein Board echten **Code** braucht (z. B.
LEDs, die beim Start je nach Frontplatine gewählt werden), kommt eine kleine C-Datei dazu – die meisten Boards brauchen keine.

## In 6 Schritten zur neuen Hardware

| # | Schritt | Womit |
|---|---|---|
| 1 | Editor öffnen: `editor/device-editor.html` in Chrome oder Edge (Doppelklick) | Browser |
| 2 | „Ordner öffnen“ → den Repo-Ordner wählen, den echten Ordner und keinen symbolischen Link darauf (über einen symbolischen Link fand der Editor in Chrome unter macOS keine Dateien); beim nächsten Mal: „Letzten Ordner öffnen“ | Editor |
| 3 | Ein ähnliches Gerät wählen → „Neu als Kopie“, oder ein bestehendes Gerät direkt bearbeiten | Editor |
| 4 | Felder anpassen, bis rechts „✓ Alles gültig“ steht → „Speichern“ | Editor |
| 5 | Header erzeugen: `powershell -File generator/Build-DeviceHeaders.ps1` (ohne PowerShell: die CI bietet die erzeugten Header als Download „generated-headers“ an) | PowerShell |
| 6 | Gerätedatei und erzeugte Header committen, Pull Request; die CI prüft alles | git / GitHub |

Fertig. Zu jedem Feld stehen im Editor rechts Erklärung, Regeln und Beispiele.

## Der Editor

- Eine HTML-Datei, keine Installation, läuft ohne Internet.
- Das Formular wird aus dem Schema gebaut: **jedes Feld des Schemas ist im Editor bearbeitbar**. Kommt ein neues Feld ins
  Schema, kann der Editor es sofort, ohne Änderung am Editor. Ein Feld, das an der Stelle nicht erlaubt ist (Tippfehler,
  falsche Art), zeigt er rot mit ✕ zum Entfernen.
- Bestehende Geräte wählen und bearbeiten, oder ein ähnliches als Kopie für ein neues Gerät anlegen. Bei einer Kopie
  leert der Editor `hwId`, `deviceMacro` und `name` – die gehören dem neuen Gerät. Die id einer bestehenden Datei ändert er
  nicht (ein neues Gerät ist eine Kopie).
- Feld anklicken: rechts stehen Erklärung, Regeln auf Deutsch, Beispiele und die Werte aus den anderen Gerätedateien, jeweils
  mit „übernehmen“; bei einem Fehler steht dort, was zu tun ist.
- Prüft beim Tippen alles, was das Schema prüft (die CI stellt sicher, dass Editor und Schema-Prüfung gleich entscheiden),
  und dazu: doppelte `hwId` und `deviceMacro`, GPIO doppelt belegt, Nummern mit Lücke oder verschoben, Pin passt nicht zum
  Prozessor (gibt es nicht, Flash, nur Eingang), HW-ID-Gruppe und Drittanbieter.
- Art einer LED wechseln (`kind`): der Editor entfernt die Felder der alten Art und legt die der neuen an.
- Reiter „JSON“ zeigt die Datei als Text; dort kann man auch direkt schreiben.
- Speichert direkt in den Ordner (sonst als Download).

## Was steht in einer Gerätedatei?

| Block | Vereinfacht | Beispiel |
|---|---|---|
| `id`, `name` | Kurzname (zugleich Dateiname) und Anzeigename | `"REG1-SA-4xSELV"`, `"OpenKNX REG1 Schaltaktor 4xSELV"` |
| `hwId` | Nummer des Geräts, einmalig, nie wiederverwendet | `"0x1005"` |
| `deviceMacro` | Schalter, mit dem die Firmware für dieses Gerät gebaut wird | `"DEVICE_REG1_SA_4XSELV"` |
| `vendor`, `category`, `status`, `links`, `description` | Angaben für Wiki und Toolbox | `"status": "beta"` |
| `mcu`, `memory` | Prozessor, Flash, PSRAM | `"mcu": "RP2040"` |
| `knx` | Wie KNX angeschlossen ist (TP-Chip an welchem UART, Vorgabe LAN oder WLAN) | `"tp": { "serial": "Serial1", "uart": 0, "rx": 1, "tx": 0 }` |
| `prog` | Programmier-LED und Programmiertaster | `"led": { "kind": "serial", "index": 0, "color": "Red" }` |
| `info` | Gerätekarte in ETS: Text, zweiter Text, Link (QR-Code), Hersteller-Logo | `"text": "…", "url": "https://…"` |
| `components` | Alles andere auf der Platine, je Teil ein Eintrag: Port, Relais, Info-LED, weitere LED, LED-Kette, Taster, Eingänge, I2C-/SPI-Bus mit Display/RTC/Expander, Ethernet, Sensoren | `{ "type": "port", "n": 1, "label": "IO16 (LED 1)", "pins": { "data": 16 } }` |
| LED (`led`) | Eine LED, `kind` sagt welche Art: `gpio` (an einem Pin), `rgb` (drei Pins), `serial` (in der LED-Kette) | `{ "kind": "gpio", "pin": 15, "activeOn": "HIGH" }` |
| `options` | Teile, die nur mit einem Build-Flag gelten (Applikationsboard, externer Flash); eine Option darf Werte des Geräts ersetzen; ein anderes Modul (z. B. XIAO ESP32-S3 Plus) oder andere Ports/Relais/LEDs sind ein eigenes Gerät | `{ "flag": "OKNXHW_REFERENCE_APP_BUTTON", "text": "Applikationsboard mit Taster", … }` |
| `overridable` | Werte, die ein Build-Flag überschreiben darf; mit `with` gelten weitere nur zusammen mit der Vorgabe | `["PROG_BUTTON_PIN", { "macro": "PROG_LED_PIN", "with": ["PROG_LED_PIN_ACTIVE_ON"] }]` |
| `defines` | Weitere Makros, für die es noch kein Feld gibt; die CI listet sie | `{ "SHELLY_PM_ADE7953": null }` |
| `code` | Verweis auf die C-Datei für Code (nur wenn nötig) und welche Makros sie liefert | `{ "file": "HardwareConfig/Code/REFERENCE-All.h", "provides": ["DEVICE_INIT"] }` |
| `source` | Woher die Angaben stammen (an Gerät, Bauteil, Option) | `"Schaltplan V1.2, Blatt 2"` |
| `extends` | Gemeinsames aus einer Familie übernehmen (MCU-Modul, Grundplatine); id, abstract, reference und source werden nicht übernommen | `"extends": ["XIAO-RP2040", "OKNXIAO-V1-KNeoPix"]` |
| weitere | `schemaVersion` (Schema-Version, `"1.0"`), `hardwareName`, `platform`, `formFactor` (Bauform), `network`, `availability`, `translations`, `levelShifter` (Pegelwandler), `debugSerial`, `ledPalette` (LED-Farben), `pinNames` (Pin-Namen eines Moduls), `abstract` (Familie), `reference` (Referenzdatei), `infoLed` (veraltet) – der Editor erklärt jedes Feld | |

Vier Regeln, die man kennen muss:

1. **Nummern bleiben.** Port 3 bleibt Port 3. ETS speichert die Nummer; wer sie ändert, verstellt die Konfiguration beim Kunden. Neues kommt hinten dran.
2. **`hwId` nie wiederverwenden.** Auch nicht für ein entferntes Gerät. Hauptgruppe 0x1 = OpenKNX, 0x2 = Drittanbieter (dann `thirdParty: true`), 0x3 = Community.
3. **Eine Gerätedatei wird nie gelöscht.** Ein Gerät, das es nicht mehr gibt, bekommt `status: deprecated`.
4. **Jeder Pin hat eine Quelle.** Schaltplan, Datenblatt oder Pinbelegung des Herstellers in `source` – nie raten.

## Sind alle Fälle abgedeckt?

Ja: Jede Art Eintrag, die heute in den Board-Headern steht, hat einen Platz – als Feld in der Gerätedatei, wenn sie ein
Fakt ist, oder in der C-Datei, wenn sie Code ist (Bestandsaufnahme über `include/HardwareConfig` am 2026-11-25):

| Heute im Header | Platz |
|---|---|
| Kennung, Name, HW-ID, Drittanbieter, Gerätekarte (`DEVICE_*`, `HW_INFO_*`) | `id`, `name`, `hwId`, `thirdParty`, `info` |
| KNX-Anschluss, Programmier-LED und -Taster, Spannungsausfall (`KNX_*`, `PROG_*`, `SAVE_*`) | `knx`, `prog`, `powerFail` |
| Ports, Relais, Info-LEDs, Status-LEDs, LED-Kette, NeoPixel-LED, Taster, Binäreingänge (`HW_PORT_*`, `HW_RELAY_*`, `INFO<n>_LED_*`, `OPENKNX_SLED_*`, `OPENKNX_SERIALLED_*`, `NEOPIX_LED_*`, `FUNC<n>_BUTTON_PIN`, `OPENKNX_BI_*`) | `components` mit festem Vertrag (`mapping.md`) |
| I2C, SPI, Display, RTC, GPIO-Expander, Ethernet, SD-Karte (`OKNXHW_DEVICE_*`, `OPENKNX_GPIO_*`, `ETH_*`, `PIN_ETH_*`, `PIN_SDCARD_*`) | `components` (Busse) mit ihren Geräten |
| `LED_INIT()` mit LEDs an Pins, RGB-LEDs und LEDs der Kette, z. B. `openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG)` | LED-Fakten (`prog.led`, `info-led`, `user-led`); der Generator schreibt `LED_INIT()` daraus, oder keins, wenn die automatische Verdrahtung von OGM-Common dasselbe tut |
| `LED_INIT()` mit Sonderlogik (Auswahl beim Start, LED nur bei gesetztem Build-Flag, Kette einschalten), `DEVICE_INIT()`, `#ifndef LED_INIT`, `#error` | C-Datei (`code`) |
| Teile je Build-Flag (Applikationsboard, Modul-Variante) | `options` |
| Vorgabe, die ein Build-Flag überschreiben darf (`#ifndef X` … `#define X`, auch verschachtelt) | `overridable` |
| Abschnitte ohne Gerät (Konstanten, externer Flash, Applikationsboard RF2G4 für alle Boards) | gemeinsame Datei `Common.h` (gehört zu keinem Gerät) |
| Herstellereigene Namen (z. B. `QUINLED_ETHERNET_MDC_GPIO`) | `macros` am Bauteil |
| Alles andere ohne eigenen Vertrag | `defines` (die CI listet es) |

Nachweis je Gerät: Bei der Migration erzeugt der Generator aus Gerätedatei und C-Datei den Header und vergleicht ihn mit dem
alten Header – gleiche Makros, gleiche Werte, für jede Build-Flag-Kombination (`rules.md` Prüfung 24). Erst dann wird der
alte Header gelöscht.

## Erweitern und Versionen – vereinfacht

- Jede Datei sagt, für welche Schema-Version sie geschrieben ist: `"schemaVersion": "1.0"`.
- **Neues kommt dazu, nichts verschwindet.** Ein neues Feld ist immer freiwillig und hat eine Vorgabe, die das alte Verhalten
  ergibt. Damit bleibt jede alte Datei gültig (Version 1.0 → 1.1 → 1.2 …).
- Umbenennen, Löschen oder Umdeuten gibt es nur mit einer neuen Hauptversion (2.0). Ein alter Name bleibt bis dahin und ist
  als veraltet markiert.
- Eine ganz neue Art Bauteil braucht keine neue Schema-Version: `type` frei wählen, die Makros unter `macros` eintragen.
  Bewährt es sich, bekommt es später einen festen Vertrag.
- Jede neue Regel im Schema bekommt eine Testdatei in `tests/device-registry/invalid/`, die genau sie verletzt.
- Details: `rules.md`.

## Mit einem KI-Agenten arbeiten

Für alle, die hier einen Agenten für sich arbeiten lassen wollen: Die Anweisung für den Agenten steht in `AGENTS.md`, der
Skill in `devices/SKILL.md`. Beides dem Agenten geben (Claude Code liest `AGENTS.md` bzw. `CLAUDE.md` im Repo;
den Skill nach `.claude/skills/` kopieren). Dann gelten für ihn dieselben Regeln wie hier: nur Gerätedateien (und wo nötig die
C-Datei) ändern, nie einen erzeugten Header, `hwId` nie wiederverwenden, Nummern nie verschieben, jeden Pin mit Quelle,
Prüfung mit ajv vor dem Commit.

## Und danach?

| Wer | Was passiert |
|---|---|
| CI | prüft Gerätedatei, Regeln, Pins je Prozessor, dass die erzeugten Header aktuell sind, und das Hardware-Profil der Demo |
| Firmware | baut mit dem erzeugten Header, Makronamen wie bisher |
| Applikation (OAM) | HW-Profiler laufen lassen: das neue Gerät erscheint in der Geräteauswahl in ETS |
| Wiki, Toolbox | zeigen das Gerät aus denselben Angaben |

Mehr: `ARCHITEKTUR.md` (Aufbau), `mapping.md` (Feld → Makro), `rules.md` (Regeln und Prüfungen).
