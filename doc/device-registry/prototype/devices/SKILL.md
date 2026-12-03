---
name: device-registry
description: Add or change an OpenKNX device file (devices/<id>.json, families/<id>.json) of the device registry in OGM-HardwareConfig, and its code file where a board needs code - fields, LED kinds, component types, options, hwId rules, numbering, pins per processor, validation, header generation. Load before creating or editing a device file, when a new board is to be added, or when someone asks how a board is described for OpenKNX.
---

# OpenKNX device registry: device files

> **Concept, not active:** these files are a prototype in `doc/device-registry/prototype/`. Do not add or change device files
> here for a real board; the board headers in `include/HardwareConfig/` are the source.


Concept and author: Erkan Çolak. Rules for the agent: `AGENTS.md` next to the schema. Simply explained: `GERAETEDATEI.md`.

## The model in one paragraph

One JSON file per device holds the facts of the board. A generator writes the board header from it (same macro names as
before), the HW-Profiler of every OAM reads that header for ETS, the catalog (wiki, toolbox) reads the same file. What is
code (LED choice at start, start sequences, `#error`) stays C in `include/HardwareConfig/Code/<id>.h`, named in `code`.
The device file is the only source of facts; generated headers are never edited; the CI only checks.

## Top-level fields

| Field | Meaning |
|---|---|
| `schemaVersion` | `"1.0"` |
| `id`, `name`, `deviceMacro`, `hwId`, `hardwareName` | identity; file name = id; `hwId` `0xHUVV`, unique, never reused |
| `reference`, `abstract` | reference file (hwId 0xF000-0xFFFF) / family that is only merged in |
| `extends` | families to merge in (objects key by key, components and bus devices by id, entries without id added; `id`, `abstract`, `reference`, `$schema`, `source` not inherited) |
| `vendor`, `category`, `platform`, `formFactor`, `network`, `power`, `status`, `availability`, `description`, `links`, `translations` | catalog |
| `thirdParty` | true exactly for main group 0x2 |
| `mcu`, `memory`, `levelShifter`, `debugSerial`, `pinNames` | board basics; `mcu` selects the pin data in `devices/mcu-pins.json` |
| `knx` | `tp` (serial, uart, rx, tx), `ip.default` (lan / wifi) |
| `prog` | `led` (kind gpio or serial), `button` |
| `powerFail` | `saveInterrupt`, `savePower` |
| `info` | device card in ETS: `text`, `text2`, `url`, `logo` |
| `ledPalette` | named colours of the serial LEDs |
| `components[]` | every other part: `type`, `n`, `label`, `pins`, `led`, `props`, `macros`, `shared`, `sharedWith`, `standard`, `source` |
| `defines` | facts without a field yet (listed by the CI) |
| `overridable` | macros written under `#ifndef`; `{macro, with}` = nested default (with exists only with the default of macro) |
| `options[]` | assembly options: `flag`, `text`, `defines`, `components` (own `id`, `standard: false`: own macros only), `source`; written under `#ifdef <flag>` |
| `code` | `file` (`HardwareConfig/Code/<id>.h`) and `provides` (function-like macros it defines) |
| `source` | where the facts come from |
| `infoLed` | deprecated (old INFO_LED_PIN), use an `info-led` component |

## LEDs

Every LED has one shape, chosen by `kind`:

| kind | Fields |
|---|---|
| `gpio` | `pin`, `activeOn`, `dimmable` |
| `rgb` | `r`, `g`, `b`, `activeOn` (required), `color` |
| `serial` | `index` (position in the LED chain), `color` |

`prog.led` and `info-led` take `gpio` or `serial`; `user-led` takes all three. `activeOn` is required for `gpio` and `rgb`.
The generator writes `LED_INIT()` when the LEDs are mixed (serial and GPIO), when there is a `user-led`, an RGB LED or
`dimmable: false`, unless `code.provides` names `LED_INIT`.

## Component types with a contract (see devices/mapping.json)

`port`, `relay`, `info-led`, `user-led`, `serial-led-chain`, `neopixel-led`, `wifi-led`, `button`, `binary-inputs`,
`i2c-bus` / `spi-bus` with bus devices (`display`, `rtc`, `gpio-expander`, `ethernet-spi`, `sdcard`),
`ethernet-rmii`, `knx-tp-line`, `status-led`, `temperature-sensor`; `power-meter` writes `HW_POWER_METER` (no fields of its
own). Any other `type` is accepted and writes only its `macros`.

## Pins

A pin is a GPIO number, `{"name": "D1"}` (from `pinNames`), `{"expander": "<id>", "pin": 3}` (GPIO expander), or
`{"symbol": "LED_BUILTIN"}`. `-1` = not connected. `devices/mcu-pins.json` lists per processor which GPIOs exist, which are
flash and which are input only.

## Checklist before handing over

- [ ] validated with ajv (command in `AGENTS.md`), output `valid`
- [ ] `hwId` free in `devices/`, right main group and vendor sub group, `thirdParty` matches
- [ ] `deviceMacro` unique, `id` = file name
- [ ] no `n` moved or removed against the last commit; new parts appended
- [ ] no GPIO twice (unless `shared` / `sharedWith`), every GPIO valid for the processor
- [ ] every pin value has a `source`
- [ ] code only in the code file, `code.provides` complete; no fact in the code file
- [ ] headers regenerated with `generator/Build-DeviceHeaders.ps1`, never edited by hand; no schema change mixed in
