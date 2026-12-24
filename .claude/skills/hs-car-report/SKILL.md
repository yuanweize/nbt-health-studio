---
name: hs-car-report
description: Turn an owner's in-car test of NBT Health Studio into compatibility records — without private data. Use after a car test, a compatibility issue, or when updating docs/compatibility.md.
---

# Record a car report

1. Collect only: model, engine, year, head unit + software build, NBT Manager and Health Studio versions, OBD-port state (nothing / ENET), the Data sources lines, which values are Live / Not on this car / Unavailable (Expert), the F150 index, answer rate, any wrong scale or unit, and the stop conditions of `docs/car-validation.md`. **No VIN, no position, no full logs, no screenshots showing personal data.**
2. Update `docs/compatibility.md` (the unit row's level C only for what was actually seen), the F11 table if it is that car, and add a dated entry to `docs/engineering-log.md` with the evidence path.
3. If a value scales wrongly, add a unit test reproducing the record bytes, fix the decoder, note it in CHANGELOG.
4. If iDrive car-data names behave differently on NBT (e.g. not change-driven), revisit ADR 0004 and record the outcome.
