<!-- SPDX-License-Identifier: MPL-2.0 -->
# Data catalog

Every value Health Studio knows, where it can come from, and the guidance it is judged against. A value in this list is **not** a claim that a car has it: sources discover that at run time.

## Quality states

| State | Meaning | Shown as |
| --- | --- | --- |
| Unavailable | no source has given it | `-`, "Unavailable" |
| Not on this car | a source asked and the unit said no (NRC 31/11/12, or absent from the support bitmap) | "Not on this car" |
| Live | fresh from a source | value, green dot |
| Calculated | fresh, but derived or approximated (boost when the outside pressure is unknown, trip distance from speed) | value, "Calculated" |
| Stale | older than three refresh periods plus 1.5 s (at least 3 s); never judged | greyed value, "Stale", age in Expert |
| Simulated | the demo | value, violet dot, DEMO chip |

Source priority when several give one value: definition file > UDS manufacturer > UDS standard > OBD mode 01 > iDrive car data > calculated. A worse source only fills in once the better one is stale.

iDrive car data arrives **on change** only. Held values are re-stamped while the channel shows life (any name changed in the last 15 s) and go stale after that ([ADR 0004](adr/0004-cds-change-driven-staleness.md)).

## Values

Generated from the source by `tools/gen_catalog.py`; `make test` fails while it is stale. Units are the stored base units; screens convert. Thresholds marked here are the **catalog's generic guidance**; the electrical system has context rules below.

<!-- catalog:start -->
| Key | System | Unit | Sources | Warn | Critical | Refresh ms |
| --- | --- | --- | --- | --- | --- | --- |
| `rpm` | Engine | 1/min | CDS `engine.RPMSpeed`; OBD/UDS PID 0C |  |  | 500 |
| `load` | Engine | % | OBD/UDS PID 04 |  |  | 1000 |
| `torque` | Engine | Nm | CDS `engine.torque`; OBD/UDS PID 62; calculated: PID 62 × PID 63 |  |  | 1000 |
| `pedal` | Engine | % | OBD/UDS PID 49 |  |  | 1000 |
| `engine_runtime` | Engine | s | OBD/UDS PID 1F |  |  | 10000 |
| `engine_state` | Engine | state | CDS `engine.status` |  |  | 2000 |
| `coolant` | Cooling | °C | CDS `engine.temperature`; OBD/UDS PID 05 | > 112 | > 120 | 2000 |
| `oil_temp` | Lubrication | °C | CDS `engine.temperature`; OBD/UDS PID 5C | > 135 | > 145 | 2000 |
| `intake_air` | Air & boost | °C | OBD/UDS PID 0F | > 70 | > 85 | 2000 |
| `map` | Air & boost | kPa | OBD/UDS PID 0B, PID 70 |  |  | 500 |
| `baro` | Air & boost | kPa | OBD/UDS PID 33 |  |  | 10000 |
| `boost` | Air & boost | kPa | calculated: MAP − baro |  |  | 500 |
| `boost_target` | Air & boost | kPa | OBD/UDS PID 70; UDS 22 42C8 @ 12 (experimental) |  |  | 1000 |
| `maf` | Air & boost | g/s | OBD/UDS PID 10 |  |  | 1000 |
| `egr_cmd` | Air & boost | % | OBD/UDS PID 2C |  |  | 2000 |
| `rail_pressure` | Fuel | kPa (shown bar) | OBD/UDS PID 23 |  |  | 1000 |
| `fuel_rate` | Fuel | L/h | OBD/UDS PID 5E |  |  | 1000 |
| `fuel_level` | Fuel | % | OBD/UDS PID 2F | < 10 |  | 10000 |
| `fuel_litres` | Fuel | L | CDS `sensors.fuel` |  |  | 10000 |
| `range` | Fuel | km | CDS `sensors.fuel` | < 50 |  | 10000 |
| `avg_consumption` | Fuel | L/100 km | definition file only |  |  | 10000 |
| `module_voltage` | Electrical | V | OBD/UDS PID 42 |  | < 11.5 / > 15.8 | 2000 |
| `battery_charge` | Electrical | % | CDS `sensors.battery` | < 50 | < 30 | 10000 |
| `battery_soh` | Electrical | % | definition file only | < 60 | < 40 | 30000 |
| `battery_current` | Electrical | A | definition file only |  |  | 2000 |
| `egt` | Exhaust & DPF | °C | OBD/UDS PID 78 | > 850 | > 950 | 1000 |
| `dpf_dp` | Exhaust & DPF | kPa | OBD/UDS PID 7A |  |  | 2000 |
| `dpf_in` | Exhaust & DPF | °C | OBD/UDS PID 7C; UDS 22 44EF @ 12 (experimental) |  |  | 2000 |
| `dpf_out` | Exhaust & DPF | °C | OBD/UDS PID 7C |  |  | 2000 |
| `dpf_soot` | Exhaust & DPF | g | definition file only |  |  | 10000 |
| `dpf_since` | Exhaust & DPF | km | UDS 22 44BF @ 12 (experimental) |  |  | 10000 |
| `dpf_avg` | Exhaust & DPF | km | UDS 22 44C7 @ 12 (experimental) |  |  | 30000 |
| `adblue_level` | Exhaust & DPF | % | definition file only | < 15 | < 5 | 30000 |
| `speed` | Drivetrain | km/h | CDS `driving.speedActual`; OBD/UDS PID 0D |  |  | 500 |
| `gear` | Drivetrain | state | CDS `driving.gear` |  |  | 1000 |
| `gearbox_oil` | Drivetrain | °C | UDS 22 DA12 @ 18 (experimental) | > 125 | > 135 | 5000 |
| `tpms` | Chassis | state | CDS `sensors.tirePressureWarning` |  |  | 10000 |
| `park_brake` | Chassis | state | CDS `driving.parkingBrake` |  |  | 5000 |
| `ambient` | Climate | °C | CDS `sensors.temperatureExterior`; OBD/UDS PID 46 |  |  | 10000 |
| `odometer` | Vehicle | km | CDS `driving.odometer` |  |  | 30000 |
| `mil` | Vehicle | state | OBD/UDS PID 01 |  |  | 10000 |
| `obd_dtc_count` | Vehicle | count | OBD/UDS PID 01 |  |  | 10000 |
| `dist_mil` | Vehicle | km | OBD/UDS PID 21 |  |  | 30000 |
| `dist_clear` | Vehicle | km | OBD/UDS PID 31 |  |  | 30000 |
| `day_night` | Vehicle | state | definition file only |  |  | 10000 |
<!-- catalog:end -->

