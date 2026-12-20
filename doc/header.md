# Header-Blöcke

Jedes Gerät ist ein Block, der nur bei gesetztem Makro `DEVICE_<Makro>` wirkt:

```c
#ifdef DEVICE_UP1_GW_RS485
    #define DEVICE_ID "UP1-GW-RS485"
    #define DEVICE_NAME "OpenKNX UP1 RS485 Gateway"
    #define DEVICE_NO 0x0340

    // Pindefinitionen
    #define PROG_LED_PIN 7
    // ...
#endif
```

Die Firmware wählt das Gerät im Build über `-D DEVICE_<Makro>` (env in `platformio.ini`).

## Ablage

| Hersteller | Datei |
| --- | --- |
| OpenKNX | `include/HardwareConfig/OpenKNX/<Plattform>.h` (`REG1.h`, `REG2.h`, `UP1.h`, `Xiao.h`, `misc.h`) |
| andere | `include/HardwareConfig/Others/<Hersteller>/Devices.h` |

Eine neue Datei bekommt ein `#include` in `include/HardwareConfig.h`.

## Regeln

- **`DEVICE_ID`:** `A-Z a-z 0-9 -`, kein `_` (Trenner im Binary-Namen `<name>_<deviceId>[_<info>]`). Höchstens
  16 Zeichen empfohlen. Geräte anderer Hersteller beginnen mit einem einheitlichen Präfix, z. B. `SMARTMF-`, `AB-`.
- **Makro:** aus der `DEVICE_ID`, Kleinbuchstaben zu Großbuchstaben, `-` zu `_`, davor `DEVICE_`:
  `SMARTMF-Modbus-RTU-3BE` → `DEVICE_SMARTMF_MODBUS_RTU_3BE`.
- **`DEVICE_NAME`:** ASCII, möglichst ohne Klammern, höchstens 32 Zeichen empfohlen. Steht ein Gerät in der Registry,
  ist `name` in `devices/<DEVICE_ID>.json` genau dieser Text (die CI prüft das).
- **`DEVICE_NO`:** Pflicht für Geräte der Registry, Regeln in [devices/README.md](../devices/README.md#gerätenummer-device_no).
- **1:1:** ein Gerät = eine `DEVICE_ID` = ein Block. Eine Bauform mit eigener Firmware-Identität ist ein eigenes
  Gerät. Wird Hardware firmwareseitig inkompatibel, bekommt sie eine neue `DEVICE_ID`; das alte Gerät bleibt mit
  `status` `deprecated` in der Registry.
- Blöcke ohne Gerätedatei (Hilfsmakros, Entwicklungsboards, Unveröffentlichtes) sind erlaubt; sie stehen nur nicht
  im Katalog.
