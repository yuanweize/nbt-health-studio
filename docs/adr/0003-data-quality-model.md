<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0003: One store, quality computed at read time

Date: 2026-12-24 · Status: Accepted

## Context
Values arrive from different sources at different rates, may stop, may be absent from a car, and some are calculated. The worst outcome is a confident number that is no longer true.

## Decision
- A single `Store` holds per signal: value, time, source, estimated flag, unsupported flag, session statistics, and a 10-minute history with NaN gaps.
- Quality (unavailable, not on this car, live, calculated, stale, simulated) is computed **at snapshot time** from age and the signal's refresh period (`stale_after_ms = 3 × period + 1.5 s`, at least 3 s).
- Source priority: definition file > UDS manufacturer > UDS standard > OBD 01 > CDS > calculated; a worse source fills in only when the better one is stale. The demo is its own source and every screen says DEMO.
- Health and the drive state use **fresh** values only.

## Consequences
Screens show the age of a stale value and grey it; charts break at gaps; reports state counts of live/stale/unavailable values.