## Health rules beyond the thresholds

| System | Rule | Level | Origin |
| --- | --- | --- | --- |
| Electrical | supply voltage ≤ 11.5 V or ≥ 15.8 V | Critical | generic 12 V lead-acid/AGM limits |
| Electrical | engine running: < 12.2 V (BMW's regenerative charging lets it fall to about 12.5 V at times) or > 15.3 V | Attention | generic charging-system guidance |
| Electrical | engine off: < 12.2 V (about 50 % state of charge at rest) | Attention | generic battery rest-voltage tables |
| Electrical | battery charge (iDrive) below 30 % / 50 % | Attention / Note | catalog thresholds, softened |
| Cooling | coolant < 60 °C after 20 min of running, outside air above −10 °C | Note | heuristic (thermostat stuck open) |
| Air & boost | boost more than 40 kPa below the engine's own target for 8 s, load > 70 % | Note | heuristic |
| Exhaust & DPF | distance since regeneration more than twice the average between regenerations | Note | heuristic |
| Vehicle | MIL requested / emission codes stored (PID 01) | Attention | the engine computer's own verdict |
| Vehicle | fault memory entries from the last read | Note | the units' own memory |
| Chassis | TPMS status non-zero (codes not decoded) | Note | iDrive's own status |
| Fuel | level below 10 % / range below 50 km | Note | convenience |

Missing or stale values never make a system OK. A system whose every value the car declined is "Not reported".

## Standard values: polling

From `src/core/obd.cpp`: the **fast** set (engine speed, vehicle speed, load, MAP, boost control) each round; one slow value in turn (two when parked). While the car moves, only values marked `driving` there are asked (speed, rpm, load, MAP, coolant, oil, voltage, fuel level, monitor status). Requests are spaced at 2/s (gentle) or 4/s (normal) parked and half that moving.

## Manufacturer identifiers (experimental)

Re-entered from NBTFoundry/nf-gauges `src/defs.cpp` (MPL-2.0), as reported there for DDE 7.0x/7.2/7.3 (incl. D73N57A0, D73N57E0), DDE 7.5 and DDE 8.3 and an 8HP gearbox. Asked only when the engine computer's index (`22 F150`) is one of nf-gauges' list; asked once; dropped for good on NRC 31/11/12.

| Value | Unit | Request | Decode | Note |
| --- | --- | --- | --- | --- |
| `boost_target` | 0x12 | `22 42C8` | u16 / 109.225 kPa abs, minus baro | PCR_pDesVal |
| `dpf_in` | 0x12 | `22 44EF` | u16 / 31.9683 − 50 °C | Exh_tPFltUs |
| `dpf_since` | 0x12 | `22 44BF` | u32 / 1000 km | PFltRgn_lSnceRgn |
| `dpf_avg` | 0x12 | `22 44C7` | u16 km | PFlt_lAvrgRgn |
| `gearbox_oil` | 0x18 | `22 DA12` | u16 − 48 °C (−47…200) | 8HP, parked only |

## Definition files

CSV in nf-gauges' format, sent to the app from the NBT Manager phone app (capability `files`, `.csv`, 1 MiB, 4 MiB quota):

```csv
id,label,unit,ecu,did,pos,type,mul,div,add,min,max,rate
battery_soc,,,40,XXXX,1,u8,1,1,0,0,100
ibs_current,IBS current,A,12,XXXX,3,s16,1,100,0,,,fast
```

- `id`: one of the keys above (or nf-gauges aliases `battery_soc`, `fuel_level`, `range`, `gearbox_temp`, `boost_target_abs`, `dpf_in_temp`), or a new name (up to 8 custom values, shown in Expert with your label and unit).
- `ecu`, `did` hex; `pos` 1-based; `type` u8 s8 u16 s16 u32 s32 big-endian; value = raw × mul / div + add; `min`/`max` bound a valid reading; `rate` `fast` or `slow`.
- A file's line replaces the built-in one for the same value. Lines that do not parse are listed in Data sources.
- Only `22` reads are sent, to units the package's policy lists for `read` (12, 18). Identifiers come from each unit's SGBD; none are included here. See `examples/definitions/`.

## Not available (and why)

- **BMW CBS service data, IBS state of health, AdBlue level, DPF soot mass**: not in the standard values and not documented for these units; possible through definition files once an owner verifies them.
- **BMW fault texts**: not public. Codes and their ISO 14229 status are shown, with a web search.
- **VIN, position**: never asked (privacy).
- **Split-screen panel**: the SDK offers none on the NBT; NBT Manager's status line carries a 24-character summary.
