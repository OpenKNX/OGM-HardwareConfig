# Mapping: JSON -> generated header macros

Concept and author: Erkan Çolak

> **Concept, not active.** The device registry is a proposal; nothing of it is built or run. Its files lie as a prototype
> in [`prototype/`](prototype/). Paths in this text describe the target layout in the repo (e.g. `devices/` instead of
> `doc/device-registry/prototype/devices/`). The board headers keep coming from the hand-written headers in `include/HardwareConfig/`.

The generator writes one block per device, guarded by `#ifdef <deviceMacro>`, plus a prelude with the constants
`HW_LEVELSHIFTER_NONE 0`, `_TXS0108E 1`, `_SN74HCT125 2`, `_SN74AHCT125 3`, `_SN74LV8T245 4` (today Xiao.h:33-37).
The binding table is `devices/mapping.json`; the generator reads it and writes its tables into the section "Table" at
the end of this file (`-Check` fails when they are out of date). The sections before it explain the rules with sources.
All names below are the names used today unless marked **new**. The device file holds facts only; what is code stays C in
the code file (`code`, see the last sections). Order inside a block: facts, `LED_INIT()` when generated, option blocks,
`#include` of the code file.

## Value rendering

| JSON value | Written as |
|---|---|
| GPIO `n` | `n`; `-1` -> `(-1)` |
| `{"name": "D1"}` | the GPIO of `pinNames.pins.D1` |
| `{"expander": "<id>", "pin": p}` | `0x<i><pp>` = `(i << 8) \| p`, `i` = 1-based position of the expander among the standard `gpio-expander` bus devices (OGM-Common GPIO/Manager.cpp:115 decodes `pin >> 8`) |
| `{"symbol": "LED_BUILTIN"}` | `LED_BUILTIN` |
| level | `HIGH` / `LOW` |
| color `"Red"` | `OpenKNX::Led::Color::Red` |
| color `{"palette": "GREEN"}` | `OPENKNX_SERIALLED_COLOR_GREEN` |
| label / text | C string literal (UTF-8) |
| rgb array | `{r, g, b}` (calibration) or `r, g, b` (palette) |

## LED (`kind`)

One shape for every LED (`prog.led`, `info-led.led`, `user-led.led`), chosen by `kind`:

| kind | Fields | Class in OGM-Common |
|---|---|---|
| `gpio` | `pin`, `activeOn`, `dimmable` (default true) | `OpenKNX::Led::GPIO(pin, activeOn[, dimmable])` (Led/GPIO.h:29) |
| `rgb` | `r`, `g`, `b`, `activeOn` (required), `color` | `OpenKNX::Led::GPIO_RGB(r, g, b, activeOn, color)` (Led/GPIO_RGB.h:21) |
| `serial` | `index`, `color` | `OpenKNX::Led::Serial(index, OPENKNX_SERIALLED_PIN, color)` (Led/Serial.h:57) |

`prog.led` and `info-led` take `gpio` or `serial` (the automatic wiring of OGM-Common has no RGB programming or info LED).

## Core fields

