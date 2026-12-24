# HMI refresh — desktop simulator preview

The current release is v0.3.0. This separate development preview is rendered by the actual NBTFoundry SDK application on the desktop, using simulated data. It is not a new signed release, real vehicle test, or certification.

## Speed-first Essential view

| Released v0.3.0 | Development preview |
|---|---|
| ![Original Essential](../screens/en/essential-motorway.png) | ![Updated Essential](../screens/hmi-preview/en/essential-motorway.png) |
| ![Original Overview](../screens/en/overview.png) | ![Updated Overview](../screens/hmi-preview/en/overview.png) |

Speed is primary; actual RPM and gear remain visible. The circular scale explicitly represents engine RPM (x1000), not speed. Critical/warning states use distinct borders and colors, while unavailable or stale data retain their explicit quality labels. The existing read-only policy and parked/moving view gates remain intact.

## Representative simulator states

| English | 简体中文 | Deutsch |
|---|---|---|
| [Regeneration](../screens/hmi-preview/en/essential-regen.png) | [再生](../screens/hmi-preview/zh/essential-regen.png) | [Regeneration](../screens/hmi-preview/de/essential-regen.png) |
| [Stale data](../screens/hmi-preview/en/essential-stale.png) | [过期数据](../screens/hmi-preview/zh/essential-stale.png) | [Veraltete Daten](../screens/hmi-preview/de/essential-stale.png) |
| [Warning](../screens/hmi-preview/en/overview-warning.png) | [警告](../screens/hmi-preview/zh/overview-warning.png) | [Warnung](../screens/hmi-preview/de/overview-warning.png) |
| [No data](../screens/hmi-preview/en/overview-nodata.png) | [无数据](../screens/hmi-preview/zh/overview-nodata.png) | [Keine Daten](../screens/hmi-preview/de/overview-nodata.png) |
| [Moving view locked](../screens/hmi-preview/en/locked-while-moving.png) | [行驶锁定](../screens/hmi-preview/zh/locked-while-moving.png) | [Während der Fahrt gesperrt](../screens/hmi-preview/de/locked-while-moving.png) |

## Verification

- Host build successful using the existing SDK development container.
- 429 core checks, 0 failures; 17 integration/launch/policy tests passed.
- Original NBT CPU frame path exercised; 72 simulator frames generated across English, Simplified Chinese and German.
- No-car-data, stale-data, read-only diagnostics and no writing services tests passed.
- No QNX VM or physical vehicle test; no signed package generated for this preview.
