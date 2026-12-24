<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0006: Live views on a Surface, lists as kit Pages

Date: 2026-12-24 · Status: Accepted

## Decision
- Live views are LVGL 9.6 objects of our own on an SDK `Surface`, built once and updated in place (unchanged text redraws nothing). Lists, dialogs and the QR code use the UI kit's `Page` for NBT Manager's look.
- One code path: on NBT EVO the SDK presents with GL; on the classic NBT (no GLSL compiler) it draws on the CPU and presents frames — the same objects (`NBT_VIDEO_CPU=1` tests that path on the desktop).
- Data colours are our own (blue lines, violet DEMO), not the theme accent: on the BMW theme the accent is red, which would read as alarm.
- Density-1 layout units on 640 × 240 (2× on the 1280 × 480 panel).

## Lesson (2026-12-24)
`Surface::bind()` only ever sets `*rebound`; the caller must clear it before each call, or the screens are rebuilt empty every frame. Regression-tested.
