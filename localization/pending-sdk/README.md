# Pending SDK locales

These are complete, human-reviewable draft Health Studio catalogs for Czech (`cs`), Portuguese (`pt`, European Portuguese wording), Korean (`ko`), and Polish (`pl`). They track the 399 app-text keys of `text/en.txt` at commit `95cb03a`. They are deliberately outside the active `text/` directory and **are not available as runtime UI languages**. This patch changes neither application code nor generated C++/fonts, package permissions, SDK pin, build inputs, or community package.

The [NBTFoundry SDK locale request #6](https://github.com/NBTFoundry/sdk/issues/6) records the maintainer's plan to add these four locales, preserve existing language IDs, and fall back to English. Health Studio follows the Manager's language, not an independent selector. Do not copy these catalogs into the active build until the upstream SDK officially supports them.

## Validation

Run `python3 localization/pending-sdk/validate.py` from the repository. It validates ordered English key parity, matching max directives, placeholder multisets, valid UTF-8, no control characters, and the same **UTF-8 byte** (not character) limits used by the current SDK. Identical words are reviewed separately; product names, acronyms, units and genuinely shared terms are intentionally retained. The validator will fail if the English catalog changes without corresponding updates.

These drafts were prepared without external translation services or paid APIs. No native-speaker review, UI layout or glyph validation has yet been performed. Safety-related language (read-only diagnostics, parked head-unit details, and passenger diagnostics consent), fault terminology and short strings should receive particular human review.

## Integration checklist when the SDK ships

1. Confirm upstream language enum/order, manager fallback behavior and the supported catalog generator/font workflows; pin the official SDK release.
2. Reconcile all keys against the latest English source and secure native-speaker review of the translations. Move approved files to the SDK's supported input paths only when the generator supports them.
3. Check Czech, Polish, and Portuguese diacritics and all Korean Hangul glyphs against actual upstream font support; use the supported licensed fonts and regenerate with official tooling. Do not claim font coverage based on this structural validator.
4. Exercise actual rendering in both desktop/simulator targets, including the 1280x480 head unit, translated passenger phone view, diagnostic consent, warning severity and long labels, and ensure the Manager follows the same selection. Test missing-language fallback with the updated SDK.
5. Verify existing seven locales, full build, module permissions/ABI and real installation compatibility, then update README and release metadata to describe only the tested UI locales. Keep existing published releases intact.
