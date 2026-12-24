<!-- SPDX-License-Identifier: MPL-2.0 -->
# Roadmap

Ordered by value; each step keeps the read-only and parked-only rules.

## Done in 0.2.0 (desktop)
Vehicle profiles with evidence, coverage-aware health, battery and diesel aftertreatment views, regeneration tracking, session history and summaries, desktop replay and an offline HTML report, fault explanations. See CHANGELOG.

## Done in 0.3.0 (desktop, first public pre-release)
HMI layout pass (English and Chinese checked picture by picture), brake-fluid reminder beside the oil service, demo videos of the real desktop app, the GitHub pre-release with signed packages, checksums and evidence.

## 0.4: first car evidence (classic NBT, F11 530d) — needs the car
- Run [docs/car-validation.md](docs/car-validation.md) on the F11 (steps 1–20): health check, car data names that answer on `NBT_…`, the diagnostic route (MOST tunnel without ENET, gateway with ENET), the DDE index, PID 85/9B, CPU frame time on the new views.
- Record results in `docs/compatibility.md`; tune polling to measured answer times; raise the `f11-n57-scr` profile's evidence to "read on this car" where the car answers.
- Verify the CDS day/night state and enable it for `display=auto`.

## 0.5: definition files from owners
- SCR (AdBlue level, temperature, pressure, heater, NOx) and IBS (current, health, temperature) identifiers for the DDE 7.3x, contributed with provenance and verified on a car; ship them only as documented examples.
- The SCR control unit's diagnostic address from a public, licence-compatible source; only then add it to the package policy (read and codes) and the profile.

## Later
- Car profiles per model (expected systems), selectable or auto-detected from engine info and the DDE index.
- More languages once the SDK offers them (Czech).
- Submission to NBTFoundry's community catalog after car evidence ([docs/community-submission.md](docs/community-submission.md)).
- EntryNav2 package once NBT Manager supports it in cars.

## Not planned
Clearing codes, coding, flashing, actuator tests, anything that writes to a control unit; cloud services; paid APIs.