| JSON | Macro(s) |
|---|---|
| `hwId` | `DEVICE_HW_ID` |
| `id` | `DEVICE_ID` |
| `name` | `DEVICE_NAME` |
| `hardwareName` | `HARDWARE_NAME` |
| `thirdParty: true` | `DEVICE_THIRD_PARTY` |
| `info.text` / `info.url` | `HW_INFO_TEXT` / `HW_INFO_URL` |
| `info.text2` | `HW_INFO_TEXT2` (second text part of the device card, read by the HW-Profiler) |
| `info.logo` | `HW_INFO_LOGO` (vendor logo of the device card, path like an `#include`) |
| `levelShifter` | `HW_LEVELSHIFTER HW_LEVELSHIFTER_<value>`; `none` writes nothing (as today) |
| `memory.flashMB` | `DEVICE_FLASH_SIZE_MB` inside `#ifndef` |
| `memory.psramMB` | **new** `DEVICE_PSRAM_SIZE_MB` (today only a comment in QuinLed.h) |
| `debugSerial` | `SERIAL_DEBUG` inside `#ifndef` |
| `pinNames` with `macroPrefix` | `<macroPrefix><name>` per pin (e.g. `OKNXHW_OPENKNXIAO_D1`, read by OAM-Meter) |
| `knx.tp.serial/uart/rx/tx` | `KNX_SERIAL`, `KNX_UART_NUM`, `KNX_UART_RX_PIN`, `KNX_UART_TX_PIN` |
| `knx.ip.default` | `KNX_IP_LAN` or `KNX_IP_WIFI` inside `#if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)` |
| `prog.led` kind `gpio` | `PROG_LED_PIN`, `PROG_LED_PIN_ACTIVE_ON` |
| `prog.led` kind `serial` | `PROG_LED_PIN <index>`, `PROG_LED_COLOR` |
| `prog.button.pin/mode/interruptOn/debounceMs` | `PROG_BUTTON_PIN`, `PROG_BUTTON_PIN_MODE`, `PROG_BUTTON_PIN_INTERRUPT_ON`, `OPENKNX_BUTTON_DEBOUNCE` |
| `powerFail.saveInterrupt` | `SAVE_INTERRUPT_PIN` |
| `powerFail.savePower` | `SAVE_POWER_PIN`, `SAVE_POWER_PIN_POWER_OFF`, `SAVE_POWER_PIN_POWER_ON` |
| `ledPalette.<NAME>` | `OPENKNX_SERIALLED_COLOR_<NAME>` |
| `infoLed` (deprecated) | `INFO1_LED_PIN`, `INFO1_LED_PIN_ACTIVE_ON`. Never `INFO_LED_PIN`: OGM-Common defines.h:88-90 maps `INFO_LED_PIN` to `INFO1_LED_PIN`, writing both would redefine `INFO1_LED_PIN` |
| `defines` | `#define <KEY> <value>` (value `null` = flag without value) |
| `overridable` | each named macro inside `#ifndef <MACRO>` ... `#endif` (a build flag of the env may set it); `{"macro": M, "with": [W...]}` writes `#ifndef M` / `#define M` / per W `#ifndef W #define W #endif` / `#endif`: W exists only with the default of M (today `PROG_LED_PIN` with `PROG_LED_PIN_ACTIVE_ON`, Gledopto/Devices.h:76-80, Adafruit/Devices.h:48-53) |
| `options[]` | per option `#ifdef <flag>` with its `defines` and the `macros` of its `components` (all `standard: false`), `#endif`; a define that replaces a value of the device puts that value in `#ifndef <flag>` ... `#else` (see "Options") |
| `code` | `#include "<code.file>"` as the last line of the block (see "Code file") |
| `source` (device, component, bus device, option) | nothing (traceability for review and CI report) |
| catalog fields, `translations`, `links`, `description` | nothing (registry/wiki only) |

Not in a device file: `MASK_VERSION` (build flag of the env, OGM-Common `platformio.base.ini`) and feature switches of a
product (e.g. `NEOPIXEL_DISABLE_2D`). The HW-Profiler reads both from the env, not from the board block.

## Component types with a standard contract

`standard: false` on a component or bus device suppresses the macros of this table; `macros` is always written.

