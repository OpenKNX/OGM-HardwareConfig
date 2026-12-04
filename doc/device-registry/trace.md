# Trace: every value of the example files -> header file:line

> **Stand 2026-11-17, Entwurf.** Belegliste aus der ersten Fassung des Konzepts: jeder Wert der damaligen
> Beispieldateien mit Header-Datei und Zeile. Die Beispieldateien von damals sind nicht im Repo; die heutigen Fassungen der
> Geräte liegen unter [`prototype/devices/`](prototype/devices/). Die damaligen Familien OKNXIAO-V1-KNeoPix, REG2-PP-V1 und
> XIAO-RP2040 gibt es dort nicht mehr (die REG2-Geräte setzen sich heute aus Bausteinen in `prototype/families/` zusammen).
> Die Zeilennummern beziehen sich auf die Header vom 2026-11-17. `Others/QuinLed.h` und `Others/Shelly.h` heißen heute
> `Others/QuinLed/Devices.h` und `Others/Shelly/Devices.h`; der Shelly-Header hat sich seitdem geändert (3c957a4). Das
> Prüfwerkzeug `.tools/regtool.py` war ein internes Hilfsmittel und ist nicht im Repo.


Base path of the headers: `OGM-HardwareConfig/include/HardwareConfig/` (working tree of branch `ec/feat-hw-profiler`,
read on 2026-11-17; `OpenKNX/Xiao.h` carries the uncommitted `INFO<n>_LED_LABEL` lines 666/671).
Short names: `PiPico.h` = `OpenKNX/REG2/PiPico.h`, `REG1.h` = `OpenKNX/REG1.h`, `Xiao.h` = `OpenKNX/Xiao.h`,
`QuinLed.h` = `Others/QuinLed.h`, `Shelly.h` = `Others/Shelly.h`, `SmartMF.h` = `Others/Smart-MF/Devices.h`.

Machine check of the whole trace (internal prototype, not in the repo): `.tools/regtool.py --compare` builds the header from each JSON file and compares it
with `clang -E -dM -D<deviceMacro> HardwareConfig.h` of today's headers (every macro, fully expanded). Result at the end.

## 1. REG2-PP-V1-DD-Meter (`devices/REG2-PP-V1-DD-Meter.json` + `families/REG2-PP-V1.json`)

| JSON | Value | Source |
|---|---|---|
| deviceMacro | DEVICE_REG2_PIPICO_V1_DD_METER | PiPico.h:181 |
| hwId | 0x1103 | PiPico.h:182 |
| id | REG2-PP-V1-DD-Meter | PiPico.h:89 (PREFIX_ID "REG2-PP-V1") + 183 ("-DD-Meter") |
| name | OpenKNX REG2 PiPico V1 DeviceDisplay Meter | PiPico.h:90 + 184 |
| mcu | RP2040 | PiPico.h:180 comment, 185 HW_INFO_TEXT "(RP2040)" |
| info.text | (text) | PiPico.h:185 |
| platform (family) | REG2 | PiPico.h:5-6 file header "REG2-Pi-Pico" |
| knx.tp serial/uart/rx/tx | Serial1 / 0 / 1 / 0 | PiPico.h:586-589 (OKNXHW_REG2_PIPICO_V1_COMMON, set at 186) |
| prog.led pin/activeOn | 2 / HIGH | PiPico.h:581-582 |
| prog.button pin/mode/debounceMs | 20 / INPUT_PULLUP / 0 | PiPico.h:583-585 |
| powerFail.saveInterrupt | 21 | PiPico.h:558 (flag at 187) |
| terminal 4..10 | 4,5,6,7,8,9,22 | PiPico.h:614-620 |
| app 1..7, 11..16 | 16,17,18,26,27,28,19 / 15,14,13,12,11,10 | PiPico.h:592-609 |
| i2c-front sda/scl | 26 / 27 | PiPico.h:436-437 (no app board, `#else` of 432) |
| i2c-front instance / scheduler | openknxScheduledWire / true | PiPico.h:430 / 429 |
| display address/width/height | 0x3C / 128 / 64 | PiPico.h:439, 441, 442; generic names 479-484 |
| front-io chip/address/ints/clock | PCA9557 / 0x18 / 0xFF / 400000 | PiPico.h:473, 474, 475, 477; OPENKNX_GPIO_NUM 1 at 472, WIRE 476, SDA/SCL 445-446 |
| front-io pinNames | LEFT 0 .. UP 7 (0x100..0x107) | PiPico.h:449-456; list 462-470 |
| rtc chip/address | DS3231 / 0x68 | PiPico.h:490-491 (chip named in comment 490/491 and HW_INFO_TEXT 185); 0x68 also at 440 |
| rtc eeprom address/size | 0x57 / 0x1000 | PiPico.h:492-493 |
| rtc SRAM user start/end/count | 0x13 / 0x3F / 45 | PiPico.h:494-496 |
| rtc instance, sda/scl | i2c1, 26/27 | PiPico.h:498, 504-505; generic names 509-513 |
| info-1 | PCA9557 pin 1 (0x101), HIGH, label "rot, links" | PiPico.h:459 (OKNXHW_REG2_DD_FRONT_LEDS in the display block from 427), 531-534 |
| info-2 | PCA9557 pin 2 (0x102), HIGH, label "grün, rechts" | PiPico.h:535-537 |
| info-3 | GPIO 25 (Pico onboard LED), HIGH, label "Pico-LED" | PiPico.h:539-542 (OKNXHW_REG2_PIPICO_V1_LED1, set at 188) |
| meter-1 tx/rx | 4 / 5 | PiPico.h:519-520 |
| meter-2 tx/rx | 6 / 7 | PiPico.h:521-522 |
| defines OKNXHW_REG2_DEVICE_RTC | flag | PiPico.h:191; read by OFM-DeviceRTC/src/TimeClockRTC.h:1 |
| defines OKNXHW_REG2_DEVICE_DISPLAY | flag | PiPico.h:189; read by OpenKNX-v1Dev/OAM-Meter/src/main.cpp:4,675 |

