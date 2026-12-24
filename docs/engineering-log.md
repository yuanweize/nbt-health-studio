<!-- SPDX-License-Identifier: MPL-2.0 -->
# Engineering log

Dated, append-only record of findings, decisions and their evidence. Newest last. Hidden reasoning is not recorded; conclusions and evidence are.

## 2026-12-24: project start (0.1.0)

**Baseline.** Owner's car: F11 530d xDrive LCI, 11/2013, N57; head unit HU_NBT confirmed with E-Sys; software build not yet read; an aftermarket CarPlay box is fitted. Upstream at start: NBTFoundry/sdk `cf21a82`, NBTFoundry/manager `c5be18a` (0.54.0 pre-release era), toolchain 1.6.0 (SHA-256 pinned by the SDK).

**Findings from upstream documentation (sources in the manager's `docs/`).**
- Classic NBT is x86 (Atom), QNX 6.5, no GLSL compiler: apps draw on the CPU (`original-nbt.md`). One source tree builds both units; packages are per CPU (`platform qnx6.5-x86`).
- Diagnostics in a module go through the runner from bridge 1.26 (`sdk/docs/native-apps.md`). Classes: `read`, `codes`, `clear`, `control`, `drive`, `mhd-monitor` (`diag-bridge.md`).
- F-series cars: without an ENET activation in the OBD port the gateway's Ethernet is off; the head unit's MOST tunnel reaches the DME on some cars (`engine-diagnostics.md`). Unknown for NBT.
- Car data is written on change only (`app-bridge.md` §6) → ADR 0004.
- Package limits found by building: car-data policy ≤ 16 names **and ≤ 255 bytes**; settings ≤ 12 with ≤ 6 choices and labels ≤ 24; manifest ≤ 2048 bytes. The car-data list was cut from 16 to 13 names (dropped `engine.consumption` — unit undocumented —, `driving.averageConsumption`, `vehicle.dayNightChangeOver` — encoding unverified).

**Licence boundary.** The CIC reference project's licence (MITNC-NC-1.0) excludes AI developers and commercial use; its clone was deleted before any file other than the licence and the file list was opened. ADR 0007.

**Issues found and fixed.**
1. *Screens rebuilt empty every frame* on the real desktop app (the shot tool was fine). Root cause: `nbt::ui::Surface::bind()` only ever sets `*rebound = true`; the loop did not clear it, so `screens.rebuild()` ran before every frame. Fix: clear before each bind; rebuild + update together. Evidence: debug log showed 24 rebuilds in 3 s before, 0 after; regression assertion in `UserLaunchTest.test_demo_runs_and_stops_when_asked`. Upstream note: worth a doc line in the SDK's `surface.hpp`.
2. *LVGL 9.6 API*: flag functions deprecated (`lv_obj_set_hidden`, `lv_obj_is_hidden`, `lv_obj_set_scrollable`, `lv_obj_set_clickable`), style getters take `lv_part_t`.
3. *UBSan in LVGL's NEON blend* on aarch64 hosts (Docker on Apple silicon): `0xFF << 24` on `int` in `lv_draw_sw_blend_neon_to_rgb888.c:1266`. Third-party, harmless on the targets (ARMv7 build uses its own path; x86 has no NEON). Suppressed for that file only (`tests/ubsan.supp`); candidate upstream report to LVGL.
4. *Static initialisation*: `extern const float` limits would have made the signal table dynamically initialised; made `constexpr`. Objects with constructors in `main` moved to the heap (no guarded statics in the module runtime). `check-static-init` OK.
5. *Template attribution*: the template's notice header named the project "NBTFoundry nbt-health-studio" with NBTFoundry's source URL; corrected to this project with credit for adapted parts; NBTFoundry logos removed.
6. *UI legibility*: BMW theme accent is red; data lines, arcs and DEMO moved to neutral blue/violet; tile headers show a quality dot instead of a word when live; schematic labels shortened (all languages).

**Evidence (0.1.0).** `docs/evidence/test-desktop-0.1.0.log` (260 core checks; 16 tests OK), `test-asan-0.1.0.log` (8 launches OK under ASan/UBSan), `check-module-0.1.0.txt` (both modules valid, ABI 1.1), `nbt-verify-0.1.0.txt` (both packages verified, policies, SHA-256). Not done: QNX VM (no SDP), car.

## 2026-12-24: 0.2.0 (profiles, coverage, battery, diesel aftertreatment, history)

**Vehicle facts corrected.** Source: the owner's ISTA+ 4.39.20 control-unit tree photograph of 2026-02-06 (private; partial VIN visible, so it stays out of the repository). It shows `5'/F11/Sports Wagon/-/N57,-/AUTO/ECE/LL/2013/11` and, among others, the control units DDE, EGS, GWS, EMF, VTG, DSC, SZL, ICM, VDM, EDCSVL/SVR/SHL/SHR, ACSM, **SCR**, EKPS, SVT, KOMBI, HU-H, TCB, ZGM, CAS, FRM, JBE, IHKA, EHC, SMFA, TRSVC, CON, TBX, PDC, FLA, HKL, STML, LHML (STMR and LHM_R not responding; 6 fault memory entries, in IHKA, FRM, JBE and HU-H, at that moment). The owner reports that ISTA read SCR faults (level signal, heating circuit, pressure) in earlier sessions; no such session record was found as a file on this machine, so those details are recorded as the owner's report, not as tool evidence. Consequence: 0.1.0's "AdBlue/SCR not expected (EU5)" was an unfounded inference from the production date and is withdrawn ([compatibility](compatibility.md), [ADR 0008](adr/0008-vehicle-profiles-and-capability-discovery.md)).

**Decisions.** Vehicle profiles as data with evidence; discovery never concludes "not fitted"; unknown unit addresses (SCR) are never guessed (ADR 0008). Coverage-aware health and a status per system; "All monitored systems OK" replaced by coverage-stating verdicts (ADR 0009). AdBlue level through standard PIDs 85/9B decodes only the byte whose formula the public PID table gives (checked 2026-12-24); other SCR values need definition files. Regenerations: DDE flag > DDE counter reset > temperature heuristic, each labelled. Charge state from the battery sensor's current when there is one, else estimated from the voltage with generic bands.

**UI.** Overview: a coverage banner (ring, "10/12", verdict, legend) over a 4 × 3 grid whose tiles separate checked (filled), partly checked (hollow ring), not monitored (hollow square), no data and stale, with a coverage bar each. New views Battery & charging and Diesel aftertreatment (DPF load gauge, regeneration history, AdBlue tank). Systems is a flow-lane schematic (air → engine → exhaust → DPF → SCR; fuel, cooling, battery, oil, gearbox → chassis) with status stripes; partial systems are never drawn green. Tacho ticks and a red zone; a regeneration badge while driving; guidance limits on bars and as dashed lines on charts; a 5-minute trend. Short names for values whose full names were cut. Three tiers (Essential, Advanced, Expert) in the header.

**Issues found and fixed.**
1. Overview and Systems labels truncated (shots 0.1.0 and the first 0.2.0 shots): layout rebuilt, short names added; checked in all 50 pictures (en, zh).
2. Setting choices are at most 12 characters (`PolicyTest`): `demo-standard` renamed `demo-std`.
3. `-Wformat-truncation` only at `-O1` (the ASan build) in the phone page: format into a larger buffer, cut at a UTF-8 boundary for the companion's 120 bytes.
4. The "standard" demo first showed SCR as "No data": the demo did not say what an EU car's support bitmap says (no PID 85/9B); it now marks them unsupported, so SCR shows "Not monitored" as on the real car.
5. `HealthInput` grew two fields: every aggregate initialisation updated (`-Wmissing-field-initializers` under `-Werror`).

**Evidence (0.2.0).** `docs/evidence/test-desktop-0.2.0.log` (core checks; 17 tests OK), `test-asan-0.2.0.log` (launches under ASan/UBSan; no static constructors), `check-module-0.2.0.txt` (both modules valid, ABI 1.1), `nbt-verify-0.2.0.txt` (both packages verified; 0.1.0 packages kept and their hashes unchanged). Not done: QNX VM (no licensed SDP on this machine; not obtained), car (owner: car not ready for testing; no driving test, no head-unit flashing).
