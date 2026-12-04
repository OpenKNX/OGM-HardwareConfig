# Änderungen – HW-Profiler (Build-HardwareProfile.ps1)

Neue Einträge stehen oben. Die Version zeigt der Generator beim Start (`Build-HardwareProfile <Version>`); sie steht in
keiner erzeugten Datei, eine neue Version ändert also keinen ETS-Inhalt eines OAM (nur die Caches unter `.pio/hw-profiler`
werden einmal neu aufgebaut). Sie ist unabhängig von der Version der Bibliothek in `library.json`.

## 1.0 – 2026-12-04

### Neu

- **ConfigTransfer:** Das erzeugte Skript enthält die Tabelle `uctHardware` für OFM-ConfigTransfer: Boards (Slot, Name,
  Port-Beschriftungen), Port-Familien, Filter, feste Werte (Fixes) und die Füllwerte der Port-Typen. Ein Parameter mit
  `Transfer="ports"` in `BoardParameter.xml` meldet die Port-Namen je Board an.
- **Produktprüfung:** Warnung, wenn eine Produkt-XML mit ConfigTransfer das Hardware-Modul oder die Entwickleransicht ohne
  `noConfigTransfer="true"` definiert (ConfigTransfer böte die Geräteauswahl sonst als Modul an). `-Init`, README und
  QUICKSTART nutzen `noConfigTransfer="true"`.
- **Weitere Port-Listen:** `<Ports list="Name" [prefix="…"]>` liest neben `HW_PORT_*` weitere Listen des Board-Headers
  (`<prefix>COUNT`, `<prefix><n>_GPIO`, `<prefix><n>_LABEL`, Vorgabe `HW_<NAME>_`), mit eigenen ETS-Typen, Konfliktprüfung
  (`<Conflicts><Use list>`), Einträgen in `uctHardware`, Firmware-Funktionen `hw<Name>Gpio()` und
  `HardwareProfile::signal<Name>Gpio()` und einer Tabelle je Liste in der Entwickleransicht.
- **Conflicts:** `<Conflicts moduleType="nn">` schreibt diese Ziffern statt `%TT%` in die IDs der Konflikt-Flags; die
  Konfliktprüfung funktioniert damit auch in der Kanal-Vorlage eines anderen Moduls.
- **Hinweis unter der Modulliste:** Schaltet ein `<Fix>` auf mindestens einem Board eine Modul-Checkbox ab, schreibt der
  Generator `BASE_ShowModuleHwNote = 1` und den Hinweistext in die conf-Datei.
- **Bild-Cache:** Gerätekarten, QR-Codes, Logos und das Schritte-Bild werden wiederverwendet, solange sich ihre Eingaben
  nicht ändern (`.pio/hw-profiler/<Manifest>.images.xml`; `-NoCache` erzeugt sie neu).

### Korrigiert

- `build_unflags` eines Envs werden wie bei PlatformIO angewendet; vorher zeigten z. B. WLAN-Boards, die `KNX_IP_LAN`
  entfernen, falsche Fähigkeiten auf der Gerätekarte und in der Geräteauswahl.

### Board-Header (vom Generator gelesen)

- Eingangslisten (`HW_INPUT_*`) und Modul-Pads für Xiao (Mini, KNeoPiX V1 und V1.5), UP1-GW-UART, Gledopto und QuinLED.
- AB-SmartHouse IP mit 1x TP: V1.3 benannt, V1.4 neu (0x2407); NCN5130-Pinbelegung für SPI oder UART über `TPUART_SPI`;
  Info-LEDs 2 und 3 auf den Front-LEDs GA und PA.
- QuinLED Ethernet: ein Makroname für TX_EN; Xiao S3: ungenutztes Build-Flag `OKNXHW_OPENKNXIAO_ESP32S3_PLUS` entfernt;
  REG2 PiPico: eindeutige `DEVICE_ID` und ein Namensschema.

### Selbsttest und Demo

- Neue Tests: `picture-cache`, `boards-unflags`, `fixes-modulenote`, `transfer-map`, `conflicts-moduletype`, `ports-list`.
- HardwareProfileDemo 3.3 bis 3.6 (uctHardware, REG2-Namen, Port-Listen).

### Doku

- Präsentation [HW-Profiler.pptx](HW-Profiler.pptx).
- Die Device-Registry ist ein Konzept unter [`doc/device-registry/`](../doc/device-registry/README.md) (Prototyp, wird nicht
  gebaut und nicht ausgeführt); Quelle der Board-Header bleiben die Handheader.

## 0.1 – bis 2026-12-02

Erste Fassung (Stand `3c957a4`): Geräteauswahl über `DEVICE_HW_ID` mit „Vom Gerät lesen“, Hardware-Seite mit Gerätekarte
und Entwickleransicht, Manifest mit `<Capability>`, `<Value>`, `<Ports>`, `<GpioRole>`, `<Conflicts>`, `<ReservedPins>`,
`<Fixes>`, `<PartRows>`, `<Filters>`, `<ValueNotices>` und `<BoardTable>`, Firmware-Header `HardwareProfileData.h`,
Slot-Datei mit Versionswache, Board-Cache, deutsche und englische Ausgabe, Selbsttest. Beschreibung: [README](README.md).
Der Stand enthält schon die Shelly-Modul-Defines und die Geräte 1PM Mini Gen3, PM Mini Gen3 und Multicolor Bulb E27 Gen3
(André Wagner, `3c957a4`).
