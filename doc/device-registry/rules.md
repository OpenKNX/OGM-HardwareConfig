# Rules: additivity and CI checks

Concept and author: Erkan Çolak

> **Concept, not active.** The device registry is a proposal; nothing of it is built or run. Its files lie as a prototype
> in [`prototype/`](prototype/). Paths in this text describe the target layout in the repo (e.g. `devices/` instead of
> `doc/device-registry/prototype/devices/`). The board headers keep coming from the hand-written headers in `include/HardwareConfig/`.

## 1. Additivity (what a change to schema.json may do)

1. **schemaVersion** `"<major>.<minor>"` in every file. Minor = something was added; major = something was removed or
   changed (the only place where that is allowed). The schema in the repo is strict (`additionalProperties: false`) so CI
   catches misspelled keys; it always describes the latest minor. A reader outside the repo (ETS script, web page,
   Studio) built for `1.x` ignores keys it does not know instead of validating with an older schema, so every later
   `1.y` file stays readable for it.
2. **Within a major only optional additions.** A new field or property is optional and has a documented default that
   reproduces the previous behaviour (e.g. `standard` default true, `serial-led-chain.props.enable` default true).
   A new *required* field is a major. A new typed field is a schema entry plus one line in `devices/mapping.json`
   (macro, value path and type, condition); the generator is not changed for it.
3. **Never rename, remove or retype** a field, property, component type, role name, LED `kind` or bus-device type within a
   major. A clearer name is added next to the old one; the old one is marked `"deprecated": true` in the schema.
4. **Enums are appended only** (`vendor`, `platform`, `mcu`, `levelShifter`, `kind`, `chip` of `gpio-expander`, ...). A
   value is never removed or reordered; a misspelled value is deprecated, not fixed.
5. **Generated macro names never change.** A name listed in `devices/mapping.json` stays and keeps its meaning. A better name is
   written in addition (alias), never instead.
6. **Deprecated fields are still generated until the next major.** Example: `infoLed` (old `INFO_LED_PIN`) is still
   written as `INFO1_LED_PIN`; CI warns, it does not fail.
7. **Order-significant lists are append-only, checked against the last released state:** port numbers `n`
   (ETS stores `n - 1`), relay numbers, binary-input order, status-LED order, `OPENKNX_GPIO_*` expander order
   (it fixes the `0x<i>xx` pin codes), `hwId`. CI compares each device with the file at the base of the PR
   (`git show <base>:devices/<id>.json`): an existing `n` may not move to another GPIO or label meaning, may not be
   removed, a new one gets the next free number.
8. **Unknown component types are accepted.** The schema checks only the common shape; the generator writes only
   their `macros`; their pins take part in the conflict check like any other pin. This lets a product add a new kind
   of part without waiting for a schema release; a later minor can give it a standard contract (additive, rule 2).
9. **Facts in the device file, code in the code file.** `defines` (facts without a field yet) and the code file (`code`)
   are allowed and listed in every CI report, so a fact that hides there can get a field later. A key of `defines` or a
   macro of the code file must not equal a macro the generator writes **for this device** (CI error); a contract name the
   generator does not write here (e.g. `OPENKNX_SERIALLED_ENABLE` with `props.enable: false`) is allowed.
10. **Every new schema rule gets a test file** in `tests/device-registry/invalid/` that breaks exactly it; the CI fails
    when the schema accepts one of them. Today 39 files; rules without one yet are listed in section 4.

## 2. CI checks (per PR, on the merged view after `extends`)

Where: **S** = schema (ajv in the CI, the editor while typing), **E** = editor while typing, **G** = generator
`Build-DeviceHeaders.ps1 -Rules` / `-Check` in the CI (planned), **C** = CI step.