| type | Macro(s) |
|---|---|
| `port` (n, label, pins.data) | `HW_PORT_COUNT` (= highest n, n must be 1..N), `HW_PORT_<n>_GPIO`, `HW_PORT_<n>_LABEL` |
| `relay` (n, label, pins.coil, props.activeOn) | `HW_RELAY_COUNT`, `HW_RELAY_<n>_GPIO`, `HW_RELAY_<n>_LABEL`, **new** `HW_RELAY_<n>_ACTIVE_ON` |
| `info-led` (n 1..3), led kind `gpio` | `INFO<n>_LED_PIN`, `INFO<n>_LED_PIN_ACTIVE_ON` |
| `info-led`, led kind `serial` | `INFO<n>_LED_PIN <index>`, `INFO<n>_LED_COLOR` |
| `info-led` label / props.defaultFunction | `INFO<n>_LED_LABEL` / `OPENKNX_INFOLED<n>_DEFAULT` |
| `info-led` props.brightness | **new** `INFO<n>_LED_BRIGHTNESS` (percent 1-100; read by the NeoPixel manifest since 2026-11-22, no header defines it yet) |
| `user-led` (n, led) | no macro of its own; one `addLed(..., LED_TYPE_USER + n - 1)` in the generated `LED_INIT()` |
| `serial-led-chain` | `OPENKNX_SERIALLED_ENABLE` (unless props.enable false), `OPENKNX_SERIALLED_PIN`, `OPENKNX_SERIALLED_NUM` (only with props.count), `OPENKNX_SERIALLED_POWER_PIN` (macro only; OGM-Common does not switch it, a board that must switch it does so in its code file, as Adafruit/Devices.h:85-86 does today), `OPENKNX_LEDCOLOR_CALIBRATION`, `OPENKNX_LEDEFFECT_PULSE_MIN` |
| `neopixel-led` | `NEOPIX_LED_PIN`, `NEOPIX_LED_POWER_PIN`, `NEOPIX_LED_COUNT`, `NEOPIX_LED_TYPE`, `NEOPIX_LED_ORDER`, `NEOPIX_LED_ACTIVE_ON`, `NEOPIX_LED_SPEED` |
| `wifi-led` | `OPENKNX_WIFI_LED_PIN` |
| `button` props.function `func` | `FUNC<n>_BUTTON_PIN` (other buttons: `macros` only) |
| `binary-inputs` (pins 1..8, pulse) | `OPENKNX_BI_GPIO_COUNT`, `OPENKNX_BI_GPIO_PINS` (order 1..N), `OPENKNX_BI_ONLEVEL`, `OPENKNX_BI_PULSE` |
| `i2c-bus` props.scheduler | `OPENKNX_I2C_SCHEDULER` |
| bus device `display` | `OKNXHW_DEVICE_DISPLAY_I2C_INST`, `_I2C_SDA`, `_I2C_SCL`, `_I2C_ADDRESS`, `OKNXHW_DEVICE_DISPLAY_WIDTH`, `_HEIGHT` |
| bus device `rtc` | `OKNXHW_DEVICE_RTC_I2C_ADDRESS`, `OKNXHW_DEVICE_RTC_EEPROM_I2C_ADDRESS`, `_I2C_SDA`, `_I2C_SCL`, `_I2C_INST` |
| bus device `gpio-expander` (all of them) | `OPENKNX_GPIO_NUM`, `OPENKNX_GPIO_TYPES` (`OPENKNX_GPIO_T_<chip>`, list), `OPENKNX_GPIO_ADDRS`, `OPENKNX_GPIO_INTS`, `OPENKNX_GPIO_WIRE`, `OPENKNX_GPIO_CLOCK`, `OPENKNX_GPIO_SDA`, `OPENKNX_GPIO_SCL`; per pin name `<pinNamesMacroPrefix><name>`; `<pinListMacro>` + `<pinListMacro>_COUNT` (e.g. `OPENKNX_PCA9557_PINS`) |
| bus device `ethernet-spi` | `ETH_SPI_INTERFACE`, `PIN_ETH_SCK`, `PIN_ETH_MOSI`, `PIN_ETH_MISO`, `PIN_ETH_SS`, `PIN_ETH_INT`, `PIN_ETH_RES` |
| bus device `sdcard` | `SDCARD_SPI_INTERFACE`, `PIN_SDCARD_SCK`, `PIN_SDCARD_MOSI`, `PIN_SDCARD_MISO`, `PIN_SDCARD_CS`, `PIN_SDCARD_CD` |
| `power-meter` (component or bus device) | `HW_POWER_METER` (no field of its own, so no schema contract) |
| `temperature-sensor` props.deviceTemperature | `HW_TEMP_SENSOR` |
| `ethernet-rmii` | `ETH_PHY_TYPE`, `ETH_PHY_ADDR`, `ETH_PHY_MDC`, `ETH_PHY_MDIO`, `ETH_PHY_POWER` (`(-1)` without POWER), `ETH_CLK_MODE` |
| `knx-tp-line` (n = 2) | `KNX2_UART_NUM`, `KNX2_UART_RX_PIN`, `KNX2_UART_TX_PIN`, `SAVE2_INTERRUPT_PIN` |
| `status-led` (n, props.ledId) | `OPENKNX_SLED_COUNT`, `OPENKNX_SLED_IDs` (order 1..N) |

