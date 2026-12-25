# Staged localization: integration status

The earlier Czech, European Portuguese, Korean and Polish drafts are retained in Git history at commit 2b46054. SDK 0.27.0 officially supports those locales plus Russian and Traditional Chinese (Taiwan). The unreleased v0.5.0 branch moves the four drafts into the canonical [runtime catalogs](../../text/), adds the two new catalogs and generates the SDK-specific fonts. Use the single active source under text/ for ongoing changes; do not copy old drafts back.

Run `python3 tools/validate_locales.py` from the repository. It validates ordered English key parity, matching max directives, placeholder multisets, valid UTF-8, no control characters, and the same **UTF-8 byte** limits used by the SDK. It is not a native-speaker or physical-car acceptance test.

[Language coverage](../../docs/locales/README.md) · [NBTFoundry SDK locale request #6](https://github.com/NBTFoundry/sdk/issues/6) · [SDK v0.27.0](https://github.com/NBTFoundry/sdk/releases/tag/v0.27.0)
