---
name: hs-add-value
description: Add a vehicle value (signal) to NBT Health Studio end to end — catalog, decoder, texts in seven languages, data catalog, unit test — without inventing data. Use when adding a new reading, a new OBD PID, a CDS property or a documented manufacturer identifier.
---

# Add a value to Health Studio

1. **Source first.** Name where it comes from: an iDrive car-data property (`.deps/manager/docs/car-data-properties.tsv`), a standard PID (SAE J1979 formula), or an identifier documented by a compatible source (credit it). If there is none, stop: it belongs in a definition file, not the code.
2. **Catalog.** Append to `enum Signal` (before `kCustom0`) and to `kDefs` in `src/core/signals.cpp` in the same position: key, system, quantity (base unit), decimals, display range, thresholds (`N` unless there is a documented origin), refresh period.
3. **Decode.**
   - PID: `obd_signals()`, `obd_decode()`, and `kWanted` (fast? while driving?) in `src/core/obd.cpp`.
   - CDS: `CdsName`, `kNames` (keep ≤ 16 names and ≤ 255 bytes in total), `cds_decode()`; the same order in `release/package.args` `--bridge-cds`.
   - Identifier: `kBuiltIn` in `src/core/defs.cpp` with provenance comment; ECU must be in `--bridge-diag` with `read`.
4. **Texts.** `sig_<key>` in all seven `text/*.txt` (≤ 40 bytes), `make text` in the Docker image; add the TextId to `kSigText` in `src/ui/screens.cpp` in catalog order. If the name is longer than about 14 characters add `ss_<key>` (short name) and a `kShort` entry.
4a. **Coverage.** If it is a key value of its system, add it to that system's slots in `kKeys` (`src/core/health.cpp`); if only a definition file can give it, add it to `definition_only()`. Otherwise a system can look checked without it, or "no data" forever.
5. **Topology.** If it belongs to a component, add it to that node's `sigs` in `kNodeDefs`.
6. **Tests.** A decode case in `tests/unit/test_core.cpp`; `make unit`; `tools/dev.sh test`; `tools/dev.sh shots` and look at the pictures (en, zh) for cut names.
7. **Docs.** `python3 tools/gen_catalog.py`; a line in CHANGELOG; verification level in `docs/compatibility.md`.
