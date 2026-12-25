# v0.5.0 locale rendering evidence

Actual SDK desktop renderer at 1280×480, synthetic vehicle data (DEMO). Unreleased candidate; not QNX or physical-car evidence. All 25 scenes rendered in each locale; selected frames retained here. The gear value and caption are stacked independently: long localized labels cannot hide the numeric gear; stale/unknown quality is shown in the lower line. Long diagnostic summaries may still ellipsize in overview tiles; parked details and local reports retain the available context. Native-language review remains pending.

| Locale | Overview | Essential | New-locale safety and warning frames |
| --- | --- | --- | --- |
| en | [Overview](en/overview.png) | [Essential](en/essential-motorway.png) | — |
| fr | [Overview](fr/overview.png) | [Essential](fr/essential-motorway.png) | — |
| de | [Overview](de/overview.png) | [Essential](de/essential-motorway.png) | — |
| it | [Overview](it/overview.png) | [Essential](it/essential-motorway.png) | — |
| es | [Overview](es/overview.png) | [Essential](es/essential-motorway.png) | — |
| zh | [Overview](zh/overview.png) | [Essential](zh/essential-motorway.png) | — |
| ja | [Overview](ja/overview.png) | [Essential](ja/essential-motorway.png) | — |
| cs | [Overview](cs/overview.png) | [Essential](cs/essential-motorway.png) | [developer-opt-in](cs/developer-opt-in.png) · [overview-warning](cs/overview-warning.png) · [locked-while-moving](cs/locked-while-moving.png) |
| pl | [Overview](pl/overview.png) | [Essential](pl/essential-motorway.png) | [developer-opt-in](pl/developer-opt-in.png) · [overview-warning](pl/overview-warning.png) · [locked-while-moving](pl/locked-while-moving.png) |
| pt | [Overview](pt/overview.png) | [Essential](pt/essential-motorway.png) | [developer-opt-in](pt/developer-opt-in.png) · [overview-warning](pt/overview-warning.png) · [locked-while-moving](pt/locked-while-moving.png) |
| ru | [Overview](ru/overview.png) | [Essential](ru/essential-motorway.png) | [developer-opt-in](ru/developer-opt-in.png) · [overview-warning](ru/overview-warning.png) · [locked-while-moving](ru/locked-while-moving.png) |
| ko | [Overview](ko/overview.png) | [Essential](ko/essential-motorway.png) | [developer-opt-in](ko/developer-opt-in.png) · [overview-warning](ko/overview-warning.png) · [locked-while-moving](ko/locked-while-moving.png) |
| zh-TW | [Overview](zh-TW/overview.png) | [Essential](zh-TW/essential-motorway.png) | [developer-opt-in](zh-TW/developer-opt-in.png) · [overview-warning](zh-TW/overview-warning.png) · [locked-while-moving](zh-TW/locked-while-moving.png) |

## Flat HMI polish (actual before / after)

The previous candidate used rounded outlines and gradients on healthy cards. The final candidate uses flatter charcoal panels, a quiet thin coverage strip, simple segmented navigation, and emphasized finding or selection borders. Numerical values, warning colors, language selection, and driving restrictions retain their meanings. No new vehicle commands or permissions; no external theme dependency or copied manufacturer marks.

- [en comparison](before-after-en.png) · [before overview](before-polish/en/overview.png) · [before essential](before-polish/en/essential-motorway.png)
- [ko comparison](before-after-ko.png) · [before overview](before-polish/ko/overview.png) · [before essential](before-polish/ko/essential-motorway.png)
- [ru comparison](before-after-ru.png) · [before overview](before-polish/ru/overview.png) · [before essential](before-polish/ru/essential-motorway.png)

Reproduce with the Linux developer image: `make host BUILD_DIR=build/linux`, then `python3 tools/render_locales.py --shot build/linux/healthstudio-shot --out build/locale-render`.
