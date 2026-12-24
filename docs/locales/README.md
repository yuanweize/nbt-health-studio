<!-- SPDX-License-Identifier: MPL-2.0 -->
# Language coverage

Full documentation: [English](../../README.md), [简体中文](../../README.zh-CN.md).

| Language | Application UI | Documentation |
| --- | --- | --- |
| English `en` | SDK-supported; maintained | Full README |
| Simplified Chinese `zh` | SDK-supported; maintained | Full README |
| German `de` | SDK-supported; native review welcome | [Quick guide](de.md) |
| French `fr` | SDK-supported; native review welcome | [Quick guide](fr.md) |
| Italian `it` | SDK-supported; native review welcome | [Quick guide](it.md) |
| Spanish `es` | SDK-supported; native review welcome | [Quick guide](es.md) |
| Japanese `ja` | SDK-supported; native review welcome | [Quick guide](ja.md) |
| Czech `cs` | Not supported by the current SDK | [Quick guide](cs.md) |
| Portuguese `pt` | Not supported by the current SDK | [Quick guide](pt.md) |
| Korean `ko` | Not supported by the current SDK | [Quick guide](ko.md) |
| Polish `pl` | Not supported by the current SDK | [Quick guide](pl.md) |

As of v0.3.0 all seven supported catalogs contain the same 393 text IDs. This is coverage, not a claim that every translation has been checked by a native speaker or on a real head unit. English and Simplified Chinese remain the maintained references.

## Extending application languages

Upstream request: [NBTFoundry/sdk #6 — locale support and fallback](https://github.com/NBTFoundry/sdk/issues/6) (open; not implemented).

The pinned [SDK language enum](https://github.com/NBTFoundry/sdk/blob/cf21a8296fe56789dfb3f09edf78542f97d35039/include/nbt/ui/text.hpp) has exactly seven languages, and unknown codes fall back to English. Its [catalog generator](https://github.com/NBTFoundry/sdk/blob/cf21a8296fe56789dfb3f09edf78542f97d35039/tools/ui_text.py) uses the same fixed list. The [UI documentation](https://github.com/NBTFoundry/sdk/blob/cf21a8296fe56789dfb3f09edf78542f97d35039/docs/ui.md#texts) explains that the application follows the Manager's language, including the phone page. No supported app-local locale override is documented. Adding an extra text file would not activate a new language.

To expand UI coverage without a private SDK fork: coordinate the language enum, Manager selection and lifecycle language code, catalog/kit labels, glyph coverage (including Korean), and frontend/phone compatibility with upstream; then pin a supporting public SDK revision, add complete translations, regenerate assets, verify placeholders and limits, render screenshots for each language, and rebuild both target architectures. Until that is available, additional guides remain documentation-only. Please see [CONTRIBUTING](../../CONTRIBUTING.md#translations).
