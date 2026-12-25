<!-- SPDX-License-Identifier: MPL-2.0 -->
# Release

## Gates (all must hold)
1. `tools/dev.sh test` and `tools/dev.sh asan` pass; evidence copied to `docs/evidence/` for the version.
2. `tools/dev.sh modules`: both `check_module.py` OK.
3. `tools/dev.sh package <key>` and `tools/dev.sh verify` OK; `dist/SHA256SUMS` recorded in the release notes.
4. `legal/NOTICE.txt` current (`make notice-check`), data catalog current, texts current.
5. CHANGELOG and `release/notes/<v>.md` say exactly what was verified at which level (D/B/V/C). Never claim a car level that was not done.
6. No private data: `git grep -nI -E "VIN|BEGIN (RSA |)PRIVATE KEY"` shows nothing unexpected.

## Versioning
SemVer. `APP_VERSION` (Makefile) and `APP_SEQ` (`tools/dev.sh`, strictly increasing: 0.1.0 = 1, 0.2.0 = 2, 0.3.0 = 3, 0.4.0 = 4, 0.4.1 = 5, candidate 0.5.0 = 6). While nothing has run in a car, every release is a GitHub **pre-release**.

## Signing
- Development: your own RSA-3072 key, outside the repository (e.g. `~/.nbt/healthstudio-dev-key.pem`, mode 600). Its public half is `release/developer-public.pem`; owners add it once in NBT Manager (Developer keys). Developer sequence 5 (0.4.1) or 6 (unreleased 0.5.0) is not an upgrade to community 0.4.1 (sequence 4001, following 4000); community signing and sequence calculation are independent. Do not uninstall to switch signing channels just to upgrade.
- CI: `.github/workflows/release.yml` (started by hand on a tag) calls NBT Manager's `app-release.yml` (pinned commit), which builds both packages on a plain runner and signs with the `APPS_SIGNING_KEY` secret of the `release` environment (NBTFoundry's apps key only through the community catalog; or your own key with `public-key:`). Not used for 0.x: the repository holds no key.

## SOP (as done for 0.3.0)
1. Code and documents committed; `git status` clean (the module's version string comes from `git describe`: a dirty tree says so).
2. Tag the commit the packages are built from: `git tag -a vX.Y.Z -m …`.
3. `tools/dev.sh test`, `tools/dev.sh asan` → `docs/evidence/test-desktop-X.Y.Z.log`, `test-asan-X.Y.Z.log`.
4. `tools/dev.sh modules` → `check-module-X.Y.Z.txt`; `strings build/nbt-healthstudio.so | grep "X.Y.Z ("` names the tagged commit.
5. `tools/dev.sh package ~/.nbt/healthstudio-dev-key.pem`; `tools/dev.sh verify` → `nbt-verify-X.Y.Z.txt`; `dist/SHA256SUMS` lists every kept version.
6. `tools/dev.sh demo` → `dist/healthstudio-X.Y.Z-demo-{en,zh}.mp4`; `tools/dev.sh shots` → `docs/screens`.
7. Privacy sweep (gate 6) on the whole history: `git log -p | grep -nE "WBA[A-Z0-9]{14}|BEGIN (RSA |)PRIVATE KEY"`, no file from `~/.nbt`, no workshop-tool photo or log.
8. Commit the evidence ("Release evidence X.Y.Z"), push `main` and the tag, wait for CI to pass.
9. `gh release create vX.Y.Z --prerelease --notes-file …` with both packages, `SHA256SUMS`, `developer-public.pem` and the demo videos; download them again and check `shasum -a 256 -c`.

## Publishing
Repository ([yuanweize/nbt-health-studio](https://github.com/yuanweize/nbt-health-studio)), then a tagged pre-release, then optionally the community catalog ([community-submission.md](community-submission.md)).
