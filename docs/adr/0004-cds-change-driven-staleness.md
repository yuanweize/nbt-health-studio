<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0004: iDrive car data is change-driven

Date: 2026-12-24 · Status: Accepted (to be confirmed in a car)

## Context
NBT Manager writes a car-data value file when iDrive reports a change (`docs/app-bridge.md` §6), not periodically. A steady coolant temperature arrives once; a pure age rule would wrongly turn it stale, and "no expiry" would keep values live after the car sleeps.

## Decision
`CdsReader` keeps the last text of each property and re-stamps all held values while **any** property changed within the last 15 s (the channel is alive). When nothing changes for 15 s, values stop being re-stamped and turn stale by the normal rule. The Data sources view says "No changes reported".

## Consequences
With the engine off and nothing changing, car-data values go stale after about 20 s: honest, if conservative. To be validated on the F11 (how often iDrive reports rpm and speed at idle); the window is one constant.