Corrections to the task description (checked, not assumed):
- The I2C bus GPIO 26/27 is on the **application connector pins 4/5** (`REG2_APP_PIN4/5`, PiPico.h:595-596), not on the
  terminal. Terminal pins 4..7 are GPIO 4..7 and carry the **meter sensors** (PiPico.h:519-522 vs 614-620). Both overlaps
  are modelled: `i2c-front` sharedWith `app`, `meter-n` sharedWith `terminal`.
- With `OKNXHW_REG2_DEVICE_DISPLAY` set, `OKNXHW_REG2_DD_FRONT_LEDS` (459) wins over the GPIO-25-only branch
  (`#elif`, 545-547): INFO1/INFO2 are PCA9557 pins 0x101/0x102, INFO3 is GPIO 25, the Pico onboard LED (539-542; confirmed by cpp).
  Boards without display have no front board: no PCA9557, no display I2C; Pico / Pico 2: INFO1 = GPIO 25 only, Pico W / Pico 2 W: no info LED (OPENKNX_WIFI_LED_PIN only).

Not in the header (left out): catalog fields (vendor, category, formFactor, network, power, status, availability),
display controller chip, flash size.
Left out on purpose: `OPENKNX_EXTFLASH` block (PiPico.h:562-573) is switched by a build flag, not by the device; a
schema 1.x has no "assembly option" concept yet (open point in rules.md).

## 2. REG1-SA-4xSELV (`devices/REG1-SA-4xSELV.json`)

| JSON | Value | Source |
|---|---|---|
| deviceMacro / hwId / id / name | DEVICE_REG1_SA_4XSELV / 0x1005 / REG1-SA-4xSELV / OpenKNX REG1 Schaltaktor 4xSELV | REG1.h:120-123 |
| info.text | (text) | REG1.h:124 |
| catalog: vendor .. links, description | as in v1-registry | `git show origin/v1-registry:devices/REG1-SA-4xSELV.json` (copied unchanged) |
| knx.tp / powerFail.saveInterrupt | Serial1, 0, rx 1, tx 0 / 3 | REG1.h:325-329 (OKNXHW_REG1_CONTROLLER2040_V1, set at 126) |
| app 1..7 | 29,28,27,26,18,17,16 | REG1.h:331-337 |
| front 1,3,4,7,8,10 | 6,7,24,22,25,23 | REG1.h:339-344 |
| front-leds data/count/calibration/pulseMin | 25 (FRONT_PIN8) / 4 / {50,35,63} / 50 | REG1.h:601-605, 614 (OKNXHW_REG1_FRONT_RGB, set at 128) |
| prog.led | serial index 0, Red | REG1.h:606-607 (no PROG_LED_PIN_ACTIVE_ON for FRONT_RGB) |
| info-1..3 | serial index 1..3, Green | REG1.h:608-613 |
| prog.button | 23 (FRONT_PIN10) | REG1.h:617 |
| func-1..3 | 7, 24, 22 (FRONT_PIN3/4/7) | REG1.h:619-621 |
| sensor sdaTx/sclRx | 8 / 9 | REG1.h:130-131 |
| relay-io TCA6408 sda/scl/addr/reset | APP2=28 / APP1=29 / 0x20 / APP4=26 | REG1.h:511-515 (OKNXHW_REG1_APP_SA_4XSELV, set at 133) |
| supply-adc | APP3=27 | REG1.h:516 |
| switch-actuator set/reset activeOn, impulse | HIGH / HIGH / 50 | REG1.h:518-520 |
| defines TCA_TYPE | OPENKNX_GPIO_T_TCA6408 | REG1.h:515 |

