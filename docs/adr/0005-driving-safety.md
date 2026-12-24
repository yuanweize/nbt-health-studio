<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0005: Driving lock

Date: 2026-12-24 · Status: Accepted

## Decision
- **Parked** = a fresh speed below 1 km/h held for 2 s. **Moving** = a fresh speed of 3 km/h or more. Anything else is **unknown**, treated like moving.
- While moving or unknown: Overview, Essential, Advanced and Trip & service only (Data sources also when unknown, so a car without data can explain why). Other views show "Available when parked"; a view in use when the car moves off switches to Essential with a notice.
- Fault memory reading and marking a service only parked. Diagnostic polling is halved and restricted to the `driving` set while moving.

## Consequences
A car whose speed is not readable shows no details: acceptable — safety first. The demo drives and parks, so the lock is visible on the desktop.
