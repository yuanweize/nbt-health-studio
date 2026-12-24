<!-- SPDX-License-Identifier: MPL-2.0 -->
# Language coverage

Complete localized READMEs are available in eleven languages. The maintained references remain [English](../../README.md) and [简体中文](../../README.zh-CN.md); the other nine translations welcome native-speaker review. All cover the v0.3.0 release features, actual demo and gallery (English or Chinese assets, explicitly labelled), data sources, compatibility, verification, installation, settings, privacy/safety, development, contribution and licensing.

| Language | Application UI | Documentation |
| --- | --- | --- |
| English `en` | SDK-supported; maintained | Full README |
| Simplified Chinese `zh` | SDK-supported; maintained | Full README |
| German `de` | SDK-supported; native review welcome | [Full README](de.md) |
| French `fr` | SDK-supported; native review welcome | [Full README](fr.md) |
| Italian `it` | SDK-supported; native review welcome | [Full README](it.md) |
| Spanish `es` | SDK-supported; native review welcome | [Full README](es.md) |
| Japanese `ja` | SDK-supported; native review welcome | [Full README](ja.md) |
| Czech `cs` | Not supported by the current SDK | [Full README](cs.md) |
| Portuguese `pt` | Not supported by the current SDK | [Full README](pt.md) |
| Korean `ko` | Not supported by the current SDK | [Full README](ko.md) |
| Polish `pl` | Not supported by the current SDK | [Full README](pl.md) |

As of v0.4.0 all seven supported catalogs contain the same 399 text IDs. Each localized README retains the v0.3.0 baseline gallery and adds clearly marked v0.4.0 and v0.4.1 summaries. This is coverage, not a claim that every translation has been checked by a native speaker or on a real head unit. English and Simplified Chinese remain the maintained references.

## Extending application languages

Upstream request: [NBTFoundry/sdk #6 — locale support and fallback](https://github.com/NBTFoundry/sdk/issues/6) (open; upstream has agreed to add the four locales; not yet implemented in the pinned SDK).

The pinned [SDK language enum](https://github.com/NBTFoundry/sdk/blob/cf21a8296fe56789dfb3f09edf78542f97d35039/include/nbt/ui/text.hpp) has exactly seven languages, and unknown codes fall back to English. Its [catalog generator](https://github.com/NBTFoundry/sdk/blob/cf21a8296fe56789dfb3f09edf78542f97d35039/tools/ui_text.py) uses the same fixed list. The [UI documentation](https://github.com/NBTFoundry/sdk/blob/cf21a8296fe56789dfb3f09edf78542f97d35039/docs/ui.md#texts) explains that the application follows the Manager's language, including the phone page. No supported app-local locale override is documented. Adding an extra text file would not activate a new language.

To expand UI coverage without a private SDK fork: coordinate the language enum, Manager selection and lifecycle language code, catalog/kit labels, glyph coverage (including Korean), and frontend/phone compatibility with upstream; then pin a supporting public SDK revision, add complete translations, regenerate assets, verify placeholders and limits, render screenshots for each language, and rebuild both target architectures. Until that is available, additional READMEs remain documentation-only. Please see [CONTRIBUTING](../../CONTRIBUTING.md#translations).
