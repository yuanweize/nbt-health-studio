<!-- SPDX-License-Identifier: MPL-2.0 -->
# For coding agents

NBT Health Studio: an NBT Manager **module** (C++11, NBT App SDK, LVGL 9.6) for BMW NBT (x86) and NBT EVO (ARMv7). Read [docs/agent-guide.md](docs/agent-guide.md) for workflow, tools and pitfalls, and [docs/architecture.md](docs/architecture.md) before structural changes.

## Canonical development baseline
Use the primary checkout on `main` and start new changes from current `origin/main`. Before concurrent work, inspect status and coordinate in a separate branch/worktree; integrate reviewed changes back into main, never overwrite another agent's uncommitted changes. Historic preview branches and release tags are archives, not alternative product baselines. Do not move published tags or rebuild packages under the same version.

## Non-negotiable rules
1. **Read only.** Build no UDS request other than `22`, `01`, `03`, `07`, `19`; never call `Diag::clear()`; never add a `bridge-diag` class other than `read`/`codes`. `PolicyTest` and `SourceSafetyTest` enforce it.
2. **Parked only** for details and fault reading; unknown speed is not parked (ADR 0005).
3. **No invented data.** A value appears only when a source gave it; missing data is never OK; thresholds and identifiers carry their origin in `docs/data-catalog.md`.
4. **No private data** in the repository: VIN, keys, accounts, positions, real car logs. Synthetic data only. Private keys live outside (`~/.nbt/`).
5. **Licences.** MPL-2.0 code only. Do not read or copy the CIC reference project (licence excludes AI developers; ADR 0007). Credit facts taken from compatible projects where used.
6. **Claims match evidence**: desktop (D), built (B), VM (V), car (C). Nothing is C yet.
7. **Vehicle facts are profiles with evidence** (`src/core/profile.cpp`, ADR 0008): never infer equipment from a model year; discovery never concludes "not fitted"; never guess a diagnostic address.
8. **Coverage before verdicts** (ADR 0009): a system is "Checked OK" only with its key values live; partial, stale, no data and not monitored stay distinct on every screen, the phone and the report.

## Build and test
```sh
tools/dev.sh bootstrap   # once: .deps/sdk, .deps/manager at release/*.ref, the toolchain
tools/dev.sh image       # once on macOS/Windows
make unit                # core only, seconds
tools/dev.sh test        # desktop build + every test (Docker on macOS)
tools/dev.sh asan        # sanitizers + check-static-init
tools/dev.sh modules     # ARMv7 + x86 modules
```
C++11, no exceptions, no RTTI, nothing before `main`, bounded buffers. `src/core/` has no SDK or LVGL includes. Texts: edit all seven `text/*.txt`, then `make text`. Signals: append only; `python3 tools/gen_catalog.py`.

## Where to look upstream (pinned)
- SDK: `.deps/sdk/docs/api.md`, `ui.md`, `native-apps.md`; skills in `.deps/sdk/.claude/skills/<name>/SKILL.md` (`port-ui`, `port-package`, `port-tests`, `port-licence`, `port-car-test`, `port-release`).
- Manager: `.deps/manager/docs/app-bridge.md`, `diag-bridge.md`, `engine-diagnostics.md`, `original-nbt.md`, `car-data-properties.tsv`, `PROTOCOL.md`.

## Project skills
`.claude/skills/hs-add-value`, `hs-add-profile`, `hs-release`, `hs-car-report`.

## Records to keep current
CHANGELOG, `docs/engineering-log.md` (dated findings + evidence), ADRs for decisions, `docs/compatibility.md` for car results and profiles, `docs/evidence/` for a release's test logs, `docs/release-notes/<v>.md`. Keep older packages in `dist/` (rollback).