`relay-io` has `standard: false`: today it is not registered with the OpenKNX GPIO manager (no `OPENKNX_GPIO_*`
for this device), so the generator writes only the five `OKNXHW_REG1_APP_SA_4xSELV_TCA_*` names.
Not in the header: relay coil pins on the TCA6408 (the 4 relays have no pin macros).

## 3. QuinLED-Dig-Uno-V3-Ethernet (`devices/QuinLED-Dig-Uno-V3-Ethernet.json`)

| JSON | Value | Source |
|---|---|---|
| deviceMacro | DEVICE_QUINLED_DIG_UNO_V3_ETHERNET | QuinLed.h:190 (also reached via DEVICE_QUINLED_DIG_UNO_V3 + KNX_IP_LAN, 38-40) |
| hwId / thirdParty / levelShifter | 0x2111 / yes / SN74HCT125 | QuinLed.h:191-193 |
| id / name | QuinLED-Dig-Uno-V3-Ethernet / QuinLED Dig-Uno V3 (Ethernet) | QuinLed.h:194-195 |
| memory.flashMB | 4 (`#ifndef`) | QuinLed.h:219-221 |
| memory.psramMB | 0 | QuinLed.h:195 **comment** "PSRAM: 0 MB" (no macro today) |
| mcu | ESP32 | QuinLed.h:220/265 comments "QuinLED-ESP32" |
| knx.ip.default | lan (`#if !LAN && !WIFI`) | QuinLed.h:197-199 |
| debugSerial | Serial (`#ifndef`) | QuinLed.h:84-86 |
| prog.led | -1 / HIGH | QuinLed.h:88-93 |
| prog.button, button | 0 (QUINLED_BUTTON_GPIO) | QuinLed.h:229, 275-277 |
| port-1/2/3 | 16 "IO16 (LED 1)" / 3 "IO3 (LED 2)" / 15 "IO15 (Relais)" | QuinLed.h:663-670; data pins 265-266, relay = Q1 268 |
| q-header Q1..Q4, EXTRA1..3 | 15, 12, 2, 32; EXTRA = Q2..Q4 | QuinLed.h:231-234, 269-271 |
| eth pins | POWER 5, MDC 23, MDIO 18, TXD0 19, TX_EN 21, TXD1 22, RXD0 25, RXD1 26, CRS_DV 27 | QuinLed.h:237-245 |
| eth CLK | 17 | QuinLed.h:246 `QUINLED_ETHERNET_CLK_MODE 17`, used as GPIO17 clock out in 640-641 |
| eth phy/addr/clockMode | ETH_PHY_LAN8720 / 0 / ETH_CLOCK_GPIO17_OUT | QuinLed.h:618-623, 637-641 |
| temp DS18B20 | 13 | QuinLed.h:263, alias 272 |
| audio ADC | 36 | QuinLed.h:264, alias 273 |
| defines QUINLED_HAS_ETHERNET / AE_PLUS / HAS_AUDIO_INPUT | 1 / 0 / 0 | QuinLed.h:200-202 |
| defines QUINLED_LED_PORT_COUNT / RELAY_COUNT | 2 / 1 | QuinLed.h:223-224 |

Port 3 is the "relay port" (a free GPIO, `HW_RELAY_*` is set only for the Dig2Go, QuinLed.h:820-826).
`temp.deviceTemperature` is false because the header does not set `HW_TEMP_SENSOR` for this board.
Interpretation to confirm: `CLK` = GPIO17 as a pin (the header stores only the number 17 as "clock mode").
Not in the header: HW_INFO_TEXT, HW_INFO_URL, catalog fields.

## 4. OpenKNXiao KNeoPix RP2040 V1 (`devices/OKNXIAO-V1-KNeoPix-2040.json` + `families/XIAO-RP2040.json` + `families/OKNXIAO-V1-KNeoPix.json`)

