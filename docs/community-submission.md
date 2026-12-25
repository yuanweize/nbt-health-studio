<!-- SPDX-License-Identifier: MPL-2.0 -->
# NBTFoundry community catalog: submission notes

NBTFoundry builds community applications from their source, signs them with its apps key and lists them (`NBTFoundry/community-apps`, pull request). Health Studio is an independent project: it is not NBTFoundry's, and an entry there does not make it so. **Current status (0.4.1): [PR #33 merged](https://github.com/NBTFoundry/community-apps/pull/33); [signed Beta published](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1).** [Maintainer simulator confirmation](https://github.com/NBTFoundry/community-apps/pull/33#issuecomment-8063228804) covers install, start, rendering and close on all three targets (NBT, NBT EVO, EntryNav2). No car report yet. The repository is public ([yuanweize/nbt-health-studio](https://github.com/yuanweize/nbt-health-studio)) with a tagged pre-release; still missing is a car report (below). The owner authorized submitting for review before real-car validation, with that limitation explicitly stated in the PR.

## Checklist
- [x] Public repository, MPL-2.0, tag `v0.4.1`, `release/sdk.ref` a full commit (`cf21a82…`, on NBTFoundry/sdk main).
- [x] Builds on a plain runner: `make -j"$(nproc)" module`, and with `QNX_CPU=x86` the NBT build at the same payload path, as their x86 rule does after `git clean` (no QNX SDP, no private files; this repository's CI `head-unit` job).
- [x] `release/package.args`: id `healthstudio`, `--compat nbt_6.5_armv7`, bridge 1.26, read-only diag policy, 13 car-data names, manifest < 2048 bytes (enforced by `package.py`).
- [x] Icon 256 × 256 RGBA (`release/icon.png`, own artwork drawn by `tools/make_icon.py`, MPL-2.0).
- [x] Notices: `legal/NOTICE.txt` (`make notice-check`); licence line in package properties.
- [ ] Car report: at least one car per supported unit, with the software build, posted in the compatibility thread.
- [x] Description texts honest about levels (no car claim without evidence).
- [x] Their entry check and source scan on `v0.3.0` (run locally): entry accepted; **0 Fail**, 6 Warn, each explained in [evidence/community-scan-0.3.0.md](evidence/community-scan-0.3.0.md).
- [x] Screenshots from the application's own drawing, all marked DEMO (`docs/screens/{en,zh}`, 25 each).
- [x] Settings within the manager's limits (12 settings, ≤ 6 choices, choices ≤ 12 characters; PolicyTest).
- [x] Policy unchanged since 0.1.0 (read + codes on the same seven units): no new permission to explain.
- [ ] Remove the profile named after one owner's car (`f11-n57-scr`) or keep it as a documented example? It holds no personal data (no VIN, no dates of the owner's life beyond the tool session); decide before submitting.

## Entry: `apps/healthstudio.json` (pull request to NBTFoundry/community-apps)

Format as of 2026-12-24 (re-check their README before submitting). Current catalog entry, checked 2026-12-25:

```json
{
  "repository": "yuanweize/nbt-health-studio",
  "commit": "76ec2a230ef9e70316ca01ccfb4658302e610089",
  "version": "0.4.1",
  "sdk": "cf21a8296fe56789dfb3f09edf78542f97d35039",
  "build": "make -j\"$(nproc)\" module",
  "payload": "build/nbt-healthstudio.so",
  "x86": true,
  "name": "Health Studio",
  "summary": "Vehicle health, trends and read-only passenger diagnostics. Head-unit details only parked.",
  "license": "MPL-2.0",
  "category": "tool"
}
```

- Their check scans the source for direct access to the car: Health Studio has none (no sockets, no processes; car access only through `Diag`, `CarData`, `Companion`, `files`).
- Every capability needs a reason: `car-data` (13 names: health values; no VIN, no position), `diag` read + codes (standard engine values, fault memory; no clear), `files` (definition CSVs), `companion` (phone page), `status`, `live-settings`.
- `release/notes/<version>.md` (owner-facing, short) tops the release page; 0.4.1 release note is in place.
- Their release is signed with NBTFoundry's apps key, so owners need no developer key; this repository's own releases stay signed with the developer key (`release/developer-public.pem`).
- A new version is a pull request that changes `commit` and raises `version`.
