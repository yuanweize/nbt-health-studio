<!-- SPDX-License-Identifier: MPL-2.0 -->
# Architecture

## Context

```mermaid
flowchart LR
  subgraph Car
    DME["DME/DDE 0x12"] --- GW["Gateway / MOST"]
    EGS["EGS 0x18"] --- GW
    OTHER["VTG, DSC, CAS, KOMBI, IHKA"] --- GW
    IDRIVE["iDrive (HU_NBT / NBT EVO)"] --- GW
  end
  subgraph HeadUnit["Head unit (QNX 6.5)"]
    MGR["NBT Manager<br/>plugin, worker, signing"] -->|car-data files| HS
    MGR -->|diag bridge: read, codes| HS
    MGR -->|companion, files, status| HS
    RUN["nbt-runner"] -->|loads module, host ABI| HS["Health Studio module<br/>nbt-healthstudio.so"]
  end
  PHONE["NBT Manager phone app"] <-->|paired, local| MGR
  IDRIVE -->|CDS properties| MGR
  GW -->|UDS / OBD| MGR
```

Health Studio is a **module** (MPL-2.0, no GPL) loaded into NBT Manager's `nbt-runner`. It never opens sockets, never talks to the car directly and never spawns processes: every car access goes through a bridge NBT Manager grants under the signed package policy ([ADR 0001](adr/0001-nbt-manager-module.md)).

## Layers

| Layer | Path | Depends on | Tested by |
| --- | --- | --- | --- |
| Core: catalog, store, decoders, health, trip, journal, demo | `src/core/` | C++11 + POSIX threads only | `tests/unit/test_core.cpp` (260 checks), any compiler |
| Car: CDS reader, diagnostics worker | `src/car/` | SDK `CarData`, `Diag` | launch tests (not granted), car validation |
| UI: look, screens, phone page | `src/ui/` | SDK UI kit (LVGL 9.6) | launch tests under Xvfb, shots, ASan/UBSan |
| Main | `src/main.cpp` | all | launch tests |
| Shot tool | `src/shot.cpp` | core + UI | `make shots` |

```mermaid
flowchart TB
  CDS["CdsReader (main loop, 4 Hz)"] --> STORE
  DIAG["DiagWorker (own thread, rate-limited)"] --> STORE
  DEMO["demo_step (simulated drive)"] --> STORE
  STORE["Store: latest sample, source, time, history, session stats (mutex)"] --> SNAP["Snapshot (quality computed at read time)"]
  SNAP --> HEALTH["health_evaluate: per system, drive state"]
  SNAP --> TRIP["TripMeter"] --> JOURNAL
  SNAP --> JOURNAL["Journal: history CSV, trips, service, report"]
  HEALTH --> UI["Screens (Surface views + kit pages)"]
  HEALTH --> PHONE["PhonePage (companion)"]
  HEALTH -->|parked?| DIAG
```

## The data model

- **Signal catalog** (`signals.hpp`): 45 values plus 8 custom slots, append-only order (history CSV columns). Each has a system, quantity (base unit), display range, generic thresholds and an expected refresh period.
- **Store** (`store.hpp`): one slot per signal with value, time, source, flags, session min/max/mean; a 10-minute history (240 points, 2.5 s) with NaN gaps; source priority ([ADR 0003](adr/0003-data-quality-model.md)).
- **Quality is computed when read**, from the age and the signal's period: a value cannot silently stay "live".
- **Health** (`health.hpp`): per system, from fresh values only; unknown is never OK; context rules (voltage vs engine state); heuristics labelled.
- **Drive state**: parked only from a fresh speed below 1 km/h held 2 s; moving from ≥ 3 km/h; otherwise unknown, which locks details like moving ([ADR 0005](adr/0005-driving-safety.md)).

## Diagnostics worker

One thread, blocking SDK calls, cancellable:

1. **Discover**: `22 F150` (the DDE index), support bitmaps `22 F400…F4E0`, else OBD `01 00…E0`. Unsupported values are marked *Not on this car*.
2. **Run**: the fast set each round, one slow value in turn (two parked), one definition in turn; spaced to the rate setting, halved while moving; only `driving` values while moving.
3. **Faults** (on request, parked, re-checked per unit): OBD `03`, `07` on 0x12, then `19 02 0D` on the seven units; aborted if the car moves.
4. **Back-off**: busy (another tester) 15 s, no route 30 s, six timeouts 20 s, then rediscover.

Built requests: `22`, `01`, `03`, `07`, `19`. Nothing else exists in the code; the package grants only `read` and `codes` ([ADR 0002](adr/0002-read-only-by-construction.md)).

## Screens

- **Live views** (Overview, Essential, Advanced, Systems, Trends, Expert): LVGL objects made once on a `Surface`, updated in place at 4 Hz; a label set to the same text redraws nothing. On the classic NBT the same objects are drawn by the CPU and handed over with `present_pixels()` by the SDK ([ADR 0006](adr/0006-ui-surface-and-kit-pages.md)).
- **List views** (Trip & service, Fault memory, Share report, Data sources): the UI kit's `Page`, in NBT Manager's look, with its dialog and QR code.
- Layout in density-1 units on a 640 × 240 grid (1280 × 480 at density 2).
- Navigation: turn/tilt change views; push opens a view's selection; BACK returns; long BACK leaves (the SDK).

## Persistence

`NBT_DATA_DIR` only (removed with the app). History rows every 5 s while values are live, 20 sessions × 1 MiB; trips; service mark; report. A health check writes nothing.

## Build and packages

- Desktop: Linux/X11 build (`make host`), in Docker on macOS/Windows (`tools/docker/Dockerfile`).
- Head unit: NBT toolchain 1.6.0 (Clang/LLD, picolibc, libc++), pinned by the SDK commit in `release/sdk.ref`; `make module` (ARMv7) and `make module QNX_CPU=x86` (x86). `check_module.py` verifies imports, ABI note and the licence gate.
- Packages: NBT Manager's `tools/package.py` (manager commit in `release/manager.ref`), signed RSA-3072, `nbt-verify`-checked.
