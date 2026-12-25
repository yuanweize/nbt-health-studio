<!-- SPDX-License-Identifier: MPL-2.0 -->
# Compatibility

Status as of community 0.4.1 (2026-12-25). **Nothing has been verified in a car.** Levels: **D** desktop (simulated) · **B** built + `check_module.py` + `nbt-verify` · **V** QNX VM or the NBTFoundry simulator · **C** car.

**V: limited external confirmation.** [The NBTFoundry maintainer](https://github.com/NBTFoundry/community-apps/pull/33#issuecomment-8063228804) confirmed installation, startup, picture and closing of community v0.4.1 in the NBT, NBT EVO and EntryNav2 simulators. No actual ECU values, paired phone, independent QNX VM or physical car were confirmed. The SDK's QNX VM and the [NBTFoundry simulator](https://github.com/NBTFoundry/simulator) (MPL-2.0, published 2026-12-24) both need a licensed QNX SDP 6.5 SP1; the simulator also needs an x86-64 Linux desktop (KVM for NBT) and the owner's own firmware (`/opt`, `/etc` of an NBT EVO) or BMW flash data (PSdZData) for NBT's iDrive. The development machine is an arm64 Mac without an SDP, so neither has run. An independent simulator test remains useful before the car: `nbt-sim up --target nbt --headless -d`, `nbt-sim install dist/community-release-0.4.1/healthstudio-0.4.1-x86.nbt`, `nbt-sim open healthstudio`, `nbt-sim screenshot`.

## Head units

| Unit | CPU / graphics | Package | Level | Notes |
| --- | --- | --- | --- | --- |
| NBT (HU_NBT, iDrive 4, builds `NBT_…`) | Intel Atom E6xx (i386), no GLSL: CPU-drawn frames | `healthstudio-<v>-x86.nbt` (`platform qnx6.5-x86`) | D, B, V (external) | NBT Manager support on NBT is early testing (NBTFoundry, 0.50.2+). Which iDrive car-data names answer, and whether the gateway answers the head unit, are unknown. |
| NBT EVO (iDrive 6, builds `NBTevo_…`) | ARMv7, GLES2 | `healthstudio-<v>.nbt` (`qnx6.5-armv7le`) | D, B, V (external) | Car-data formats documented from NBTevo_Y21432J. |
| EntryNav2 | ARM, Linux | no separate package | V (external) | Community v0.4.1 simulator smoke test only; no dedicated target build or physical-car evidence in this repository. |
| CIC, MGU (iDrive 7+) | — | — | — | Not supported by NBT Manager. |

Requirements: NBT Manager with the bridge 1.26 runner for diagnostics in a module (older managers: car data only, the diagnostics line says "Not available"); companion for the phone page (0.8.0+); files for definition files.

## Data paths per car family (expected, from NBTFoundry's docs)

| Car | iDrive car data | Engine computer |
| --- | --- | --- |
| F-series with NBT (2012–2016), e.g. F10/F11 | through NBT Manager's MOST client (`docs/original-nbt.md`); names unverified | **MOST tunnel** (FBlock 0x06, requests ≤ 16 bytes known to pass; Health Studio's largest is 4 bytes) or the gateway over the OBD Ethernet when an ENET cable or adapter activates it. Whether NBT's tunnel reaches the DDE: unknown. |
| F-series LCI / G-series with NBT EVO | yes | MOST tunnel (reported on a 320i N20 for `22`), gateway with ENET; G31 reported no gateway without ENET |
| Supra A90 | yes | KOMBI via SOME/IP (not used here) |

## Vehicle profiles (0.2.0)

Chosen with the `profile` setting; `auto` is the generic one. Presence comes with its evidence ([ADR 0008](adr/0008-vehicle-profiles-and-capability-discovery.md)); discovery on the car can only add "fitted (read on this car)".

| Profile | Chassis / engine | DPF | SCR (AdBlue) | Gearbox, xDrive | Evidence |
| --- | --- | --- | --- | --- | --- |
| `generic` (`auto`) | any | unknown | unknown | fitted (model line) | none beyond every combustion car |
| `f1x-n57` | F10/F11, N57 | fitted (model line) | **unknown**: depends on the build | unknown | model line |
| `f11-n57-scr` | F11 530d xDrive, N57, automatic, ECE, 11/2013, HU_NBT | fitted (model line) | **fitted** (workshop tool) | EGS, VTG fitted (workshop tool) | one owner's ISTA+ 4.39.20 control-unit tree, 2026-02-06 |

Control units in `f11-n57-scr` as that tree lists them, with the addresses Health Studio uses: DDE 12, EGS 18, VTG 19, DSC 29, CAS 40, KOMBI 60, IHKA 78 (fault memory, read only); SCR, EKPS, FRM, JBE, EMF, ICM, VDM, EHC, HU-H: **address not public, never asked**.

## The F11 530d xDrive (N57D30, 11/2013): what to expect

**Correction (0.2.0).** 0.1.0 said "AdBlue / SCR not expected: the 2013 EU5 530d has no SCR". That was an inference from the production date and is **wrong for the owner's car**: its ISTA+ control-unit tree lists an SCR control unit, and ISTA read SCR faults on it (owner's report: level signal, heating circuit, pressure). Health Studio now shows SCR as *fitted, not monitored* on that profile until a source gives its values.

| Area | Expected | Level | Why |
| --- | --- | --- | --- |
| Engine computer | DDE 7.3x (index in `22 F150`) | — | N57 family; nf-gauges lists D73N57A0/E0 indexes |
| Standard values | most of: rpm, speed, load, MAP, coolant, IAT, baro, MAF, rail pressure, module voltage, EGR, monitor status; possibly oil temperature, fuel rate, EGT, DPF PIDs | — | EU-era diesel; the support bitmaps decide |
| DPF since/between regenerations, DPF inlet | likely, through the DDE identifiers | — | reported for D73N57A0/E0 |
| DPF regeneration | detected from the DDE counter (completed) or temperatures (estimated) | D | `src/core/regen.cpp` |
| Gearbox oil (8HP, 0x18 `DA12`) | possible | — | reported for an 8HP on a G31 |
| **SCR / AdBlue** | **fitted** (ISTA). Level through PID 85/9B only if the DDE offers them (rare on EU cars); temperature, pressure, heater, NOx: **definition file only** | D | identifiers not public; SCR unit address not public |
| xDrive transfer case (VTG 0x19) | fault memory only | — | no live values defined |
| Battery (IBS) | supply voltage at the DDE (PID 42) and iDrive's battery charge; current, health, temperature need definition files | D | not in standard values |

D = desktop only (simulated, including the "standard" demo that mimics this car without definition files). Nothing here is C (car) yet.

## Screens and panels

Designed for 1280 × 480 (density 2). Other panel sizes the SDK supports scale by density; only 1280 × 480 is exercised in tests and shots.

## Languages

Published v0.4.x supports seven languages; the unsigned v0.5.0 candidate supports thirteen using official SDK 0.27.0 and Manager 0.56.0 beta. Complete guide and catalog coverage: [locales](locales/README.md). English and Simplified Chinese are maintained; other translations welcome native-speaker review. NBT Manager chooses the language.