## Generated `LED_INIT()`

OGM-Common wires the LEDs itself only if all of them are serial (`OPENKNX_SERIALLED_ENABLE`) or all are GPIO
(Led/Manager.cpp:20-50, used when no `LED_INIT` is defined). The generator writes `LED_INIT()` from the LED facts when that
does not fit: serial and GPIO LEDs mixed, a `user-led`, an RGB LED, or `dimmable: false`. Order: `prog.led`, `info-led` by
`n`, `user-led` by `n`; one `openknx.leds.addLed(new <class>(...), OpenKNX::Led::LED_TYPE_<role>);` each. The programming
and info LEDs use their macros (`GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON)`, `Serial(INFO2_LED_PIN, OPENKNX_SERIALLED_PIN,
INFO2_LED_COLOR)` ...), as the automatic wiring does, so a build flag that overrides `PROG_LED_PIN` moves the LED too; a
`user-led` has no macro and is written with its values. It writes no `LED_INIT()` when `code.provides` names it. Example:
`tests/device-registry/valid/reference-leds.json` -> `reference-leds.generated.h`.

## Code file (`code`)

What is code and not a fact stays C, in `include/HardwareConfig/Code/` (named after the device, `<id>.h`, or after the shared
board part when several devices use it): `code.file` names it, `code.provides` lists the function-like macros it defines
(`LED_INIT`, `DEVICE_INIT`, `PROG_LED2_INIT` ...). The generated block includes it as its last line, so the code can use every
generated macro. Rules (CI, `rules.md` 1.9 and checks 13, 26, 27):

- the file exists and defines exactly the function-like macros in `provides` (preprocessor run of the block);
- it may define object-like macros the generator does not write for this device (e.g. `OPENKNX_SERIALLED_ENABLE` inside
  `#ifndef LED_INIT` with `serial-led-chain.props.enable: false`, Adafruit/Devices.h:82-91); it redefines none it writes;
- every use is listed in the CI report, like `defines`.

Today's headers, sorted by where each part goes:

| Today in the header | Goes to |
|---|---|
| `LED_INIT()` with only GPIO / GPIO_RGB / Serial LEDs | generated from the LED facts, or nothing when the automatic wiring does the same (Smart-MF/Devices.h:408-409: programming LED only) |
| `DEVICE_INIT()` (`pinMode`, `digitalWrite`, also with the comma operator, ESP-S3-Pico.h:177-178) | code file |
| LED choice at start, REG1 front board (REG1.h:659-674: `if (digitalRead(REG1_FRONT_PIN7))`, serial LEDs on `PROG_LED_PIN`) | code file |
| LED only when a build flag sets its pin (Adafruit/Devices.h:64-74: `PROG_LED2_INIT()` under `#ifdef PROG_LED_PIN2`) | code file |
| a whole LED setup that a build may replace (Adafruit/Devices.h:82-91: `#ifndef LED_INIT` around `OPENKNX_SERIALLED_ENABLE` and `LED_INIT()`) | code file |
| `#error` for a build flag combination (PiPico.h:562-564, QuinLed/Devices.h:628-633) | code file |
| power of the LED chain switched in `LED_INIT()` (Adafruit/Devices.h:85-86) | code file |

