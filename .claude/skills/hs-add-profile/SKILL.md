---
name: hs-add-profile
description: Add or correct a vehicle profile in NBT Health Studio (expected systems and control units with their evidence) without inferring equipment from a model year. Use when a car's equipment is known from a workshop tool, the owner or the car's own answers, or when a compatibility claim turns out wrong.
---

# Add or correct a vehicle profile

Rules: ADR 0008 (`docs/adr/0008-vehicle-profiles-and-capability-discovery.md`). Never put a VIN, a photograph or a log in the repository.

1. **Evidence first.** For each system and unit write down how it is known: model line (the line's usual build), owner (their word), workshop tool (a tool's control-unit list for that car), read on this car (Health Studio got an answer). A production year is not evidence of an emission package.
2. **Profile.** In `src/core/profile.cpp` add a `ProfileUnit` table and a `Profile` (append to `ProfileId` in `profile.hpp`; ids are ASCII, at most 12 characters, because they are a setting choice). Systems in `System` order; `kPresUnknown` where there is no evidence. Only a profile may say `kPresAbsent`, and only with evidence.
3. **Addresses.** Give a unit's diagnostic address only from a public, licence-compatible source and only if `release/package.args --bridge-diag` lists it; otherwise 0 (never asked; shown as "not asked (address not public)"). Changing the policy is a separate, reviewed change (PolicyTest, `kFaultUnits`).
4. **Texts.** `profile_<id>` in all seven `text/*.txt` (≤ 40 bytes), `kProfileText` order in `profile_text()` (`src/ui/screens.cpp`), `make text`.
5. **Setting.** Add the id to `profile|Vehicle profile|...` in `release/package.args` (≤ 6 choices).
6. **Tests.** `test_profiles_and_coverage` in `tests/unit/test_core.cpp`: presence and evidence of what the profile claims, and that nothing is absent without evidence; `make unit`; a shot scene in `src/shot.cpp` if it changes what Overview shows.
7. **Records.** `docs/compatibility.md` (profile table, with the evidence and its date), the engineering log (what was wrong before, the source), CHANGELOG.
