<!-- SPDX-License-Identifier: MPL-2.0 -->
## What and why

## Checks
- [ ] `tools/dev.sh test` and `tools/dev.sh asan` pass (or `make host test test-asan check-static-init` on Linux)
- [ ] `tools/dev.sh modules` builds both modules (`check_module.py` OK)
- [ ] Texts changed: all seven catalogs updated, `make text` run, `src/text.*` and `src/fonts` committed
- [ ] New data: documented in `docs/data-catalog.md` with its source and verification level
- [ ] Read only: no new UDS service beyond `22`, `01`, `03`, `07`, `19`; no change to `--bridge-diag` classes
- [ ] No VIN, keys, personal data or real car logs in the change
- [ ] `CHANGELOG.md` updated