## Options (`options`)

A part that applies only with a build flag is an option: an assembly option (application board, external flash). A module
with other pins (e.g. XIAO ESP32-S3 Plus) is a device of its own with its own hwId. It has its flag (`flag`), a text, and the `defines` and
`components` that apply only with it. The generator writes them inside `#ifdef <flag>`. A define that the device writes too
replaces its value: the generator puts the device value in `#ifndef <flag>` and the option value in `#else`, so no macro is
defined twice. An option part has its own `id` and `standard: false`: it writes only its `macros`, never ports, relays,
LEDs or collective macros (`HW_PORT_COUNT`, `OPENKNX_BI_GPIO_PINS`, `LED_INIT()` ...). A different assembly of ports,
relays or LEDs is a device of its own with its own `hwId` (README of the repo: QuinLED Dig-Quad 0x2120 WLAN, 0x2121
Ethernet). The pin checks run for the base and for each option. Note: `OKNXHW_REG1_APP_GW_RF2G4` (REG1.h:509-515) is today
a section without a device guard; its six app pins exist for every board that sets the flag (see ARCHITEKTUR.md
"Gemeinsame Teile").

## Component types without a standard contract

`connector`, `meter-sensor`, `sensor-port`, `analog-input`, `switch-actuator`, `revision-id`, `audio-input`,
`onewire-power`, `buzzer`, bus devices `led-driver`, `onewire-master`, `adc`, and every unknown type: no standard
macro; all names come from `macros`. Their pins are still conflict-checked. Candidates for a standard contract later
(additive, minor version): `revision-id` (`HW_REVISION_ID<n>`, `HW_ANALOG_ID`), `uart` (`RS485_*`, `HF_*`, `UART<n>_*`).

## `macros` (vendor and legacy names, keeps every OAM drop-in)

`"MACRO": "<source>"` writes `#define MACRO <value of source>`. Sources: `pins.<role>`, `props.<key>`, `address`,
`chip`, each optionally prefixed with `@<componentId>.` (read another component or bus device). `props.<key>` of a
bus device falls back to the props of its bus (e.g. `instance`). Examples from the files:

| JSON | Generated | Today |
|---|---|---|
| QuinLED `eth.macros.QUINLED_ETHERNET_MDC_GPIO = pins.MDC` | `QUINLED_ETHERNET_MDC_GPIO 23` | QuinLed/Devices.h:215 |
| REG2 `display.macros.OKNXHW_REG2_HWDISPLAY_I2C_SDA = @i2c-front.pins.sda` | `OKNXHW_REG2_HWDISPLAY_I2C_SDA 26` | PiPico.h:436 |
| SmartMF `inputs.macros.SMARTMF_BE1_PIN = pins.1` | `SMARTMF_BE1_PIN 2` | Smart-MF/Devices.h:369 |
| REG2 `terminal.macros.REG2_TERM_PIN4 = pins.4` | `REG2_TERM_PIN4 4` | PiPico.h:620 |

A macro written twice with different values is a CI error; with the same value it is written once.

<!-- BEGIN generated from devices/mapping.json by generator/Build-DeviceHeaders.ps1; do not edit -->

## Table (devices/mapping.json, mapping version 1.0)

Read by the generator; order = order in the header. Value: `path:type`, `a|b` = first value found, `'x'` = fixed text;
a missing value leaves the line out. Paths of a bus device: `bus.` = its bus. `{n}`, `{key}`, `{path}` in a macro name
are filled in. `count()`, `max()`, `join()`, `first()` run over all parts of the type, `keys(map, prefix)` over a map.

### Device (`device`)

