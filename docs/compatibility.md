<!-- SPDX-License-Identifier: MPL-2.0 -->
# Compatibility

Status as of 0.1.0 (2026-12-24). **Nothing has been verified in a car.** Levels: **D** desktop (simulated) · **B** built + `check_module.py` + `nbt-verify` · **V** QNX VM · **C** car.

## Head units

| Unit | CPU / graphics | Package | Level | Notes |
| --- | --- | --- | --- | --- |
| NBT (HU_NBT, iDrive 4, builds `NBT_…`) | Intel Atom E6xx (i386), no GLSL: CPU-drawn frames | `healthstudio-<v>-x86.nbt` (`platform qnx6.5-x86`) | D, B | NBT Manager support on NBT is early testing (NBTFoundry, 0.50.2+). Which iDrive car-data names answer, and whether the gateway answers the head unit, are unknown. |
| NBT EVO (iDrive 6, builds `NBTevo_…`) | ARMv7, GLES2 | `healthstudio-<v>.nbt` (`qnx6.5-armv7le`) | D, B | Car-data formats documented from NBTevo_Y21432J. |
| EntryNav2 | ARM, Linux | none | — | NBT Manager not yet in cars; a module "runs unchanged" per the SDK, untested. |
| CIC, MGU (iDrive 7+) | — | — | — | Not supported by NBT Manager. |

Requirements: NBT Manager with the bridge 1.26 runner for diagnostics in a module (older managers: car data only, the diagnostics line says "Not available"); companion for the phone page (0.8.0+); files for definition files.

## Data paths per car family (expected, from NBTFoundry's docs)

| Car | iDrive car data | Engine computer |
| --- | --- | --- |
| F-series with NBT (2012–2016), e.g. F10/F11 | through NBT Manager's MOST client (`docs/original-nbt.md`); names unverified | **MOST tunnel** (FBlock 0x06, requests ≤ 16 bytes known to pass; Health Studio's largest is 4 bytes) or the gateway over the OBD Ethernet when an ENET cable or adapter activates it. Whether NBT's tunnel reaches the DDE: unknown. |
| F-series LCI / G-series with NBT EVO | yes | MOST tunnel (reported on a 320i N20 for `22`), gateway with ENET; G31 reported no gateway without ENET |
| Supra A90 | yes | KOMBI via SOME/IP (not used here) |

## The F11 530d xDrive (N57D30, 11/2013): what to expect

| Area | Expected | Why |
| --- | --- | --- |
| Engine computer | DDE 7.3x (index in `22 F150`, e.g. D73N57A0/E0) | N57 family; nf-gauges lists D73N57A0/E0 indexes |
| Standard values | most of: rpm, speed, load, MAP, coolant, IAT, baro, MAF, rail pressure, module voltage, EGR, monitor status; possibly oil temperature, fuel rate, EGT, DPF PIDs | EU5-era diesel; the support bitmaps decide |
| DPF since/between regenerations, DPF inlet | likely, through the DDE identifiers | reported for D73N57A0/E0 |
| Gearbox oil (8HP, 0x18 `DA12`) | possible | reported for an 8HP on a G31 |
| AdBlue / SCR | **not expected**: the 2013 EU5 530d has no SCR (verify) | shows "Not reported" |
| xDrive transfer case (VTG 0x19) | fault memory only | no live values defined |
| Battery (IBS) | supply voltage at the DDE (PID 42) and iDrive's battery charge; IBS details need definition files | not in standard values |

## Screens and panels

Designed for 1280 × 480 (density 2). Other panel sizes the SDK supports scale by density; only 1280 × 480 is exercised in tests and shots.

## Languages

English and Simplified Chinese maintained; German, French, Italian, Spanish and Japanese drafts. NBT Manager chooses the language (iDrive's, or its own setting).
