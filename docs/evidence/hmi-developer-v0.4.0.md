# HMI and passenger developer diagnostics

All screenshots are produced by actual SDK desktop rendering with simulated vehicles. No QNX VM or physical vehicle test.

| State | English | 中文 |
| --- | --- | --- |
| Speed-first motorway | [EN](../screens/v0.4.0/en/essential-motorway.png) | [ZH](../screens/v0.4.0/zh/essential-motorway.png) |
| Optional developer mode | [EN](../screens/v0.4.0/en/developer-opt-in.png) | [ZH](../screens/v0.4.0/zh/developer-opt-in.png) |
| Stale | [EN](../screens/v0.4.0/en/essential-stale.png) | [ZH](../screens/v0.4.0/zh/essential-stale.png) |
| Moving lock | [EN](../screens/v0.4.0/en/locked-while-moving.png) | [ZH](../screens/v0.4.0/zh/locked-while-moving.png) |

[Night display](../screens/v0.4.0/night-en/essential-motorway.png) · [Previous HMI comparison](hmi-refresh-preview.md)

Host: 435 core checks, 0 failures; 18 integration/launch/policy tests passed. Additional expanded Companion protocol test passed, including explicit consent, dismissal, restart persistence, category browsing, read-only passenger visibility while moving and rejection of preference changes while moving. SDK text and glyph checks pass. 100 screenshots across English, Chinese, German and night English. Existing read-only permission manifest unchanged.
