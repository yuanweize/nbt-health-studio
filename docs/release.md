<!-- SPDX-License-Identifier: MPL-2.0 -->
# Release

## Gates (all must hold)
1. `tools/dev.sh test` and `tools/dev.sh asan` pass; evidence copied to `docs/evidence/` for the version.
2. `tools/dev.sh modules`: both `check_module.py` OK.
3. `tools/dev.sh package <key>` and `tools/dev.sh verify` OK; `dist/SHA256SUMS` recorded in the release notes.
4. `legal/NOTICE.txt` current (`make notice-check`), data catalog current, texts current.
5. CHANGELOG and `docs/release-notes/<v>.md` say exactly what was verified at which level (D/B/V/C). Never claim a car level that was not done.
6. No private data: `git grep -nI -E "VIN|BEGIN (RSA |)PRIVATE KEY"` shows nothing unexpected.

## Versioning
SemVer. `APP_VERSION` and `APP_SEQ` (strictly increasing for the catalog) in the Makefile call; the tag `vX.Y.Z` drives CI.

## Signing
- Development: your own RSA-3072 key, outside the repository (e.g. `~/.nbt/healthstudio-dev-key.pem`, mode 600). Its public half is `release/developer-public.pem`; owners add it once in NBT Manager (Developer keys).
- CI: `.github/workflows/release.yml` calls NBT Manager's `app-release.yml` (pinned commit), which builds both packages on a plain runner and signs with the `APPS_SIGNING_KEY` secret of the `release` environment (NBTFoundry's apps key only through the community catalog; or your own key with `public-key:`).

## Publishing
Repository first (public only when the owner decides), then a tagged release, then optionally the community catalog ([community-submission.md](community-submission.md)). Before making the repository public: set the real repository URL in `release/package.args` text and README clone line.
