# AGENTS.md – device files of the OpenKNX device registry

> **Concept, not active:** these files are a prototype in `doc/device-registry/prototype/`. Do not add or change device files
> here for a real board; the board headers in `include/HardwareConfig/` are the source.

Concept and author: Erkan Çolak

> **Für alle, die hier einen KI-Agenten arbeiten lassen wollen:** Diese Datei ist die Anweisung für den Agenten, der Skill
> liegt daneben in `devices/SKILL.md`. Beides dem Agenten geben (Claude Code liest `AGENTS.md` bzw. `CLAUDE.md` im
> Repo, den Skill nach `.claude/skills/` kopieren). Dann gelten für ihn dieselben Regeln wie für Menschen.

You add or change the description of a hardware device. You work on device files and, only where a board needs code, on
its code file; everything else is generated.

## What is what

| Path | Role | You may |
|---|---|---|
| `devices/<id>.json` | one device: catalog data and hardware facts | create, change |
| `families/<id>.json` | shared parts (MCU module, base board), `abstract: true` | change with care: every device that `extends` it changes too |
| `include/HardwareConfig/Code/<name>.h` | code of a device or of a shared board part (LED choice at start, start sequences, `#error`), named in `code` | create, change; never a fact the generator writes for that device |
| `devices/schema.json` | the format (JSON Schema 2020-12), German help texts | read only, unless the task is a schema change (then `rules.md` section 1) |
| `devices/mcu-pins.json` | pins per processor from the SDK headers | read |
| `include/HardwareConfig/Generated/` | board headers, written by `generator/Build-DeviceHeaders.ps1` | regenerate, **never edit by hand** |
| `tests/device-registry/` | reference files (`valid/`) and one-error files (`invalid/`) | add an `invalid/` file for every new schema rule |
| `devices/mapping.json` | which field writes which macro (read by the generator; tables in `mapping.md` are written from it) | read only, unless the task is a new typed field (then schema + one line here, `rules.md` section 1) |
| `mapping.md` | the same table, explained with sources | read |
| `rules.md` | extension rules and CI checks | read |
| `GERAETEDATEI.md` | the same rules, simply explained | read |

## Hard rules

1. **The device file is the only source of facts.** Never write or patch a generated header; regenerate it.
2. **Facts in JSON, code in C.** A pin, a LED, a port is a fact. A runtime choice (`if (digitalRead(...))`), a start
   sequence, a `#error` or a block a build may replace is code: it goes into the code file, its function-like macros into
   `code.provides`. The code file never redefines a macro the generator writes.
3. **`hwId` is unique and never reused**, also not from a removed device. Schema `0xHUVV`: main group 0x1 OpenKNX,
   0x2 third party (then `thirdParty: true`), 0x3 community, 0xF reference files only. Take the next free id inside the
   sub group of the vendor; search all files under `devices/` first.
4. **Numbers `n` never move.** Port, relay, LED, input numbers stay; ETS stores `n - 1`. New parts get the next free `n`.
5. **Never delete a device file.** A removed device gets `"status": "deprecated"` and keeps its `hwId`.
6. **File name = `id`** (`devices/<id>.json`). `deviceMacro` is the build flag of the existing header or env; there is no
   fixed rule (`REG1-SA-4xSELV` -> `DEVICE_REG1_SA_4XSELV`, but `Shelly-Plus-2PM` -> `DEVICE_SHELLY_PLUS_2PM_V019`,
   `SMARTMF-SEN-V4` -> `DEVICE_SMARTMF_SENSORMODUL`). For a new device: `DEVICE_` + the id in upper case with `_`.
7. **No build flags of an env** (`MASK_VERSION`, feature switches) in a device file. A part mounted only in some builds is an
   `options` entry (own `id`, `standard: false`, own macros only; other ports, relays or LEDs = a device of its own); a default
   a build flag may replace is `overridable` (`{macro, with}` when more macros exist only with that default).
8. **Typed fields first.** Use the field or component type with a contract (`devices/mapping.json`); a LED always with `kind`. Only for
   a part without a contract: `type` of your choice plus `macros`. `defines` is the last resort; say why in the PR.
9. **No guessing of pins.** Every GPIO comes from the schematic, the vendor pinout or the existing header. Write it into
   `source`. If a value is unknown, ask; do not invent one.
10. **Do not change the schema** to make a file valid. A schema change is its own task: additive only (`rules.md`), with a
    test file in `tests/device-registry/invalid/`.

## Workflow

1. Read `GERAETEDATEI.md`, then the closest existing device file (same vendor or same MCU module).
2. New device: copy that file to `devices/<new id>.json`; set `id`, `name`, `deviceMacro`, a new `hwId`; adapt the parts and
   their `source`. Existing device: change only what the task names.
3. Validate (needs Node; prints `valid` or the error):
   ```
   npx --yes -p ajv-cli@5.0.0 -p ajv-formats@2.1.1 ajv validate --spec=draft2020 --strict-types=false -c ajv-formats -s devices/schema.json -d devices/<id>.json
   ```
4. Check what the schema cannot: `hwId` and `deviceMacro` unique over `devices/`, no GPIO used twice (unless `shared` /
   `sharedWith`), `n` without gaps, nothing renumbered against the last commit (`git diff`), every GPIO valid for the
   processor in `devices/mcu-pins.json` (exists, not flash, no output on an input-only GPIO). The editor shows all of these
   when the file is opened in it.
5. Generate the headers: `powershell -File generator/Build-DeviceHeaders.ps1`.
6. Commit the device file, the code file if any, and the generated headers. The CI checks everything again.

## Report

State per change: file, fields changed, source of every pin value, the `hwId` chosen and why it is free, the validation
output, the generator output. If something could not be verified, say so instead of claiming it.
