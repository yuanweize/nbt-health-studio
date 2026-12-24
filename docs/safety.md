<!-- SPDX-License-Identifier: MPL-2.0 -->
# Safety

1. **Read only** ([ADR 0002](adr/0002-read-only-by-construction.md)): requests `22`, `01`, `03`, `07`, `19` only; policy classes `read`, `codes` only; enforced by tests.
2. **Parked only for details and fault reading** ([ADR 0005](adr/0005-driving-safety.md)); unknown speed counts as moving.
3. **Low bus load**: ≤ 4 requests/s parked (2 default), half while moving; one tester at a time is NBT Manager's rule; back-off on busy/no route/timeouts.
4. **Head unit first**: NBT Manager supervises (heartbeat, stop); the app sleeps between frames; NBT Manager hides apps for the reversing camera (NBTFoundry asks owners to confirm this per car: car-validation step 7); a long BACK always leaves.
5. **No false comfort**: missing data is never "OK"; stale values are greyed and not judged; heuristics say so; thresholds are generic guidance. The car's own warnings come first.
6. **Battery and sleep**: the app runs only while NBT Manager runs it; no background service is declared.