| Macro | Value | Condition |
|---|---|---|
| `DEVICE_HW_ID` | `hwId:raw` |  |
| `DEVICE_ID` | `id:string` |  |
| `DEVICE_NAME` | `name:string` |  |
| `HARDWARE_NAME` | `hardwareName:string` |  |
| `DEVICE_THIRD_PARTY` | (no value) | `thirdParty == true` |
| `HW_INFO_TEXT` | `info.text:string` |  |
| `HW_INFO_TEXT2` | `info.text2:string` |  |
| `HW_INFO_URL` | `info.url:string` |  |
| `HW_INFO_LOGO` | `info.logo:string` |  |
| `HW_LEVELSHIFTER` | `HW_LEVELSHIFTER_` + `levelShifter:raw` | `levelShifter != none` |
| `DEVICE_FLASH_SIZE_MB` | `memory.flashMB:int` | inside `#ifndef` |
| `DEVICE_PSRAM_SIZE_MB` | `memory.psramMB:int` |  |
| `SERIAL_DEBUG` | `debugSerial:raw` | inside `#ifndef` |
| `{pinNames.macroPrefix}{key}` (one per entry of `pinNames.pins`) | `@:pin` | `pinNames.macroPrefix != ''` |
| `KNX_SERIAL` | `knx.tp.serial:raw` |  |
| `KNX_UART_NUM` | `knx.tp.uart:int` |  |
| `KNX_UART_RX_PIN` | `knx.tp.rx:pin` |  |
| `KNX_UART_TX_PIN` | `knx.tp.tx:pin` |  |
| (generator: `knx-ip-default`) | `knx.ip.default` | |
| (generator: `led`) | `prog.led` | |
| `PROG_BUTTON_PIN` | `prog.button.pin:pin` |  |
| `PROG_BUTTON_PIN_MODE` | `prog.button.mode:raw` |  |
| `PROG_BUTTON_PIN_INTERRUPT_ON` | `prog.button.interruptOn:raw` |  |
| `OPENKNX_BUTTON_DEBOUNCE` | `prog.button.debounceMs:int` |  |
| `SAVE_INTERRUPT_PIN` | `powerFail.saveInterrupt:pin` |  |
| `SAVE_POWER_PIN` | `powerFail.savePower.pin:pin` |  |
| `SAVE_POWER_PIN_POWER_OFF` | `powerFail.savePower.offLevel:raw` |  |
| `SAVE_POWER_PIN_POWER_ON` | `powerFail.savePower.onLevel:raw` |  |
| `OPENKNX_SERIALLED_COLOR_{key}` (one per entry of `ledPalette`) | `@:list` |  |
| (generator: `info-leds`) |  | |
| (generator: `parts`) |  | |
| (generator: `collect`) |  | |
| (generator: `defines`) |  | |
| (generator: `led-init`) |  | |
| (generator: `options`) |  | |
| (generator: `code`) |  | |

### Info LED n (`infoLed`, per standard `info-led` part)

| Macro | Value | Condition |
|---|---|---|
| `INFO{n}_LED_LABEL` | `label:string` |  |
| `OPENKNX_INFOLED{n}_DEFAULT` | `props.defaultFunction:int` |  |
| `INFO{n}_LED_BRIGHTNESS` | `props.brightness:int` |  |

### Part `serial-led-chain`

| Macro | Value | Condition |
|---|---|---|
| `OPENKNX_SERIALLED_ENABLE` | (no value) | `props.enable != false` |
| `OPENKNX_SERIALLED_PIN` | `pins.data:pin` |  |
| `OPENKNX_SERIALLED_NUM` | `props.count:int` |  |
| `OPENKNX_SERIALLED_POWER_PIN` | `pins.power:pin` |  |
| `OPENKNX_LEDCOLOR_CALIBRATION` | `props.calibration:braces` |  |
| `OPENKNX_LEDEFFECT_PULSE_MIN` | `props.pulseMin:int` |  |

### Part `neopixel-led`

| Macro | Value | Condition |
|---|---|---|
| `NEOPIX_LED_PIN` | `pins.data:pin` |  |
| `NEOPIX_LED_POWER_PIN` | `pins.power:pin` |  |
| `NEOPIX_LED_COUNT` | `props.count:int` |  |
| `NEOPIX_LED_TYPE` | `props.ledType:raw` |  |
| `NEOPIX_LED_ORDER` | `props.order:raw` |  |
| `NEOPIX_LED_ACTIVE_ON` | `props.activeOn:raw` |  |
| `NEOPIX_LED_SPEED` | `props.speedHz:int` |  |

