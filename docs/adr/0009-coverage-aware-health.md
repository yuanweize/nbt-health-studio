<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0009. Coverage-aware health: "no findings" is only as good as what was checked

Status: Accepted (0.2.0, 2026-12-24)

## Context

0.1.0 judged a system OK as soon as one fresh value was within guidance, and the Overview said "All monitored systems OK". With only the supply voltage live, Electrical looked fully checked although the battery sensor's current, state of health and temperature were missing; a fitted SCR with no data looked like any other grey tile.

## Decision

- Each system has **key value slots** (`health.cpp`, `kKeys`; up to five, each with up to two alternatives). Coverage = fresh slots / slots the car did not decline. Good from 60 %.
- A system's **status** (`SysStatus`) separates: Critical, Attention, Note (findings), **Checked OK** (no finding, good coverage), **Partly checked** (no finding, partial coverage), **Stale**, **No data**, **Not monitored** (fitted, no source can give its values), **Not reported** (presence unknown and the car declined or nothing can read it; left out of the count), **Not fitted** (profile).
- Only *Checked OK* is green and filled. Partly checked is a hollow, muted-green ring; no data and not monitored are hollow and grey (not monitored square); stale is muted amber. Each tile's bar shows its coverage.
- The verdict states coverage: "No findings in what was checked · 10/12", "No findings, all checked" only when every considered system is checked; a finding names its system. The status line, the QR summary and the report carry the same counts.
- Values only definition files can give count as "obtainable" only when a definition file (or the demo) provides them this session; otherwise the system is "not monitored" rather than "no data yet".

## Consequences

- An owner sees at a glance what was not checked. A finding with partial coverage is still a finding, and still counted as partly checked.
- More texts (all seven languages) and a different Overview layout (summary banner above a 4 × 3 grid).

## Alternatives considered

- A single coverage percentage for the car: hides which system is uncovered.
- Hiding unreadable systems: hides exactly what the owner must know (the SCR case).
