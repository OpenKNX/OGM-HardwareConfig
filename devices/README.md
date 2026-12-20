# Device-Registry

Verbindliche Liste der veröffentlichten OpenKNX-Geräte, mit der `DEVICE_ID` aus den Headern als Schlüssel.
Wesentliche Quelle für den Geräte-Katalog auf catalog.openknx.de/devices.json

## Aufbau

- `devices/<DEVICE_ID>.json`: eine Datei je Gerät, flach, ohne Unterordner.
- `devices/schema.json`: JSON-Schema für die Gerätedateien. Alle Wertelisten stehen hier, auch `platform`; eine neue
  Plattform kommt per PR ins Schema.

Der Header bleibt die Quelle für `DEVICE_ID`, `DEVICE_NAME` und `DEVICE_NO`. Ein Gerät steht in der Registry, sobald seine
Datei per PR angelegt ist; Makros ohne Datei (Hilfsmakros, Entwicklungsboards, Unveröffentlichtes) sind kein Fehler.

Bilder liegen nicht hier, sondern im Repo [OpenKNX/OpenKNX.github.io](https://github.com/OpenKNX/OpenKNX.github.io)
unter `data/devices/img/<DEVICE_ID>.jpg` (quadratisch, mindestens 500 × 500 Pixel). Dort liegt auch der Aggregator,
der daraus und aus diesen Dateien `devices.json` erzeugt. Bei einem neuen Gerät zuerst die Gerätedatei hier,
danach das Bild dort per PR einreichen.

## Felder

| Feld | Pflicht | Werte |
| --- | --- | --- |
| `$schema` | ja | `./schema.json` (Prüfung im Editor) |
| `OpenKnxContentType`, `OpenKnxFormatVersion` | ja | `OpenKNX/Device`, `v1` |
| `id` | ja | `DEVICE_ID`, gleich dem Dateinamen; `A-Z a-z 0-9 -`, ohne `_` (Trenner im Binary-Namen, siehe `applications/README.md`) |
| `name` | ja | genau der `DEVICE_NAME` aus dem Header |
| `no` | ja | Gerätenummer, genau die `DEVICE_NO` aus dem Header, als Text vierstellig hexadezimal mit Großbuchstaben, z. B. `"0x0340"` (siehe unten) |
| `vendor` | ja | Hersteller, zugleich Anzeigename, in seiner Schreibweise, z. B. `"OpenKNX"`, `"Smart-MF"`; höchstens 40 Zeichen. `publisher` seiner Applikationen schreibt ihn gleich; ein neuer Hersteller wird im PR geprüft |
| `maintainer` | ja | GitHub-Benutzername des Verantwortlichen für das Gerät, in der Schreibweise des Kontos, z. B. `"Ing-Dom"` |
| `category` | ja | `universal`, `gateway`, `sensor`, `actuator`, `binary-input`, `control`, `other`, siehe [Kategorien](#kategorien) |
| `platform` | nein | `REG1`, `REG2`, `UP1` |
| `formFactor` | ja | `type`: `reg`, `up`, `ap`, `other`; `units` (Teilungseinheiten) Pflicht bei `reg`, sonst nicht erlaubt; `frame` Pflicht bei `up` (`true` = mit Tragring auf der Dose, im Schalterprogramm; `false` = in der Dose), sonst nicht erlaubt |
| `mcu` | ja | `RP2040`, `RP2350`, `ESP32`, `ESP32-S3` |
| `network` | ja | Anschlüsse zur Steuerungsebene, mindestens einer: `knx-tp`, `knx-rf`, `lan`, `wlan`. KNX/IP ist ein Firmware-Feature und braucht einen IP-fähigen Anschluss |
| `power` | ja | mögliche Versorgungen, jede reicht allein: `knx-tp` (KNX-Bus TP), `dc`, `ac`, `poe`, `usb` |
| `status` | ja | `planned`, `alpha`, `beta`, `stable`, `deprecated`; Reifegrad der Hardware, unabhängig von den Applikationen; `deprecated` = nicht mehr erhältlich oder abgelöst |
| `availability` | ja | Bezugsform, wie das Gerät angeboten wird oder wurde, mindestens einer von `opensource` (EDA/CAD-Quellen unter offener Lizenz), `kit` (Bausatz), `pcb` (Platine), `device` (fertig aufgebautes Gerät); bleibt bei einem nicht mehr erhältlichen Gerät stehen, das sagt `status: deprecated` |
| `description` | nein | Deutsch, höchstens 400 Zeichen und 4 Zeilen |
| `translations` | nein | Reserve für eine spätere Übersetzung, vorerst nicht befüllt: `{ "<Sprachcode>": { "name"?, "description"? } }`, Sprachcode nach ISO 639-1, nicht `de` |
| `links` | nein | `source` (Bezugsquelle), `forum` (Thread im knx-user-forum), `hardware` (Repo, Schaltplan), `wiki` (nur wenn abweichend von `https://device.openknx.de/<id>`; fehlt dort die Weiterleitung, hat das Gerät keinen Wiki-Link) |

## Kategorien

`category` bestimmt, unter welcher Überschrift das Gerät in der Geräteübersicht im Wiki steht.

| `category` | Überschrift im Wiki | Beispiele |
| --- | --- | --- |
| `universal` | Universal- / Logikmodule | REG1-Base, REG1-LAN-Base |
| `gateway` | Gateways und Koppler | REG1-Dali, REG1-LAN-TP-Base, UP1-GW-IR |
| `sensor` | Sensormodule | UP1-SEN-8x, REG1-SEN-Multi, AB-PRE |
| `actuator` | Aktormodule | REG1-SA-4xSELV |
| `binary-input` | Binäreingänge | |
| `control` | Taster und Bediengeräte | UP1-TAS-4x, AB-BUT-GIR |
| `other` | Sonstige | PiPico-BCU-Connector |

Geräte mit `status` `deprecated` stehen auf der Seite der OpenKNX-Geräte unter „alte Geräte“; das ergibt sich aus
dem Status, nicht aus `category`.

## Gerätenummer (`DEVICE_NO`)

Neben der Text-ID hat ein Gerät eine Nummer, für Stellen, die nur mit Zahlen umgehen können (z. B. ETS-Parameter).
Sie steht im Header-Block und, wenn das Gerät in der Registry ist, als Pflichtfeld `no` in der Gerätedatei:

```
#ifdef DEVICE_UP1_GW_RS485
    #define DEVICE_ID "UP1-GW-RS485"
    #define DEVICE_NAME "OpenKNX UP1 RS485 Gateway"
    #define DEVICE_NO 0x0340
    ...
```

- 16 Bit, geschrieben als vierstellige Hexzahl; `0x0000` und `0xFFFF` sind ungültig.
- Eindeutig über alle Geräte, auch gegenüber den `DEVICE_HW_ID`-Werten anderer Geräte.
- Eine Nummer wird nie geändert und nie neu vergeben, auch nicht nach dem Entfernen eines Geräts.
- Schema `0xHUVV`: `H` Hauptgruppe, `U` Untergruppe (Plattform bzw. Hersteller), `VV` Gerät. Ein neues Gerät nimmt die
  nächste freie Nummer seiner Untergruppe, ein neuer Hersteller die nächste freie Untergruppe.

| Bereich | Inhalt |
| --- | --- |
| `0x0___` | Geräte von Ing-Dom; mit Artikelnummer im Shop diese in Hex-Schreibweise (Artikel 0340 → `0x0340`) |
| `0x1___` | weitere OpenKNX-Hardware, je Plattform eine Untergruppe: `0x11` REG2-PiPico, `0x13` Xiao |
| `0x2___` | Drittanbieter, je Hersteller eine Untergruppe: `0x20` Gledopto, `0x21` QuinLED, `0x22` Adafruit, `0x23` Smart-MF, `0x24` AB-SmartHouse, `0x25` Shelly |
| `0x3___` | Community-Geräte |
| `0x4___`–`0xF___` | reserviert |

## Prüfung

Bei jedem Pull Request prüft `.github/workflows/device-registry.yml` mit `scripts/registry/check_devices.py`:

1. Die Datei ist gültig nach `devices/schema.json`, und der Dateiname ist gleich `id`.
2. Ein Makro in den Headern ergibt genau diese `DEVICE_ID` (Auflösung per C-Präprozessor wie im Firmware-Build).
3. `name` ist gleich dem `DEVICE_NAME` dieses Makros.
4. `no` ist gleich der `DEVICE_NO` dieses Makros.
5. Jede `DEVICE_NO` gehört zu genau einer `DEVICE_ID` und kommt auch als `DEVICE_HW_ID` keines anderen Geräts vor.
6. Das GitHub-Konto `maintainer` existiert und schreibt sich genau so (Abfrage über die GitHub-API).

Schlägt die Prüfung fehl, zeigt der Pull Request die Meldungen; der Autor korrigiert im selben PR.

Nur als Warnung, die Prüfung bleibt grün:

7. Ein Makro ergibt denselben `DEVICE_NAME` wie ein Gerät der Registry, aber eine andere `DEVICE_ID`. Das deutet
   auf einen zweiten Header-Block für dieselbe Hardware; Firmware mit diesem Makro meldet eine ID, die die Registry
   nicht kennt.

### Optional: vor dem Pull Request selbst prüfen

Wer eine Gerätedatei anlegt oder ändert, kann dieselbe Prüfung vorab auf dem eigenen Rechner laufen lassen und
spart sich so Korrekturrunden im PR. Nötig ist das nicht, die CI prüft ohnehin. Voraussetzungen sind Python mit
dem Paket `jsonschema` und der C-Präprozessor `cpp` (Teil von gcc, unter Windows z. B. über MSYS2):

```
pip install jsonschema
python scripts/registry/check_devices.py
```

Prüfung 6 braucht Internet. Ohne Verbindung meldet das Skript lokal nur einen Hinweis; `--offline` lässt sie aus.
