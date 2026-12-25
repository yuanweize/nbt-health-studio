# Language coverage

Published v0.4.x supports seven UI languages. The **unreleased v0.5.0 candidate** uses [official SDK 0.27.0](https://github.com/NBTFoundry/sdk/releases/tag/v0.27.0) and [Manager 0.56.0 beta](https://github.com/NBTFoundry/manager/releases/tag/v0.56.0) with all thirteen 399-key application catalogs. Six newer locales require Manager 0.56.0+; Manager selects the language for the head-unit UI and the app's Companion page, and unknown codes fall back to English.

| Language | v0.4.x | v0.5.0 candidate | Guide |
| --- | --- | --- | --- |
| English `en` | Yes | Yes | [README](../../README.md) |
| Simplified Chinese `zh` | Yes | Yes | [README](../../README.zh-CN.md) |
| German `de` | Yes | Yes | [Guide](de.md) |
| French `fr` | Yes | Yes | [Guide](fr.md) |
| Italian `it` | Yes | Yes | [Guide](it.md) |
| Spanish `es` | Yes | Yes | [Guide](es.md) |
| Japanese `ja` | Yes | Yes | [Guide](ja.md) |
| Czech `cs` | No | Yes | [Guide](cs.md) |
| Portuguese (Portugal) `pt` | No | Yes | [Guide](pt.md) |
| Korean `ko` | No | Yes | [Guide](ko.md) |
| Polish `pl` | No | Yes | [Guide](pl.md) |
| Russian `ru` | No | Yes | [Guide](ru.md) |
| Traditional Chinese (Taiwan) `zh-TW` | No | Yes | [Guide](zh-TW.md) |

English and Simplified Chinese remain the maintained references. Other translations welcome native-speaker review, including automotive terminology, safety text and short labels.

[Actual desktop rendering evidence — all 13 languages](../screens/v0.5.0-candidate/README.md). [Complete candidate verification](../evidence/sdk-0.27.0-0.5.0-candidate.md).

## Upstream and maintenance

The [upstream locale request](https://github.com/NBTFoundry/sdk/issues/6) resulted in SDK 0.27.0 and Manager 0.56.0 with stable existing language IDs and explicit English fallback; no per-app language override is needed. The SDK [language enum](https://github.com/NBTFoundry/sdk/blob/31935a93d7effbf64eeba9137365cddc5d7aaf60/include/nbt/ui/text.hpp) defines 13 IDs. The [UI documentation](https://github.com/NBTFoundry/sdk/blob/31935a93d7effbf64eeba9137365cddc5d7aaf60/docs/ui.md#texts) explains the catalog and font workflows. The application's generated fonts include separate KR and TC faces; Russian uses the SDK's Latin/Cyrillic face.

Run `python3 tools/validate_locales.py` and `make text` when editing the runtime catalogs. Both source and generated assets are checked in `make test`. This is not a claim of native-speaker review or physical-vehicle acceptance. See [CONTRIBUTING](../../CONTRIBUTING.md#translations).
