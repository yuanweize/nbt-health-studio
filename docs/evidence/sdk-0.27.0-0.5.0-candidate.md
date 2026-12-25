# v0.5.0 candidate: official SDK 0.27.0 and flat HMI

**Unreleased, unsigned candidate.** Source/build commit `995ba3a960e058127fc969cacc447c9163df5020`. SDK [0.27.0](https://github.com/NBTFoundry/sdk/releases/tag/v0.27.0), pin `31935a93d7effbf64eeba9137365cddc5d7aaf60`; Manager [0.56.0 beta](https://github.com/NBTFoundry/manager/releases/tag/v0.56.0), pin `007fa1816f5b712e7b9f2b904bf46543ffafe707`. NBT toolchain 1.6.0. No tag, external PR, signed installation package or physical-vehicle interaction was made.

## Locale coverage and UI

- All 13 actual runtime text files: 399 keys each (5,187 entries including English), identical English key order/directives and placeholder multisets, with valid UTF-8 byte lengths. The six new locales are cs, pl, pt (Portugal), ru, ko and zh-TW (Taiwan).
- SDK's `ui_text.py --all --check` and `make_ui_fonts.py --check` passed. The official generator produced 26 fonts, including distinct Korean and Traditional Chinese faces and 1,632 CJK characters across app/kit inputs. Russian uses SDK Latin/Cyrillic; no private SDK fork. Manager 0.56.0+ selects the six new locale codes.
- Actual launch/Companion protocol test exercises all 13 languages plus unknown-code English fallback. The localized developer-consent prompt and enable label must exactly match each catalog. Consent and driving locks remain in the existing policy.
- 325/325 valid rendered frames (25 scenes per language) at 1280×480, 44 representative PNGs retained. All 44 re-rendered from the clean final build were byte-identical to evidence using `tools/render_locales.py`. [Rendering index and before/after](../screens/v0.5.0-candidate/README.md).
- Visual review of overview, warning, consent and locked views in the six new languages caught long captions hiding numeric gear. The final stacked number/caption layout fixes this; gear quality remains explicit when stale/unknown. Some summary tile descriptions may still ellipsize by design, with parked details available. Flat motorsport-inspired header and telemetry surfaces, thin data strips, warning/focus differentiation; no copied marks or reliance on an unreleased theme.
- All 13 localized README/guide pages now exist, including full Russian and Traditional Chinese guides. New translations are drafts; native-speaker review and physical-head-unit typography/phone UI testing remain pending.

## Verification (2026-12-25)

| Gate | Result |
| --- | --- |
| `tools/dev.sh test` | 485 core checks, 0 failed; all 20 desktop integration, policy, source safety, package/notice tests passed (85.784 s test time). |
| `tools/dev.sh asan` | 485 core checks, 0 failed; all 12 launch tests under ASan/UBSan passed (87.925 s test time); no static constructors in app or SDK objects. |
| `tools/dev.sh modules` | ARMv7 and classic x86 both link with `--no-undefined` and pass official module check (ABI 1.1). |
| Policy scope | `release/package.args`, `src/core`, `src/car` unchanged from canonical base. No new vehicle commands, permissions, history migration or network activity. |

Unsigned target payloads (NOT installation packages) built with version string `0.5.0 (v0.4.1-5-g995ba3a)`:

| Target | SHA-256 |
| --- | --- |
| ARMv7 | `47e14831b42dc25847a1e450f430ff524932cccca690eb76cd270a02c9925c11` |
| x86 | `127c10aa4c69ccbda474c80919e73e94aaf0db3704d00dcd902679eb2fcace7f` |

Desktop simulation does not establish real vehicle diagnostic coverage. No QNX VM or physical-car validation of this candidate; no paired real phone tested. The developer version sequence would be 6; community signing/sequence follows the NBTFoundry workflow independently. The published v0.4.1 release and its community PR are unchanged.
