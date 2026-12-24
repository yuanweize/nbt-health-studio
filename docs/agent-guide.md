<!-- SPDX-License-Identifier: MPL-2.0 -->
# Agent guide

For coding agents (and humans) continuing this project. Start with [AGENTS.md](../AGENTS.md) (rules), then this page (workflow and tools).

## Ground truth, in order
1. Live Git state and the source.
2. Tests: `tools/dev.sh test`, `tools/dev.sh asan`.
3. `docs/engineering-log.md`, `docs/compatibility.md`, `CHANGELOG.md`, ADRs.
4. Upstream docs at the pinned commits: `.deps/sdk/docs/*.md`, `.deps/manager/docs/*.md`.

## Tools actually used (0.1.0, 0.2.0)
| Tool | Use |
| --- | --- |
| Docker (Debian trixie image, `tools/docker/Dockerfile`) | Linux desktop build, Xvfb tests, sanitizers, fonts (fontTools, Noto CJK), `nbt-verify` |
| NBT toolchain 1.6.0 (macOS arm64 build) + GNU make 4.4 (Homebrew) | head-unit modules for ARMv7 and x86 |
| NBT Manager `tools/package.py`, `nbt-verify` | signing and verification |
| SDK tools `ui_text.py`, `make_ui_fonts.py`, `check_module.py`, `third_party_notices.py` | texts, fonts, module checks, notices |
| `gh` CLI (read-only) | listing NBTFoundry repositories and releases |
| SDK skills in `.deps/sdk/.claude/skills/` (`port-ui`, `port-package`, `port-tests`, `port-licence`, `port-car-test`, …) | upstream procedures; read the one for the task |
| Project skills in `.claude/skills/` | `hs-add-value`, `hs-add-profile`, `hs-release`, `hs-car-report` |
| `tools/hs_report.py` | offline HTML report from a data folder (desktop run or a copy from the car) |

No MCP server is required to build or test. No credentials are needed; never add any to the repository.

## Workflow
1. Small change → `make unit` (seconds) → `tools/dev.sh test`.
2. UI change → `tools/dev.sh shots` and look at the pictures; `tools/dev.sh preview` for the real window (GL and CPU paths).
3. Head-unit change → `tools/dev.sh modules`.
4. Record a decision as an ADR; a finding with evidence in the engineering log; user-visible changes in CHANGELOG.
5. Keep claims at the verified level (D/B/V/C).

## Pitfalls already met
- `Surface::bind()` never clears `rebound`.
- Package limits: car-data ≤ 255 bytes; ≤ 6 choices per setting; manifest ≤ 2 KiB.
- LVGL 9.6 deprecations; style getters need `LV_PART_MAIN`.
- `uint32_t` is `unsigned long` on the ARM toolchain: cast before `%u`.
- `textf` takes two placeholders only.
- Text limits are UTF-8 bytes (CJK = 3).
- The macOS shell's `make` is 3.81: use `gmake`.
- Setting choices are at most 12 characters (`PolicyTest`); settings ≤ 12 (all used in 0.2.0).
- The ASan build is `-O1`: it raises `-Wformat-truncation` where `-O2` does not. Run `tools/dev.sh asan` after UI text changes.
- Every `T_…` id used in code must exist in all seven `text/*.txt`; then `make text` (in Docker: it needs Noto CJK). Byte limits: `#@ max` above the keys.
- `HealthInput` and other aggregates: initialise every field (`-Wmissing-field-initializers`).
- Health must never call a system checked from one value: add key slots in `health.cpp` (`kKeys`) for a new system; values only definition files give go in `definition_only()`.
- Vehicle facts go into `src/core/profile.cpp` with their evidence, never into rules or screens (ADR 0008). Do not guess diagnostic addresses.
- Look at the pictures after any UI change (`tools/dev.sh shots`, both `en` and `zh`): truncation only shows there.