| JSON | Value | Source |
|---|---|---|
| deviceMacro | OKNXHW_OPENKNXIAO_KNEOPIX_RP2040_V1 | Xiao.h:107 |
| hwId | 0x1300 | Xiao.h:108 |
| id / name | OKNXIAO-V1-KNeoPix-2040 / OpenKNXiao V1 KNeoPix RP2040 | Xiao.h:101-102 + 111-112 |
| family info.text / url / levelShifter | (text) / https://go.openknx.de/kneopix / TXS0108E | Xiao.h:109, 113, 110 (same text at 159/174/189 for C3/C5/C6; S3 differs at 143) |
| MCU module mcu / flashMB | RP2040 / 2 (`#ifndef`) | Xiao.h:114 (OKNXHW_OPENKNXIAO_RP2040), 394-397 |
| MCU module pinNames D0..D10 | 26,27,28,29,6,7,0,1,2,4,3 | Xiao.h:399-409 |
| MCU module LED_1_GREEN/RED/BLUE | 16 / 17 / 25 | Xiao.h:411-413 |
| MCU module NEOPIXEL_PWR / NEOPIXEL | 11 / 12 | Xiao.h:415-416 |
| MCU module prog.led | LED_1_RED, LOW | Xiao.h:656-662 |
| family prog.button / debounce | D0 / 0 | Xiao.h:674-675 |
| family knx.tp | Serial1, 0, rx D7, tx D6 | Xiao.h:677-680 |
| family terminal 1,2,3,6,7,8 | D1,D2,D3,D8,D9,D10 | Xiao.h:684-697 |
| family port-1..8 | D1..D5, D8..D10, labels "D1".."D10" | Xiao.h:708-725 |
| info-1 | LED_1_GREEN, LOW, label "grün" | Xiao.h:663-667 (flag LED1 at 118) |
| info-2 | LED_1_BLUE, LOW, label "blau" | Xiao.h:668-672 (flag LED2 at 119) |
| onboard-rgb | data 12, power 11, count 1, NEO_GRB, NEO_GRB, HIGH, 800000 | Xiao.h:585-591 (flag at 120) |
| ledPalette RED/GREEN/BLUE/YELLOW | 50,0,0 / 0,35,0 / 0,0,63 / 40,30,0 | Xiao.h:593-596 |

Finding (header bug, confirmed by cpp): the devices set `OKNXHW_OPENKNXIAO_V1_TERMINAL_NEOPIX` (117), the terminal
block tests `OKNXHW_OPENKNXIAO_V1_TERMINAL_NEOPIXEL` (691). `KNXIAO_TERM_PIN_NEOPIN1/2` are therefore never defined
for any KNeoPix; the JSON reproduces today's state (terminal 1,2,3,6,7,8) and does not invent the two NeoPixel
terminal pins.
Not in the header: catalog fields, PSRAM.

## 5. Shelly-Plus-2PM (`devices/Shelly-Plus-2PM.json`)

| JSON | Value | Source |
|---|---|---|
| deviceMacro / hwId / thirdParty | DEVICE_SHELLY_PLUS_2PM_V019 / 0x2503 / yes | Shelly.h:146, 155, 156 |
| id / name | Shelly-Plus-2PM / Shelly Plus 2PM (PCB v0.1.9) | Shelly.h:157-158 |
| memory.flashMB | 4 | Shelly.h:159 (unconditional today; generated under `#ifndef`) |
| info.text / url | (text) / https://www.shelly.com | Shelly.h:160-161 |
| mcu | ESP32 | Shelly.h:28 region "Shelly Plus (ESP32-U4WDH, 4 MB embedded flash)" |
| relay-1 / relay-2 | 13 "O1" / 12 "O2", activeOn HIGH | Shelly.h:163-168 |
| inputs | 5, 18 | Shelly.h:170-171 |
| i2c-pm sda/scl, power-meter ADE7953, irq | 26 / 25, 27 | Shelly.h:173-177 |
| ntc | 35, device temperature | Shelly.h:179-180 |
| button / prog.button / interruptOn | 4 / 4 / FALLING | Shelly.h:182, 306-309 |
| prog.led | 0, LOW | Shelly.h:312-315 |
| knx.ip.default | wifi | Shelly.h:294-298 |
| debugSerial | Serial | Shelly.h:325-327 |
| defines SHELLY_PM_ADE7953 | flag | Shelly.h:174 |

Not in the header (left out): ADE7953 I2C address, KNX TP (none, Shelly.h:295), catalog fields.
Comment only, no macro (left out): GPIO22 Add-On DIGITAL IN (Shelly.h:152).

## 6. SMARTMF-SEN-V4 (`devices/SMARTMF-SEN-V4.json`)