### Part `wifi-led`

| Macro | Value | Condition |
|---|---|---|
| `OPENKNX_WIFI_LED_PIN` | `pins.led:pin` |  |

### Part `button`

| Macro | Value | Condition |
|---|---|---|
| `FUNC{n}_BUTTON_PIN` | `pins.input:pin` | `props.function == func` |

### Part `binary-inputs`

| Macro | Value | Condition |
|---|---|---|
| `OPENKNX_BI_GPIO_COUNT` | `count(pins.#)` |  |
| `OPENKNX_BI_GPIO_PINS` | `join(pins.#:pin)` |  |
| `OPENKNX_BI_ONLEVEL` | `props.onLevel:raw` |  |
| `OPENKNX_BI_PULSE` | `pins.pulse:pin` |  |

### Part `ethernet-rmii`

| Macro | Value | Condition |
|---|---|---|
| `ETH_PHY_TYPE` | `props.phy:raw` |  |
| `ETH_PHY_ADDR` | `props.addr:int` |  |
| `ETH_PHY_MDC` | `pins.MDC:pin` |  |
| `ETH_PHY_MDIO` | `pins.MDIO:pin` |  |
| `ETH_PHY_POWER` | `pins.POWER\|'(-1)':pin` |  |
| `ETH_CLK_MODE` | `props.clockMode:raw` |  |

### Part `knx-tp-line`

| Macro | Value | Condition |
|---|---|---|
| `KNX2_UART_NUM` | `props.uart:int` |  |
| `KNX2_UART_RX_PIN` | `pins.rx:pin` |  |
| `KNX2_UART_TX_PIN` | `pins.tx:pin` |  |
| `SAVE2_INTERRUPT_PIN` | `pins.saveInterrupt:pin` |  |

### Part `temperature-sensor`

| Macro | Value | Condition |
|---|---|---|
| `HW_TEMP_SENSOR` | (no value) | `props.deviceTemperature == true` |

### Part `power-meter`

| Macro | Value | Condition |
|---|---|---|
| `HW_POWER_METER` | (no value) |  |

### Part `i2c-bus`

| Macro | Value | Condition |
|---|---|---|
| `OPENKNX_I2C_SCHEDULER` | (no value) | `props.scheduler == true` |

### Bus device `display`

| Macro | Value | Condition |
|---|---|---|
| `OKNXHW_DEVICE_DISPLAY_I2C_INST` | `props.instance\|bus.props.instance:raw` |  |
| `OKNXHW_DEVICE_DISPLAY_I2C_SDA` | `bus.pins.sda:pin` |  |
| `OKNXHW_DEVICE_DISPLAY_I2C_SCL` | `bus.pins.scl:pin` |  |
| `OKNXHW_DEVICE_DISPLAY_I2C_ADDRESS` | `address:raw` |  |
| `OKNXHW_DEVICE_DISPLAY_WIDTH` | `props.width:int` |  |
| `OKNXHW_DEVICE_DISPLAY_HEIGHT` | `props.height:int` |  |

### Bus device `rtc`

| Macro | Value | Condition |
|---|---|---|
| `OKNXHW_DEVICE_RTC_I2C_ADDRESS` | `address:raw` |  |
| `OKNXHW_DEVICE_RTC_EEPROM_I2C_ADDRESS` | `props.eepromAddress:raw` |  |
| `OKNXHW_DEVICE_RTC_I2C_SDA` | `bus.pins.sda:pin` |  |
| `OKNXHW_DEVICE_RTC_I2C_SCL` | `bus.pins.scl:pin` |  |
| `OKNXHW_DEVICE_RTC_I2C_INST` | `props.instance\|bus.props.instance:raw` |  |

