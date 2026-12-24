<!-- SPDX-License-Identifier: MPL-2.0 -->
# Contributing

Thank you for helping. The most valuable contributions right now are **car reports** and **translations**; code is welcome too.

## Ground rules

1. **Read only, always.** No change may build a UDS request other than `22`, `01`, `03`, `07` or `19`, or add a `bridge-diag` class other than `read` and `codes`. Tests enforce it (`SourceSafetyTest`, `PolicyTest`).
2. **No invented data.** A value is shown only when a source gave it. Every new value in `docs/data-catalog.md` names its source and verification level (desktop, built, VM, car) and, for a threshold, where it comes from.
3. **No private data.** Never commit a VIN, keys, account names, phone numbers, positions, or raw diagnostic logs of a real car. Use the simulated drive or synthetic fixtures.
4. **No incompatible code.** Contributions are MPL-2.0. Do not paste code from projects whose licence is not compatible (the CIC reference project in ACKNOWLEDGMENTS.md is one). Facts from compatible sources are credited where they are used.
5. **Safety over refresh rate.** Fewer requests while moving; details only parked.

## Car reports

Open a *Car compatibility report* issue. Park, ignition on or engine idling, open Data sources and Expert, and describe what is Live, Not on this car or Unavailable. No VIN, no logs.

## Translations

`text/<lang>.txt`, the same keys as `text/en.txt`. English and Simplified Chinese are maintained; German, French, Italian, Spanish and Japanese are first drafts and need native review. Limits per block (`#@ max N`) are bytes of UTF-8 (a CJK character is three). Then `make text` (Docker: `tools/dev.sh` image has the fonts) and commit `src/text.*` and `src/fonts`.

Current [language coverage and extension roadmap](docs/locales/README.md) separates UI support from translated guides.

A language NBT Manager does not offer yet (for example Czech) needs a change in the SDK's language list first (`nbt/ui/text.hpp`); open an issue there.

## Code

- C++11, no exceptions, no RTTI, nothing before `main` (`make check-static-init`); bounded buffers.
- `src/core/` stays free of SDK and LVGL headers and has unit tests in `tests/unit/test_core.cpp`.
- Before a pull request: `tools/dev.sh test`, `tools/dev.sh asan`, `tools/dev.sh modules`.
- Large decisions get an ADR in `docs/adr/`; noteworthy findings a dated entry in `docs/engineering-log.md`.

## Adding a value

1. Append to `enum Signal` and `kDefs` in `src/core/signals.*` (never reorder: logs keep columns).
2. Decode it from its source (`obd.cpp`, `cds.cpp`, or a built-in definition in `defs.cpp` with its provenance).
3. Add `sig_<key>` to all seven catalogs, run `make text`.
4. Add it to the data catalog with its verification level, and a unit test.
