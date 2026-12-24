<!-- SPDX-License-Identifier: MPL-2.0 -->
# NBTFoundry community catalog: submission notes

NBTFoundry builds community applications from their source, signs them with its apps key and lists them (`NBTFoundry/community-apps`, pull request). Prepare after first car evidence.

## Checklist
- [ ] Public repository, MPL-2.0, tag `vX.Y.Z`, `release/sdk.ref` a full commit.
- [ ] Builds on a plain runner: `make -j"$(nproc)" module` and `make -j"$(nproc)" module QNX_CPU=x86 BUILD_DIR=build/x86` (no QNX SDP, no private files).
- [ ] `release/package.args`: id `healthstudio`, `--compat nbt_6.5_armv7`, bridge 1.26, read-only diag policy, 13 car-data names, manifest < 2048 bytes (enforced by `package.py`).
- [ ] Icon 256 × 256 RGBA (`release/icon.png`, own artwork, `tools/make_icon.py`).
- [ ] Notices: `legal/NOTICE.txt`; licence line in package properties.
- [ ] Car report: at least one car per supported unit, with the software build, posted in the compatibility thread.
- [ ] Description texts honest about levels (no car claim without evidence).

## Entry: `apps/healthstudio.json` (pull request to NBTFoundry/community-apps)

Format as of 2026-12-24 (re-check their README before submitting):

```json
{
  "repository": "<owner>/nbt-health-studio",
  "commit": "<40-digit commit of the tag>",
  "version": "0.2.0",
  "sdk": "<release/sdk.ref, a commit on NBTFoundry/sdk main>",
  "build": "make -j\"$(nproc)\" module",
  "payload": "build/nbt-healthstudio.so",
  "x86": true,
  "name": "Health Studio",
  "summary": "Vehicle health, live data, trends and fault memory. Read only; details only parked.",
  "license": "MPL-2.0",
  "category": "tool"
}
```

- Their check scans the source for direct access to the car: Health Studio has none (no sockets, no processes; car access only through `Diag`, `CarData`, `Companion`, `files`).
- Every capability needs a reason: `car-data` (13 names: health values; no VIN, no position), `diag` read + codes (standard engine values, fault memory; no clear), `files` (definition CSVs), `companion` (phone page), `status`, `live-settings`.
- `release/notes/<version>.md` (owner-facing, short) tops the release page; 0.1.0's is in place.
- A new version is a pull request that changes `commit` and raises `version`.
