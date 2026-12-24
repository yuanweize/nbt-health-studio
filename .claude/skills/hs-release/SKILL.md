---
name: hs-release
description: Cut a NBT Health Studio release — gates, evidence, both signed packages, checksums, honest release notes. Use when preparing a version, a tag or packages to install.
---

# Release Health Studio

1. Bump `APP_VERSION` (Makefile default or `APP_VERSION=` on the command line) and a higher `APP_SEQ`.
2. `tools/dev.sh test` and `tools/dev.sh asan`; copy `build/linux/test.log` and `asan.log` to `docs/evidence/test-*-<v>.log`.
3. `tools/dev.sh modules`; save the two `valid NBT module` lines as `docs/evidence/check-module-<v>.txt`.
4. `tools/dev.sh package ~/.nbt/<key>.pem`; `tools/dev.sh verify > docs/evidence/nbt-verify-<v>.txt`; append `dist/SHA256SUMS`.
5. `make notice-check`; `python3 tools/gen_catalog.py --check`; texts check is in `make test`.
6. Write `docs/release-notes/<v>.md` with a levels table (D/B/V/C) — only what was done — and the checksums. Update CHANGELOG.
7. Privacy sweep: `git grep -nI -E "BEGIN (RSA |)PRIVATE KEY|VIN[: =]"` must show nothing but documentation of the rule.
8. Commit, tag `v<v>` only when the owner asks; never push without the owner's decision.
9. Publishing (owner's decision): follow the SOP in `docs/release.md` (tag the build commit, evidence commit after, `tools/dev.sh demo`, `gh release create --prerelease` with both packages, SHA256SUMS, developer-public.pem and the demo videos; re-download and check the digests). Every release stays a pre-release until a car report exists (`docs/car-validation.md`).
