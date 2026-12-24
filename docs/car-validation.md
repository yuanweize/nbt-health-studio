<!-- SPDX-License-Identifier: MPL-2.0 -->
# First test in a car (F11 530d, classic NBT)

**Not done yet** (0.3.0: the owner's car is not ready for testing; no driving test and no head-unit flashing were done). This is the plan; record results in `docs/compatibility.md`, the engineering log and a car compatibility issue. Never post a VIN or full logs.

## Before the car
1. Read the head unit's software build (E-Sys or NBT Manager's self test: Car › Self test › Head unit › software build). It must start with `NBT_`.
2. Install NBT Manager per NBTFoundry's guide; confirm App Manager under Multimedia opens and the phone pairs.
3. On the desktop: `tools/dev.sh test` passes; take `dist/healthstudio-<v>-x86.nbt` and its SHA-256. Keep the previous version's package (`dist/healthstudio-0.1.0-x86.nbt`) on the phone as the rollback.
4. In the phone app's settings: Vehicle profile `f11-n57-scr` (the owner's car), Data source `auto`.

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

## 0.2.0 additions (same visit, parked, after the steps above)
| # | Step | Expect | Record |
| --- | --- | --- | --- |
| 13 | Overview with the F11 profile | SCR / AdBlue "Not monitored" (unless PID 85/9B answer); Electrical "Partly checked" without IBS values; the banner's count plausible | screenshot (phone) |
| 14 | Data sources, Expert | whether PIDs 85 / 9B are in the support bitmap (AdBlue level "Live" or "Not on this car") | list |
| 15 | Battery & charging, engine idling 5 min | charge state Charging / Holding plausible, "Estimated from voltage"; the voltage chart without gaps | |
| 16 | Diesel aftertreatment | DPF since/interval from the DDE identifiers; "Of the usual interval" plausible | values |
| 17 | After a drive with a regeneration (passenger notes when the DDE's counter goes back) | Trip & history lists it "completed · DDE counter"; temperatures plausible | count only |
| 18 | Fault memory › push on a code | the explanation opens; units with unknown addresses listed as "not asked" | |
| 19 | Ignition off, copy the data folder, `python3 tools/hs_report.py <folder>` on a computer | `sessions.csv` has a row; the HTML report opens offline | never share it publicly |
| 20 | Frame time on the NBT's CPU path on Overview, Systems, Battery, Diesel | turning stays smooth; iDrive responsive | subjective + log |

## 0.3.0 additions (same visit, parked)
| # | Step | Expect | Record |
| --- | --- | --- | --- |
| 21 | Trip & history: does "Mark brake fluid changed" appear (not "The head unit's clock is not set")? | the head unit's clock is valid for applications | yes / no |
| 22 | Essential at idle and in a short parked rev to 3000 rpm by the owner (passenger checks the screen) | four digits clear of the ring; gear and speed readable below it | photo of the screen only |

## Stop conditions
Stop and remove the app if iDrive becomes slow, the camera does not show, audio drops, any warning lights appear that were not there, or the head unit does not sleep. Report what happened.

## After
Measured answer rate (Data sources), frame smoothness on the Atom CPU, any wrong unit or scale. Update `release/` only after these.
