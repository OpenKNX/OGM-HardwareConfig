# Applikationsliste

Verbindliche Liste der OpenKNX-Applikationen, eine Datei je Applikation. Sie ist die Quelle für Namen,
Stammdaten und Varianten (AppIds); ihre Repos sind zugleich die Repos, deren Releases in den Katalog auf
catalog.openknx.de kommen. Eine Applikation ohne Datei hier erscheint dort nicht.

- Der Aggregator im Repo [OpenKNX/OpenKNX.github.io](https://github.com/OpenKNX/OpenKNX.github.io) nimmt die
  Stammdaten aus diesen Dateien; Änderungen wirken mit seinem nächsten Lauf, ohne neues Release.
- Der Release-Build (OGM-Common) liest den Eintrag aus dem eingebundenen Submodul `lib/OGM-HardwareConfig` und legt
  ihn als `application` in `data/openknx-release.json` des Zips; im OAM-Repo liegt keine Applikationsdatei.

## Aufbau

- `applications/<name>.json`: eine Datei je Applikation, Dateiname = `name`, flach.
- `applications/schema.json`: JSON-Schema; `publisher` ist freier Text wie `vendor` bei den Geräten.

```json
{
  "$schema": "./schema.json",
  "OpenKnxContentType": "OpenKNX/Application",
  "OpenKnxFormatVersion": "v1.0.0",
  "repo": "https://github.com/OpenKNX/OAM-Meter",
  "name": "Meter",
  "productName": "Zählermodul",
  "publisher": "OpenKNX",
  "description": "Zählerfunktionen: Impulszähler, Betriebsstunden, Zwischen- und Tarifzähler, Stromzähler per SML, Wireless M-Bus.",
  "category": "sensor",
  "status": "stable",
  "maintainer": "traxanos",
  "variants": {
    "0xA304": { "type": "release" }
  }
}
```

## Felder

| Feld | Pflicht | Werte |
| --- | --- | --- |
| `$schema` | ja | `./schema.json` (Prüfung im Editor) |
| `OpenKnxContentType`, `OpenKnxFormatVersion` | ja | `OpenKNX/Application`, `v1.0.0` |
| `repo` | ja | volle URL des GitHub-Repos, `https://github.com/<owner>/<repo>` |
| `name` | ja | technischer Name ohne Präfix, Schlüssel der Applikation, zugleich Dateiname; das Repo heißt im Regelfall `OAM-<name>`; ohne `_` (Trenner im Binary-Namen) |
| `productName` | ja | deutscher Anzeigename, genau der `ProductName` in `op:ETS` (für alle Varianten gleich); ein anderer ProductName ist eine eigene Applikation |
| `publisher` | ja | Herausgeber der Applikation, zugleich Anzeigename, z. B. `"OpenKNX"`, `"Smart-MF"`; höchstens 40 Zeichen. Bei einem Hersteller von Geräten wie dessen `vendor` geschrieben; ein neuer Herausgeber wird im PR geprüft |
| `description` | nein | Deutsch, höchstens 400 Zeichen und 4 Zeilen |
| `category` | ja (nicht im Basismodus) | `universal`, `sensor`, `actuator`, `gateway`, `network`, `control`, `other`, siehe [Kategorien](#kategorien) |
| `status` | ja (nicht im Basismodus) | `planned`, `alpha`, `beta`, `stable`, `deprecated`; Reifegrad der Applikation, nicht einer Version |
| `maintainer` | ja | GitHub-Benutzername des Verantwortlichen in der Schreibweise des Kontos |
| `links` | nein | `wiki`, `forum` als https-URL, `docs` als `.md`-Pfad relativ zum Repo |
| `translations` | nein | Reserve für eine spätere Übersetzung, vorerst nicht befüllt: `{ "<Sprachcode>": { "productName"?, "description"? } }`, ISO 639-1, nicht `de` |
| `variants` | ja | je AppId (`0x` + vier Hexziffern in Großbuchstaben wie in `knxprod.h`) ein Objekt mit `type`: `release` oder `dev`; im Basismodus ein leeres Objekt |
| `supersededBy` | nein (nicht im Basismodus) | `name` der Nachfolger-Applikation |
| `catalog` | nein | `basic` für den Basismodus |

## Kategorien

`category` bestimmt, unter welcher Überschrift die Applikation im Wiki und in der Toolbox gruppiert wird.
Maßgeblich ist die Hauptfunktion.

| `category` | Überschrift | Beispiele |
| --- | --- | --- |
| `universal` | Logik und Mehrfachfunktionen | LogicModule, RaumController, StateEngine |
| `sensor` | Sensoren | PresenceModule, SensorModule |
| `actuator` | Aktoren | SwitchActuator, LedDimmer-AB, HeatingActuator |
| `gateway` | Gateways (fremde Busse und Systeme) | ModbusGateway, EnoceanGateway, GW-REG1-Dali |
| `network` | KNX-IP-Router und -Schnittstellen | IP-Router |
| `control` | Taster und Bediengeräte | UP1-Taster, TouchRound, AccessControl |
| `other` | Sonstige | Dummy, GuideLight |

## Regeln

- **AppIds:** Jede AppId gehört zu genau einer Applikation. Eine neue Applikation oder Variante wird hier eingetragen,
  bevor sie veröffentlicht wird; damit ist die AppId vergeben. Auch Varianten ohne Release stehen hier.
- **Interne Entwickler-IDs** mit `OpenKnxId` 0xAF kommen nur in begründeten Ausnahmen hierher. Releases damit
  erscheinen nicht im Katalog.
- **Varianten:** eine AppId mit eigener Haupt-XML, unterschieden über `BuildSuffix` in `op:ETS` bei gleichem
  `ProductName`. `type` ist `dev` genau dann, wenn `BuildSuffix` auf `-Dev` endet. Beta ist keine Variante, sondern
  eine Version, deren `ApplicationName` in `op:ETS` auf `-Beta` endet.
- **Binary-Namen:** Empfohlen ist `[auto]` als `firmwareName` von `Build-Step.ps1`: `name` ist dann der `DEVICE_NAME`,
  das Verzeichnis der `DEVICE_NAME` als Dateiname und die Datei heißt `firmware-<deviceId>`, z. B.
  `OpenKNX REG1 Basismodul` in `OpenKNX-REG1-Basismodul/firmware-REG1-Base.uf2`. Für mehrere Builds für dasselbe Gerät
  gibt es `[auto]_<info>` (`<info>` nur aus `A-Z a-z 0-9 -`): Verzeichnis und Datei enden dann auf `_<info>`, `name` auf
  ` (<info>)`. Die Variante ist nicht Teil der Namen, sie steht in `appId` und `type`. Bestehende Namen nach der früheren
  Konvention `<name>_<deviceId>[_<info>]`, z. B. `Meter_REG1-Base`, bleiben bis zur Umstellung gültig; der Release-Build
  meldet Namen, die von `[auto]` abweichen, als Warnung.
- **Nachfolger:** Übernimmt eine Applikation die AppIds einer anderen (damit die ETS ein Update anbietet), trägt die
  alte `supersededBy` mit dem `name` der neuen. Dann darf die AppId in beiden Dateien stehen. Ohne übernommene AppId
  gibt es kein `supersededBy`; eine eingestellte Applikation hat dann nur `status` `deprecated`.
- **Mehrere Applikationen in einem Repo:** je Applikation eine eigene Datei mit demselben `repo`.
- **Basismodus** (`"catalog": "basic"`): für externe Applikationen im OpenKNX ID-Bereich, siehe [Basismodus](#basismodus).

## Basismodus

Für externe Applikationen im OpenKNX ID-Bereich. Der Eintrag ordnet der Applikation ihre AppIds zu, damit die
Toolbox sie auf einem Gerät erkennt. Erlaubt sind nur `repo`, `name`, `productName`, `publisher`, `maintainer`,
`catalog`, `variants`, `description`, `links`, `translations`. In `variants` steht je AppId ein leeres Objekt ohne
`type`: `"variants": { "0xA304": {} }`.

Folgen im Katalog (catalog.openknx.de):

- `applications.json` enthält die Applikation nur mit diesen Grunddaten, `"catalog": "basic"` und `variants` mit
  allen AppIds, ohne `category` und `status`. Je AppId steht dort ein leeres Objekt; `buildSuffixText` fehlt, weil
  er aus den Releases käme.
- Die Releases des Repos werden nicht gelesen; `releases.json` enthält keine Releases der Applikation.
- In `devices.json` steht die Applikation bei keinem Gerät.

## Prüfung

Bei jedem Pull Request prüft `.github/workflows/application-registry.yml` mit
`scripts/registry/check_applications.py`:

1. Die Datei ist gültig nach `applications/schema.json`.
2. Der Dateiname ist gleich `name` + `.json`.
3. Das Repo existiert, ist öffentlich und heißt genau so (GitHub-API).
4. Das GitHub-Konto `maintainer` existiert und schreibt sich genau so.
5. Keine zwei `name` unterscheiden sich nur in Groß-/Kleinschreibung.
6. Jede AppId steht nur in einer Applikation mit vollem Eintrag, außer zwischen einer Applikation und der in ihrem
   `supersededBy` genannten.
7. `supersededBy` nennt eine Applikation, die hier steht, nicht im Basismodus ist und eine AppId der Applikation übernimmt.

Schlägt die Prüfung fehl, zeigt der Pull Request die Meldungen; der Autor korrigiert im selben PR.

Nur als Warnung, die Prüfung bleibt grün:

8. Eine AppId hat die `OpenKnxId` 0xAF (interne Entwickler-ID).
9. Eine AppId eines Eintrags im Basismodus steht auch in einem anderen Eintrag.

Ob die Einträge zu `op:ETS` im Applikations-Repo passen, prüft der Release-Build und ohne Build der Prüflauf
`lib/OGM-Common/scripts/setup/reusable/Build-ReleaseJson.ps1 Check` im Applikations-Repo.

### Optional: vor dem Pull Request selbst prüfen

```
pip install jsonschema
python scripts/registry/check_applications.py
```

Prüfungen 3 und 4 brauchen Internet. Ohne Verbindung meldet das Skript lokal nur einen Hinweis; `--offline` lässt
sie aus.