| JSON | Value | Source |
|---|---|---|
| deviceMacro / hwId / id / name | DEVICE_SMARTMF_SENSORMODUL / 0x230C / SMARTMF-SEN-V4 / Smart-MF Sensormodul V4 | SmartMF.h:323-326 |
| revision ID1..ID4, ADC | 10, 11, 12, 23, 26 | SmartMF.h:328-333; generic HW_REVISION_ID1..3, HW_ANALOG_ID 370-373 (no HW_REVISION_ID4 today, none generated) |
| prog.led / prog.button / saveInterrupt | 1 HIGH / 0 / 29 | SmartMF.h:335-338 |
| knx.tp uart/rx/tx | 0 / 17 / 16 | SmartMF.h:339-341 (KNX_SERIAL not set: OGM-Common defines.h:83-85 default Serial1) |
| inputs 1..4 | 2, 4, 6, 7 | SmartMF.h:343-346, 374-375 |
| i2c0 sda/scl/instance | 20 / 21 / Wire | SmartMF.h:348-349, 358-360 |
| rgb-led-driver PCA9632 0x60 | | SmartMF.h:357 |
| i2c1 sda/scl/instance | 14 / 15 / Wire1 | SmartMF.h:351-352, 364-366 |
| onewire-master DS2484 0x18, busmaster 1, channels 30 | | SmartMF.h:361-363 |
| adc 0x49, gain 2 | | SmartMF.h:376-380 |
| onewire-power enable/short | 8 / 9 | SmartMF.h:367-368 |
| buzzer | 27 | SmartMF.h:354, 369 |
| LED_INIT() | prog LED only: same as the automatic wiring, no code file (2026-11-25) | SmartMF.h:382-383 |

Not in the header: HW_INFO_TEXT, DEVICE_THIRD_PARTY, flash, mcu (no explicit statement), ADC chip type, catalog fields.

## 7. reference-all.json

Not a device: `reference: true`, hwId **0xF000**, id `REFERENCE-All`, build flag `DEVICE_REFERENCE_ALL`.
Range 0xF000-0xFFFF: main group 0xF is unused in every header and in the README table (0x1 OpenKNX, 0x2 third party,
0x3 Community); the schema forces this range for `reference: true` and CI rejects it for real devices.
Values are placeholders on an RP2350B-sized GPIO range (0..47), each GPIO used once except via shared/sharedWith
(port-5/relay-1 on 18 like the Dig2Go, i2c/spi pins on the app connector). It is not buildable hardware (RMII Ethernet
on an RP2350 does not exist; it is there to show the type). Generated header: `reference-all.generated.h`.

## Result of the machine comparison (`python3 -I .tools/regtool.py --compare`)

| Device | equal-named macros, value-equal | today only | generated only |
|---|---|---|---|
| OKNXIAO-V1-KNeoPix-2040 | 71 / 71 | 9 internal selectors (`OKNXHW_OPENKNXIAO_RP2040`, `_V1_COMMON`, `_V1_TERMINAL`, `_V1_TERMINAL_NEOPIX`, `_V1_NEOPIXEL`, `_RP2040_V1_LED1/2`, `PREFIX_ID/NAME`); 2 aliases of the data ports `KNXIAO_TERM_PIN_NEOPIN1/2` (D4/D5, Xiao.h:691-693, no reader) | - |
| QuinLED-Dig-Uno-V3-Ethernet | 54 / 54 | - | DEVICE_PSRAM_SIZE_MB (new) |
| REG1-SA-4xSELV | 50 / 50 | 3 internal selectors (`OKNXHW_REG1_APP_SA_4XSELV`, `_CONTROLLER2040_V1`, `_FRONT_RGB`) | - |
| REG2-PP-V1-DD-Meter | 95 / 95 | 7 internal selectors (`OKNXHW_REG2_DD_FRONT_LEDS`, `_METER`, `_PIPICO_V1_COMMON`, `_PIPICO_V1_LED1`, `_PIPICO_V1_SAVE_INTERRUPT`, `PREFIX_ID/NAME`) | - |
| SMARTMF-SEN-V4 | 49 / 49 (incl. LED_INIT()) | - | - |
| Shelly-Plus-2PM | 29 / 29 | - | HW_RELAY_1/2_ACTIVE_ON (new) |

The "today only" selectors have no reader in the local checkouts (`OpenKNX_Clean`, `OpenKNX-Router_Clean`,
`OpenKNX-v1Dev`; grep -w over *.h/*.cpp/*.hpp/*.ini). A GitHub-wide search across all OAMs was not done; it is the
step that settles whether any of them must go into `defines` before the switch.

2026-11-25: SMARTMF-SEN-V4 `thirdParty: true` ergänzt (Smart-MF/Devices.h:349 `DEVICE_THIRD_PARTY`, seit 2026-11-18 im Header).