| # | Check | Severity | Where |
|---|---|---|---|
| 1 | File valid against devices/schema.json (JSON Schema 2020-12) | error | S, C |
| 2 | File name = `id` in `devices/` and `families/`; `extends` targets exist, are `abstract`, no cycle | error | E (name), G |
| 3 | `hwId` and `deviceMacro` unique over all files; a real device not in 0xF000-0xFFFF, a `reference` file only there; a family (`abstract`) has no `hwId`, `deviceMacro`, `name`, `category` | error | S (range, family), E (unique), G |
| 4 | During migration: `deviceMacro` + `id` + `name` match the hand-written header (cpp, like check_devices.py) | error | G |
| 5 | **No GPIO twice** unless one side is `shared: true` or one names the other in `sharedWith`; same for expander pins; one part never uses one pin under two roles; checked for the base and for each option | error | E, G |
| 6 | `port` and `relay` numbers 1..N without gaps, every `n` once per type; `binary-inputs` pins 1..N without gaps; relay N <= 8, port N <= 64 (HardwarePorts.h:13, 539-541) | error | S (maxima), E, G |
| 7 | Label lengths: `info-led.label` <= 20 (README; generator `$PART_ROW_LABEL_MAX`), `info.text`, `info.text2` <= 255 (README) | error | S |
| 8 | Port/relay label: no length limit exists in today's tools; proposal: agree one with the ETS text width | open | - |
| 9 | `{"name"}` refs exist in `pinNames`, `{"expander"}` refs name a standard `gpio-expander`, `@id` refs exist, `{"palette"}` colours exist in `ledPalette` | error | E (palette), G |
| 10 | A macro written twice with different values | error | G |
| 11 | Serial LED (`kind: serial`) without an enabled `serial-led-chain`; `index` < `count` of the chain | error | G |
| 12 | More than one Ethernet interface | warning | G |
| 13 | Use of a deprecated field, of `defines`, of a code file: listed | warning | G |
| 14 | Append-only check of rule 1.7 against the base of the change | error | E (against the loaded file), G (against git) |
| 15 | Generated header preprocesses without error (`g++ -E`) for the device and for each option, and its `LED_INIT()` compiles against the OGM-Common LED classes (`g++ -fsyntax-only`) | error | G |
| 16 | `info-led.props.defaultFunction` is a value of the LED function list of OGM-Common (`PT-SLEDFunc`: 0..4 today); Adafruit sets 10 today (Adafruit/Devices.h:78), so: listed, not stopped | warning | G |
| 17 | A device file is never deleted (a file at the base is missing in the change); a removed device gets `status: deprecated` and keeps its `hwId` (README of the repo: an ID is never given again) | error | G |
| 18 | `hwId` main group 0x2 exactly when `thirdParty: true`; sub group matches the vendor table of the README (0x20 Gledopto, 0x21 QuinLED, ...) | error | E (group), G |
| 19 | A `deviceMacro` of a device file is not also a board block of a hand-written header (one device, one place) | error | G |
| 20 | Generated headers match the device files (`-Check`); on a difference the job fails and offers the regenerated headers as artifact; the CI never commits | error | G, C |
| 21 | `info.logo` names a PNG that exists under an include folder | error | G |
| 22 | The hardware profile of the demo is still current (HW-Profiler `-Check`); a change there needs a new demo version | error | C |
| 23 | `overridable` names only macros the device writes, each name once (as entry or in a `with` list) | error | G |
| 24 | Migration of a device: the generated block (with its code file) and the old block define the same macros with the same values (`-dM`), without a build flag and with each build flag its `#if` lines use. Function-like macros are compared by their call, fully expanded: same statements, `addLed` in any order; comments, `do { } while (0)`, the comma operator in place of `;`, and `addLed` with or without `openknx.leds.` are the same. An old `LED_INIT()` that does exactly what the automatic wiring of OGM-Common does (Led/Manager.cpp:20-50) equals no `LED_INIT()` | error | G (`-Compare`) |
| 25 | Pin fits the chip (`devices/mcu-pins.json`, values from ESP-IDF `soc_caps.h` / `spi_pins.h` / `Kconfig.spiram` and pico-sdk `platform_defs.h`): GPIO exists, not on the flash bus, no output role on an input-only GPIO; PSRAM/octal pins and RP2350B-only pins are warnings; a device without `mcu` is a warning (no pin check) | error / warning | E, G |
| 26 | Code file exists and defines exactly the function-like macros in `code.provides` (object-like macros: see rule 1.9) | error | G |
| 27 | Code file redefines no macro the generator writes for this device (a fact belongs in the device file) | error | G |
| 28 | `options`: every `flag` once, no `flag` equal to a `deviceMacro`; an option part has its own `id` (no base id) and `standard: false`, so it writes only its macros; an option define may replace a value of the device, never a collective macro (`*_COUNT`, `OPENKNX_BI_GPIO_PINS`, `OPENKNX_SLED_IDs`, `OPENKNX_GPIO_*`) or `LED_INIT`; checks 5, 15 and 25 run with each option set | error | S (standard, id), E, G |
| 29 | Editor validation decides every file like ajv: all device files, `tests/device-registry/valid` and `tests/device-registry/invalid` | error | C |
| 30 | Every file in `tests/device-registry/invalid` is rejected by the schema | error | C |

## 3. Migration of the v1-registry files

The 20 device files on `origin/v1-registry` validate against this schema after adding three fields each:
`schemaVersion`, `deviceMacro`, `hwId` (tested 2026-11-17: 20/20 valid). All catalog fields keep name, type and values; the
schema only appends enum values (`platform` XIAO, `mcu` ESP32-C3/C5/C6).

## 4. Open points (decide before 1.0)

- Internal selector macros (`OKNXHW_REG2_PIPICO_V1_COMMON`, ...): no reader found locally; a GitHub-wide search
  over all OAMs decides which ones go into `defines`.
- Whether `revision-id` and `uart` get a standard contract.
- Boards that are not published (development boards, `status: planned`): every board needs a file once it is migrated;
  the aggregator of OpenKNX.github.io decides by `status` which ones the wiki shows.
- Scripts still to write (PowerShell 5.1): `generator/Build-DeviceHeaders.ps1` (generate, `-Check`, `-Rules`) and
  `generator/Convert-HeaderToDevice.ps1` (migration, ARCHITEKTUR.md). The JSON Schema check in the CI uses ajv-cli (Node,
  on the runner), no script in the repo.
- Rules without a test file yet: `knx-tp-line` with `n` other than 2, `status-led` beyond the SLED count, a palette colour without `ledPalette` entry (editor check only).
- Phase 2: the HW-Profiler reads the merged device files directly instead of the generated headers (no preprocessor and
  no PlatformIO platforms needed to read facts); the header stays for the firmware.
