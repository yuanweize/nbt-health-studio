# Bounded summary history: v0.4.1 maintenance candidate

**Not released.** Source/build commit `417f5d465807452edd5b0da26f6c2488168f901a`. Version 0.4.1, proposed sequence 5. The released v0.4.0 and its community-catalog source pin remain unchanged. No signed package or new tag was generated.

## Verification (2026-12-24)

- Native `gmake unit`: **485 checks, 0 failed**.
- Native core with AddressSanitizer and UndefinedBehaviorSanitizer: **485 checks, 0 failed** (leak detection disabled; UB halt on first report).
- `tools/dev.sh test` with the pinned SDK and Manager: **485 core checks, 19 integration/policy/package/notice tests passed**. The new actual desktop-app launch fixture loads 1,200 synthetic entries per summary CSV, appends malformed and torn rows, and verifies the migrated files contain exactly the newest 256 valid records and correct headers. Existing passenger opt-in, vehicle permission policy, local history and replay tests pass.
- `tools/dev.sh modules`: both native-target payloads built with linker `--no-undefined`, and the SDK's `check_module.py` passed ABI 1.1 on classic NBT x86 and NBT EVO ARMv7. Both embed the string `0.4.1 (v0.4.0-3-g417f5d4)`.

## Unsigned build payload hashes (not installation packages)

| Target | SHA-256 |
| --- | --- |
| ARMv7 module | `fbe72796a33eb98f2f1b05b90112f6570999c2d62fe1a8a911945032fdc114ab` |
| x86 module | `6eb7d9e98f470eb5ba476068737156ba8fb0325f8d67d36b7ca4641455291303` |

## Edge cases

- Retention counts, chronological order even when clocks are unknown/repeated, active plus finished summaries, CRLF, incomplete writes, oversize rows, numeric overflow, bad enum/boolean/extra columns, re-open and append after migration.
- A blocked temporary-file replacement leaves all original records unchanged; retry after resolving that obstacle succeeds.
- A pathological damaged tail beyond the 1 MiB scan budget is not compacted or appended to; the original is preserved. Recent valid rows within the scan budget still display.
- File sync precedes atomic rename; power-loss durability depends on the underlying filesystem, and no real power-loss or physical disk-full test is claimed.
- Desktop simulation and target builds only: no QNX VM or physical vehicle test of this candidate. No actual vehicle data used.