### Bus device `gpio-expander`

| Macro | Value | Condition |
|---|---|---|
| `{props.pinNamesMacroPrefix}{key}` (one per entry of `props.pinNames`) | `@:xpin` |  |
| `{props.pinListMacro}_COUNT` | `count(props.pinNames)` | `props.pinListMacro != ''` |
| `{props.pinListMacro}` | `keys(props.pinNames, props.pinNamesMacroPrefix)` | `props.pinListMacro != ''` |

### Bus device `ethernet-spi`

| Macro | Value | Condition |
|---|---|---|
| `ETH_SPI_INTERFACE` | `props.instance\|bus.props.instance:raw` |  |
| `PIN_ETH_SCK` | `bus.pins.sck:pin` |  |
| `PIN_ETH_MOSI` | `bus.pins.mosi:pin` |  |
| `PIN_ETH_MISO` | `bus.pins.miso:pin` |  |
| `PIN_ETH_SS` | `pins.cs:pin` |  |
| `PIN_ETH_INT` | `pins.int:pin` |  |
| `PIN_ETH_RES` | `pins.rst:pin` |  |

### Bus device `sdcard`

| Macro | Value | Condition |
|---|---|---|
| `SDCARD_SPI_INTERFACE` | `props.instance\|bus.props.instance:raw` |  |
| `PIN_SDCARD_SCK` | `bus.pins.sck:pin` |  |
| `PIN_SDCARD_MOSI` | `bus.pins.mosi:pin` |  |
| `PIN_SDCARD_MISO` | `bus.pins.miso:pin` |  |
| `PIN_SDCARD_CS` | `pins.cs:pin` |  |
| `PIN_SDCARD_CD` | `pins.cd:pin` |  |

### Bus device `power-meter`

| Macro | Value | Condition |
|---|---|---|
| `HW_POWER_METER` | (no value) |  |

### All bus devices `gpio-expander` (`collect`)

| Macro | Value | Condition |
|---|---|---|
| `OPENKNX_GPIO_NUM` | `count()` |  |
| `OPENKNX_GPIO_TYPES` | `OPENKNX_GPIO_T_` + `join(chip:raw)` |  |
| `OPENKNX_GPIO_ADDRS` | `join(address:raw)` |  |
| `OPENKNX_GPIO_INTS` | `join(props.interrupt\|'0xFF':raw)` |  |
| `OPENKNX_GPIO_WIRE` | `first(props.instance\|bus.props.instance:raw)` |  |
| `OPENKNX_GPIO_CLOCK` | `first(props.clockHz:int)` |  |
| `OPENKNX_GPIO_SDA` | `first(bus.pins.sda:pin)` |  |
| `OPENKNX_GPIO_SCL` | `first(bus.pins.scl:pin)` |  |

### All parts `port` (`collect`)

| Macro | Value | Condition |
|---|---|---|
| `HW_PORT_COUNT` | `max(n)` |  |

#### Each of the parts `port`, by number

| Macro | Value | Condition |
|---|---|---|
| `HW_PORT_{n}_GPIO` | `pins.data:pin` |  |
| `HW_PORT_{n}_LABEL` | `label:string` |  |

### All parts `relay` (`collect`)

| Macro | Value | Condition |
|---|---|---|
| `HW_RELAY_COUNT` | `max(n)` |  |

#### Each of the parts `relay`, by number

| Macro | Value | Condition |
|---|---|---|
| `HW_RELAY_{n}_GPIO` | `pins.coil:pin` |  |
| `HW_RELAY_{n}_LABEL` | `label:string` |  |
| `HW_RELAY_{n}_ACTIVE_ON` | `props.activeOn:raw` |  |

### All parts `status-led` (`collect`)

| Macro | Value | Condition |
|---|---|---|
| `OPENKNX_SLED_COUNT` | `count()` |  |
| `OPENKNX_SLED_IDs` | `join(props.ledId:raw)` |  |

<!-- END generated from devices/mapping.json -->
