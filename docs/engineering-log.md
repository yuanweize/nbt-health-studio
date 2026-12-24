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
