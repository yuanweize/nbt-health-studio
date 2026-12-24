<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0002: Read only by construction

Date: 2026-12-24 · Status: Accepted

## Decision
- The code builds only `22` (read identifier), `01` (OBD current data), `03`/`07` (OBD codes) and `19 02` (fault memory). `Diag::clear()` and `request()` with any other service are never called.
- The signed package declares `bridge-diag=12:read+codes,18:read+codes,19:codes,29:codes,40:codes,60:codes,78:codes`: NBT Manager refuses anything else, even from a bug.
- Fault memory is read only parked; the worker re-checks parked before each unit and aborts if the car moves.
- `tests/test_healthstudio.py` (`PolicyTest`, `SourceSafetyTest`) fail on a writing service byte in a request initialiser, a `clear` call, or a policy class other than `read`/`codes`.

## Consequences
Health Studio cannot clear codes, reset adaptations, run routines or actuate — by design. Owners who need that use a diagnostic tool, parked.

## Alternatives
Offering "clear codes" behind confirmations: rejected. It adds risk for little value and conflicts with the project's purpose.
