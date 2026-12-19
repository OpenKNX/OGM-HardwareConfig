# Änderungen an OGM-HardwareConfig

Alle Änderungen kommen per Pull Request gegen `v1`. Niemand pusht direkt auf `v1`; der Maintainer (`Ing-Dom`) prüft
und merged.

## Ablauf

1. Repo forken (Mitglieder der Organisation OpenKNX dürfen stattdessen hier einen Branch anlegen) und einen Branch
   von `v1` abzweigen.
2. Die Dateien ändern, die zum Fall gehören (Tabelle unten). Ein Pull Request behandelt ein Thema, z. B. ein Gerät.
3. Optional lokal prüfen (unten).
4. Pull Request gegen `v1` öffnen. Die CI läuft von selbst:
   - `Device-Registry` bei Änderungen an `devices/`, `include/` oder `scripts/registry/`,
   - `Application-Registry` bei Änderungen an `applications/`, `devices/schema.json` oder `scripts/registry/`.

   Schlägt sie fehl, zeigt der Pull Request die Meldungen. Korrigiert wird im selben Pull Request, mit einem
   weiteren Commit auf denselben Branch.
5. Der Maintainer merged. Danach:
   - `v1dev` wird automatisch auf `v1` vorgespult.
   - Der Katalog auf catalog.openknx.de übernimmt `devices/` und `applications/` beim nächsten Lauf (alle zwei
     Stunden). Toolbox und Wiki lesen ihn; ein neues Firmware-Release ist dafür nicht nötig.
   - Firmware nutzt geänderte Header erst, wenn ihr Repo `lib/OGM-HardwareConfig` auf den neuen Commit hebt. Dasselbe
     gilt für den Applikationseintrag, den der Release-Build als `application` ins Zip schreibt.

## Was wo geändert wird

| Fall | Dateien |
| --- | --- |
| Neues Gerät | Header-Block mit `DEVICE_ID`, `DEVICE_NAME`, `DEVICE_NO` ([header.md](header.md)) und `devices/<DEVICE_ID>.json` ([devices/README.md](../devices/README.md)) im selben Pull Request. Nach dem Merge das Bild per Pull Request in [OpenKNX.github.io](https://github.com/OpenKNX/OpenKNX.github.io): `data/devices/img/<DEVICE_ID>.jpg` |
| Gerätedaten (Status, Beschreibung, Links, Bezugsform …) | nur `devices/<DEVICE_ID>.json` |
| Name eines Geräts | `DEVICE_NAME` im Header und `name` in der Gerätedatei, im selben Pull Request |
| Pins, Peripherie | nur der Header-Block |
| Gerät nicht mehr erhältlich oder abgelöst | `status` `deprecated` in der Gerätedatei; Datei, Header-Block und `DEVICE_NO` bleiben |
| Hardware firmwareseitig inkompatibel | neues Gerät mit neuer `DEVICE_ID`; das alte bekommt `status` `deprecated` |
| Neue Applikation | `applications/<name>.json` ([applications/README.md](../applications/README.md)), vor dem ersten Release |
| Neue Variante oder AppId | Eintrag in `variants` der Applikation, bevor die AppId veröffentlicht wird |
| Stammdaten einer Applikation (Beschreibung, Status, Links …) | nur `applications/<name>.json` |
| Applikation eingestellt | `status` `deprecated`; übernimmt eine andere Applikation ihre AppIds, zusätzlich `supersededBy` |
| Neuer Hersteller | keine eigene Datei: `vendor` in der Gerätedatei bzw. `publisher` in der Applikation, gleich geschrieben; der Maintainer prüft ihn im Pull Request |

## Neues Gerät: Bedingungen

Ein Gerät bekommt eine Datei in `devices/`, wenn alle drei gelten:

- Es hat eine eigene Seite im OpenKNX-Wiki.
- Es ist oder war erhältlich: als Bausatz, Platine, Fertiggerät oder mit offenen Quellen.
- Es gibt ein Firmware-Release, dessen Binary seine `DEVICE_ID` meldet.

Die Gerätenummer `DEVICE_NO`: Ein OpenKNX-Gerät mit Artikelnummer im Shop trägt diese in Hex-Schreibweise. Sonst im
Pull Request nach einer Nummer fragen; der Maintainer vergibt sie. Eine Nummer wird nie geändert und nie neu vergeben.

`links.wiki` nur eintragen, wenn `https://device.openknx.de/<DEVICE_ID>` nicht auf die Wiki-Seite weiterleitet.

## Lokal prüfen

Dieselben Prüfungen wie in der CI, aus dem Wurzelverzeichnis des Repos. Voraussetzungen: Python mit dem Paket
`jsonschema`; für die Geräte zusätzlich der C-Präprozessor `cpp` (Teil von gcc, unter Windows z. B. über MSYS2).

```
pip install jsonschema
python scripts/registry/check_devices.py
python scripts/registry/check_applications.py
```

`--offline` lässt die Abfragen bei GitHub aus (Konten, Repos). Ein Editor mit JSON-Schema-Unterstützung prüft die
Dateien schon beim Bearbeiten, über `$schema` in jeder Datei.

Ob eine Applikationsdatei zu `op:ETS` im Applikations-Repo passt, prüft der Release-Build. Ohne Build geht das mit
dem Prüflauf im Applikations-Repo: `lib/OGM-Common/scripts/setup/reusable/Build-ReleaseJson.ps1 Check`.
