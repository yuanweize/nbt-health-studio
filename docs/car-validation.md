<!-- SPDX-License-Identifier: MPL-2.0 -->
# First test in a car (F11 530d, classic NBT)

**Not done yet.** This is the plan; record results in `docs/compatibility.md`, the engineering log and a car compatibility issue. Never post a VIN or full logs.

## Before the car
1. Read the head unit's software build (E-Sys or NBT Manager's self test: Car › Self test › Head unit › software build). It must start with `NBT_`.
2. Install NBT Manager per NBTFoundry's guide; confirm App Manager under Multimedia opens and the phone pairs.
3. On the desktop: `tools/dev.sh test` passes; take `dist/healthstudio-<v>-x86.nbt` and its SHA-256.

## In the car (parked, handbrake on, engine idling or ignition on)
| # | Step | Expect | Record |
| --- | --- | --- | --- |
| 1 | Add the developer key; install the x86 package; approve on screen | install OK, health check OK | manager version |
| 2 | Start Health Studio (source `auto`) | Overview within 5 s | start time |
| 3 | Data sources | iDrive car data: Granted / N values; Engine diagnostics: state and path | screenshot (phone) |
| 4 | Expert, scroll all | which values are Live, Not on this car, Unavailable; F150 index | list |
| 5 | Essential while idling 5 min | rpm, coolant, oil, voltage move plausibly; nothing Stale | |
| 6 | Turn the controller through all views; push, BACK; long BACK | no freeze; leaves cleanly; iDrive responsive | |
| 7 | Select reverse with the app open | reversing camera shows (NBT Manager hides apps) | |
| 8 | Fault memory › Read (parked) | entries or "No entries", units answered | count only |
| 9 | Share report › scan QR with a phone | plain text | |
| 10 | Drive a short loop (passenger watching) | Essential/Advanced only; Expert locked; values live | |
| 11 | Engine off, ignition off | app stops or values go stale; head unit sleeps normally | battery voltage next morning |
| 12 | Repeat 3–4 with an ENET cable in the OBD port (nothing else connected) | gateway path may appear | |

## Stop conditions
Stop and remove the app if iDrive becomes slow, the camera does not show, audio drops, any warning lights appear that were not there, or the head unit does not sleep. Report what happened.

## After
Measured answer rate (Data sources), frame smoothness on the Atom CPU, any wrong unit or scale. Update `release/` only after these.
