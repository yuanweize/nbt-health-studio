<!-- SPDX-License-Identifier: MPL-2.0 -->
# Engineering log

Dated, append-only record of findings, decisions and their evidence. Newest last. Hidden reasoning is not recorded; conclusions and evidence are.

## 2026-12-24: project start (0.1.0)

**Baseline.** Owner's car: F11 530d xDrive LCI, 11/2013, N57; head unit HU_NBT confirmed with E-Sys; software build not yet read; an aftermarket CarPlay box is fitted. Upstream at start: NBTFoundry/sdk `cf21a82`, NBTFoundry/manager `c5be18a` (0.54.0 pre-release era), toolchain 1.6.0 (SHA-256 pinned by the SDK).

**Findings from upstream documentation (sources in the manager's `docs/`).**
- Classic NBT is x86 (Atom), QNX 6.5, no GLSL compiler: apps draw on the CPU (`original-nbt.md`). One source tree builds both units; packages are per CPU (`platform qnx6.5-x86`).
- Diagnostics in a module go through the runner from bridge 1.26 (`sdk/docs/native-apps.md`). Classes: `read`, `codes`, `clear`, `control`, `drive`, `mhd-monitor` (`diag-bridge.md`).
- F-series cars: without an ENET activation in the OBD port the gateway's Ethernet is off; the head unit's MOST tunnel reaches the DME on some cars (`engine-diagnostics.md`). Unknown for NBT.
- Car data is written on change only (`app-bridge.md` §6) → ADR 0004.
- Package limits found by building: car-data policy ≤ 16 names **and ≤ 255 bytes**; settings ≤ 12 with ≤ 6 choices and labels ≤ 24; manifest ≤ 2048 bytes. The car-data list was cut from 16 to 13 names (dropped `engine.consumption` — unit undocumented —, `driving.averageConsumption`, `vehicle.dayNightChangeOver` — encoding unverified).

**Licence boundary.** The CIC reference project's licence (MITNC-NC-1.0) excludes AI developers and commercial use; its clone was deleted before any file other than the licence and the file list was opened. ADR 0007.

**Issues found and fixed.**
1. *Screens rebuilt empty every frame* on the real desktop app (the shot tool was fine). Root cause: `nbt::ui::Surface::bind()` only ever sets `*rebound = true`; the loop did not clear it, so `screens.rebuild()` ran before every frame. Fix: clear before each bind; rebuild + update together. Evidence: debug log showed 24 rebuilds in 3 s before, 0 after; regression assertion in `UserLaunchTest.test_demo_runs_and_stops_when_asked`. Upstream note: worth a doc line in the SDK's `surface.hpp`.
2. *LVGL 9.6 API*: flag functions deprecated (`lv_obj_set_hidden`, `lv_obj_is_hidden`, `lv_obj_set_scrollable`, `lv_obj_set_clickable`), style getters take `lv_part_t`.
3. *UBSan in LVGL's NEON blend* on aarch64 hosts (Docker on Apple silicon): `0xFF << 24` on `int` in `lv_draw_sw_blend_neon_to_rgb888.c:1266`. Third-party, harmless on the targets (ARMv7 build uses its own path; x86 has no NEON). Suppressed for that file only (`tests/ubsan.supp`); candidate upstream report to LVGL.
4. *Static initialisation*: `extern const float` limits would have made the signal table dynamically initialised; made `constexpr`. Objects with constructors in `main` moved to the heap (no guarded statics in the module runtime). `check-static-init` OK.
5. *Template attribution*: the template's notice header named the project "NBTFoundry nbt-health-studio" with NBTFoundry's source URL; corrected to this project with credit for adapted parts; NBTFoundry logos removed.
6. *UI legibility*: BMW theme accent is red; data lines, arcs and DEMO moved to neutral blue/violet; tile headers show a quality dot instead of a word when live; schematic labels shortened (all languages).

**Evidence (0.1.0).** `docs/evidence/test-desktop-0.1.0.log` (260 core checks; 16 tests OK), `test-asan-0.1.0.log` (8 launches OK under ASan/UBSan), `check-module-0.1.0.txt` (both modules valid, ABI 1.1), `nbt-verify-0.1.0.txt` (both packages verified, policies, SHA-256). Not done: QNX VM (no SDP), car.

## 2026-12-24: 0.2.0 (profiles, coverage, battery, diesel aftertreatment, history)

**Vehicle facts corrected.** Source: the owner's ISTA+ 4.39.20 control-unit tree photograph of 2026-02-06 (private; partial VIN visible, so it stays out of the repository). It shows `5'/F11/Sports Wagon/-/N57,-/AUTO/ECE/LL/2013/11` and, among others, the control units DDE, EGS, GWS, EMF, VTG, DSC, SZL, ICM, VDM, EDCSVL/SVR/SHL/SHR, ACSM, **SCR**, EKPS, SVT, KOMBI, HU-H, TCB, ZGM, CAS, FRM, JBE, IHKA, EHC, SMFA, TRSVC, CON, TBX, PDC, FLA, HKL, STML, LHML (STMR and LHM_R not responding; 6 fault memory entries, in IHKA, FRM, JBE and HU-H, at that moment). The owner reports that ISTA read SCR faults (level signal, heating circuit, pressure) in earlier sessions; no such session record was found as a file on this machine, so those details are recorded as the owner's report, not as tool evidence. Consequence: 0.1.0's "AdBlue/SCR not expected (EU5)" was an unfounded inference from the production date and is withdrawn ([compatibility](compatibility.md), [ADR 0008](adr/0008-vehicle-profiles-and-capability-discovery.md)).

**Decisions.** Vehicle profiles as data with evidence; discovery never concludes "not fitted"; unknown unit addresses (SCR) are never guessed (ADR 0008). Coverage-aware health and a status per system; "All monitored systems OK" replaced by coverage-stating verdicts (ADR 0009). AdBlue level through standard PIDs 85/9B decodes only the byte whose formula the public PID table gives (checked 2026-12-24); other SCR values need definition files. Regenerations: DDE flag > DDE counter reset > temperature heuristic, each labelled. Charge state from the battery sensor's current when there is one, else estimated from the voltage with generic bands.

**UI.** Overview: a coverage banner (ring, "10/12", verdict, legend) over a 4 × 3 grid whose tiles separate checked (filled), partly checked (hollow ring), not monitored (hollow square), no data and stale, with a coverage bar each. New views Battery & charging and Diesel aftertreatment (DPF load gauge, regeneration history, AdBlue tank). Systems is a flow-lane schematic (air → engine → exhaust → DPF → SCR; fuel, cooling, battery, oil, gearbox → chassis) with status stripes; partial systems are never drawn green. Tacho ticks and a red zone; a regeneration badge while driving; guidance limits on bars and as dashed lines on charts; a 5-minute trend. Short names for values whose full names were cut. Three tiers (Essential, Advanced, Expert) in the header.

**Issues found and fixed.**
1. Overview and Systems labels truncated (shots 0.1.0 and the first 0.2.0 shots): layout rebuilt, short names added; checked in all 50 pictures (en, zh).
2. Setting choices are at most 12 characters (`PolicyTest`): `demo-standard` renamed `demo-std`.
3. `-Wformat-truncation` only at `-O1` (the ASan build) in the phone page: format into a larger buffer, cut at a UTF-8 boundary for the companion's 120 bytes.
4. The "standard" demo first showed SCR as "No data": the demo did not say what an EU car's support bitmap says (no PID 85/9B); it now marks them unsupported, so SCR shows "Not monitored" as on the real car.
5. `HealthInput` grew two fields: every aggregate initialisation updated (`-Wmissing-field-initializers` under `-Werror`).

**Evidence (0.2.0).** `docs/evidence/test-desktop-0.2.0.log` (core checks; 17 tests OK), `test-asan-0.2.0.log` (launches under ASan/UBSan; no static constructors), `check-module-0.2.0.txt` (both modules valid, ABI 1.1), `nbt-verify-0.2.0.txt` (both packages verified; 0.1.0 packages kept and their hashes unchanged). Not done: QNX VM (no licensed SDP on this machine; not obtained), car (owner: car not ready for testing; no driving test, no head-unit flashing).

## 2026-12-24: 0.3.0 (first public pre-release)

**Resumed** after the previous session stopped (usage limit) while preparing 0.2.0's release record. State found: `ccc0c8d` committed; the 0.2.0 packages rebuilt from it (`strings` on both modules: `0.2.0 (ccc0c8d)`), their `nbt-verify` output and release notes not committed. Committed as the 0.2.0 record (`bc17fdc`); tags `v0.1.0` (`47ed7e7`) and `v0.2.0` (`ccc0c8d`) added on the commits the packages were built from.

**Upstream check.** NBTFoundry published `simulator` (MPL-2.0): a clean-room NBT / NBT EVO / EntryNav2 simulator that runs NBT Manager and applications unmodified. It needs a licensed QNX SDP 6.5 SP1, x86-64 Linux, and the owner's firmware or PSdZData: none are on this machine (arm64 macOS, no SDP), so V stays "not run" (docs/compatibility.md). `community-apps` defines the catalog entry (`apps/<id>.json`, `"x86": true`); prepared in docs/community-submission.md. The pinned SDK (`cf21a82`) and manager (`c5be18a`) were kept: newer commits are not verified here and the release must match its evidence.

**Car data for maintenance.** NBT Manager's `car-data-properties.tsv` (manager `c5be18a`) lists no Condition Based Service property; BMW's service data is therefore not readable by an application through car data, and no UDS identifier for it is public. Decision: maintenance stays the owner's marks (oil by odometer, brake fluid by date with generic two-year guidance), labelled on the car and the phone as not BMW's service data.

**HMI pass (findings from the 0.2.0 pictures and the first demo recording).**
1. Gear and speed overlapped the tacho's ends and ticks; the regeneration badge overlapped a tick. Tacho 164 units, ring 8, gear/speed below the arc, digits with −2 letter spacing (four digits clear of the ring).
2. The particulate-filter figure overlapped its dial: dial 128 units, figure on the baseline.
3. Cut texts: battery-sensor note (3 lines for 4), "Health Unavailable" (now the small font), "interrupted · by temper…" (evidence now "estimated"), "1 entries" (neutral form in every language), the voltage-band note (shorter, five languages).
4. The tier was faint text after the title: now an outlined pill; the overview legend is packed after its text.
5. The demo's alternator square wave (6 s in 30 s) did not look like BMW's intelligent alternator control: 50 s low phases in 150 s.
6. The shot tool's clock was a year off from its own trips (2025 vs 2026), which made the brake-fluid date wrong in the pictures: set to the demo's day.

**Demo videos.** `tools/record_demo.py` runs the real desktop app under Xvfb with the controller socket, as the launch tests do. The dev image could not be rebuilt with ffmpeg (the host's internal disk had 319 MiB free; Docker's export failed with "no space left on device"), so the recorder also captures xwd pictures in the image, and the host's ffmpeg encodes them with each picture's real duration (`tools/dev.sh demo`). `NBT_HS_DEMO_AT` (desktop only) starts the simulated drive at 398 s so the motorway regeneration is in the video.

**Release workflow.** `.github/workflows/release.yml` ran on every `v*` tag and calls NBT Manager's signing workflow, which needs `APPS_SIGNING_KEY`; this repository has none, so a tag push would fail or race the manual release. It is now started by hand; 0.3.0 is built, signed with the developer key and verified locally.

**Evidence (0.3.0).** `docs/evidence/test-desktop-0.3.0.log` (429 core checks; 17 tests OK), `test-asan-0.3.0.log` (9 launches under ASan/UBSan; no static constructors), `check-module-0.3.0.txt`, `nbt-verify-0.3.0.txt`. Not done: V (above), C (owner: car not ready; no driving test, no flashing).

**Release (0.3.0).** Built from tag `v0.3.0` (`24af7d2`, clean tree); evidence re-run on that tree; pictures regenerated there are byte-identical to the committed ones; videos re-recorded from it. Packages signed with the developer key (`~/.nbt`, outside the repository); the public half matches `release/developer-public.pem`. Privacy sweep over the whole history (`git log -p --all`): no VIN pattern, private key, token, home path, coordinates or workshop-tool file; the only e-mail addresses are third-party notices and the commit identity.

**Found while releasing.** The committed 0.2.0 desktop log (`test-desktop-0.2.0.log`) shows 408 core checks while the 0.2.0 notes say 424; `make unit` on `ccc0c8d` gives 424, so the notes are right and the log was captured before the last checks were added. 0.3.0's logs are taken from the tagged tree to avoid that.

**Published (2026-12-24 17:09 UTC).** Repository created: `yuanweize/nbt-health-studio` (none existed under the account before; checked with `gh repo view` and the account's repository list). `main` and tags `v0.1.0`, `v0.2.0`, `v0.3.0` pushed. GitHub Actions did not start any job: "The job was not started because your account is locked due to a billing issue" (runs 51631479513, 51631488513 and the following). Tag pushes of `v0.1.0`/`v0.2.0` started those commits' old tag-triggered release workflow; it did not run either, and no release came from it. The CI badge was removed from the READMEs until the workflow can run; the verification of record is the local evidence above.

**Newest NBT Manager (2026-12-24, after publishing).** Built `nbt-verify` from manager `origin/main` `4dd84ea` (past 0.55.2; 24 commits after the pin) in the dev image; both released packages (downloaded back from the release) verify with exit 0. Among the upstream changes, `0d7cd85` (in 0.55.0) "Older application versions from the phone reach the car's review": before it, the phone upload of an older version was refused as "not newer than the installed". The rollback instructions said "accepts any sequence, older ones included", which holds only from 0.55.0; corrected in the READMEs, the user guide, the 0.3.0 notes and the release pages (with an older manager: remove first, then install 0.2.0).

**Concurrent work.** Another session (same account) pushed docs (locale quick guides, the video player, the catalog submission: NBTFoundry/community-apps#32) and a UI change (`24942e3`) after the release. This entry only changes documents; `v0.3.0` and its assets are unchanged.

**0.4.0 convergence (2026-12-24).** Compared all 30 tracked local edits with the published main tree: the diagnostics, persistence, catalog, translations and generated fonts match. The only remaining changed source was the earlier fixed 4,500-rpm red zone and fewer scale labels; retained the calibrated full scale and health-based warnings from v0.4.0, since the vehicle-specific redline is not established. Preserved the original edits in local Git history, fast-forwarded the primary checkout to main and verified both 0.4.0 package hashes, along with historical checksums. Unified rollback guidance across all 11 documentation languages. No release binary or tag changes; vehicle testing remains outstanding.

**Next maintenance candidate (2026-12-24).** Bounded the three local summary CSV files requested in the upstream community review: latest 256 complete validated rows per file, reverse block reads with a 1 MiB budget, atomic local replacement on migration or append. Synthetic legacy tests cover chronological retention, missing clock, CRLF, malformed enums, overflow, oversized lines and torn final writes, repeated open, active session and preservation when the scan budget prevents safe compaction. No release tag or existing v0.4.0 package change.

**0.4.1 developer pre-release gate.** Final tag source 76ec2a2 includes the small companion buffer-size build-warning correction. Exact tagged source passed 485 core, 19 integrated and 11 sanitizer launch tests, static-init checks and both ABI/package verifications. No new vehicle privileges or actual car validation; see [release evidence](evidence/release-0.4.1.md). Developer sequence 5 remains independent of community sequence 4001.

## 2026-12-25: SDK 0.27.0 localization + modern flat HMI, candidate 0.5.0

Upstream locale request #6 now has official SDK 0.27.0 and Manager 0.56.0 beta support for cs/pl/pt/ru/ko/zh-TW. Integrated all six complete runtime catalogs, keeping the previous seven and official Manager language/fallback. Generated exact KR/TC assets, caught and fixed caption clipping of gear values via actual 13-language rendering; flat header and telemetry panels, warning/focus differentiation and narrower data bars preserve the information hierarchy. Existing core/car and package policy unchanged. All 485 core, 20 integration and 12 ASan/UBSan launch tests passed; both target ABI checks passed and 44 PNGs reproducible byte-for-byte. [Evidence](evidence/sdk-0.27.0-0.5.0-candidate.md). This is an unsigned, unpublished candidate; no QNX VM, physical car or paired phone acceptance.


**Community release 0.4.1 (2026-12-25).** [PR #33](https://github.com/NBTFoundry/community-apps/pull/33) merged and the [community-signed beta](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) was published at 10:02:51 UTC. The [maintainer](https://github.com/NBTFoundry/community-apps/pull/33#issuecomment-8063228804) confirmed simulator install, start, picture and close on NBT, NBT EVO and EntryNav2. Catalog pins source 76ec2a230ef9e70316ca01ccfb4658302e610089, SDK cf21a8296fe56789dfb3f09edf78542f97d35039. Downloaded the official x86 asset and SHA256SUMS to a separate ignored local folder; digest matched 55c5a2522ee07af262fdd4c31035fdb70e5bea51096c8430754e94f1b6fe9f9d (1,497,729 bytes). Package manifest: v0.4.1, sequence 4001, qnx6.5-x86, unchanged read/codes scope. No car interaction; v0.5.0 remains an unsigned candidate. Historical test logs and published tags untouched.

**Local candidate workspace reconciliation.** The primary checkout source was already the same v0.5.0 main, but its ignored SDK/Manager dependency trees were at older commits. Both were clean; synchronized them to exactly 31935a93d7effbf64eeba9137365cddc5d7aaf60 and 007fa1816f5b712e7b9f2b904bf46543ffafe707 by fetching existing verified local objects. Submodule status matched, all 13 catalogs (399 keys each) and notice check passed. Checked the separate candidate workspace ARMv7 and x86 payload hashes against the existing candidate report: both identical. No new binary rebuild, signed package, tag, upstream PR or vehicle test. Current docs and agent handoff only.
