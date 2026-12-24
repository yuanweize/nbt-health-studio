<!-- SPDX-License-Identifier: MPL-2.0 -->
# Roadmap

Ordered by value; each step keeps the read-only and parked-only rules.

## 0.2: first car evidence (classic NBT, F11 530d)
- Run [docs/car-validation.md](docs/car-validation.md) on the F11: health check, car data names that answer on `NBT_…`, the diagnostic route (MOST tunnel without ENET, gateway with ENET), the DDE index, CPU frame time.
- Record results in `docs/compatibility.md` and as a car profile; tune polling to measured answer times.
- Verify the CDS day/night state and enable it for `display=auto`.

## 0.3: deeper diesel and battery data
- IBS (intelligent battery sensor) state of charge and health from definition files contributed by owners, with provenance.
- DPF soot load and regeneration request status where documented; AdBlue/SCR where fitted.
- Trip regeneration log (start, end, temperatures) and a regeneration history view.

## 0.4: history and reports
- Session browser on the car (from `history/`), daily and per-trip summaries.
- Replay of a history file on the desktop as a data source (for bug reports without a car).
- Report on the phone page as a paged list.

## Later
- Car profiles per model (expected systems), selectable or auto-detected from engine info and the DDE index.
- More languages once the SDK offers them (Czech).
- Submission to NBTFoundry's community catalog after car evidence ([docs/community-submission.md](docs/community-submission.md)).
- EntryNav2 package once NBT Manager supports it in cars.

## Not planned
Clearing codes, coding, flashing, actuator tests, anything that writes to a control unit; cloud services; paid APIs.
