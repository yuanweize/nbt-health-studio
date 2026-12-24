<!-- SPDX-License-Identifier: MPL-2.0 -->
# Definition file examples

CSV files you send to Health Studio from the NBT Manager phone app (files). Format and rules: [docs/data-catalog.md](../../docs/data-catalog.md#definition-files). These examples are **synthetic**: `XXXX` marks an identifier you must take from your unit's documentation; such a line is reported as an error until you replace it.

- `template.csv`: the columns, with placeholders.
- `upstream-documented.csv`: the identifiers Health Studio already asks for (experimental built-ins), written as a file, so you can adjust a scaling without rebuilding.
- `scr-ibs-template.csv` (0.2.0): the SCR (AdBlue level, range, temperature, pressure, heater, NOx before/after) and battery-sensor values (current, health, temperature, voltage) plus DPF load and the DDE's regeneration flag, all with placeholders. With these filled in and verified, the SCR and Electrical systems can become "Checked OK"; without them they stay "Not monitored" / "Partly checked".
