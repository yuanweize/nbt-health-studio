<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0008. Vehicle profiles and capability discovery

Status: Accepted (0.2.0, 2026-12-24)

## Context

0.1.0 inferred the owner's car from its production date: "the 2013 EU5 530d has no SCR". The owner's own ISTA+ session (ISTA+ 4.39.20, control-unit tree, 2026-02-06; a private photograph, not in the repository) lists an **SCR** control unit on PT-CAN for that F11 530d xDrive (N57, automatic, ECE, 11/2013), and the owner reports SCR faults read by ISTA (level signal, heating circuit, pressure). A model year is not a build: emission packages differ by market and month. Hard-coded model assumptions also cannot serve other cars.

## Decision

- **Profiles are data** (`src/core/profile.{hpp,cpp}`): per system a presence (fitted, not fitted, unknown) and the **evidence** for it, weakest first: model line, owner, workshop tool, read on this car. Per control unit: name, address where public, presence, evidence. No screen or rule tests a model name.
- Built in: `generic` (no assumptions; the default `auto`), `f1x-n57` (the model line: DPF and turbocharger yes, SCR **unknown**), `f11-n57-scr` (one F11 as ISTA listed it: SCR fitted, evidence "workshop tool"). Chosen with the `profile` setting.
- **Discovery** overlays the profile at run time (`capabilities_make`): a fresh value proves its system is fitted; a unit that answers (even with a refusal) proves the unit is there. **Discovery never concludes "not fitted"**: silence or a missing PID is not proof. Only a profile says "not fitted".
- An address that no public source gives (the SCR unit's) is **not guessed**: it stays 0 and is never asked; the Fault memory page lists such units as "not asked (address not public)".
- Nothing is claimed as supported without evidence: a fitted system that no source can read is shown as **Not monitored**, never as checked.

## Consequences

- The SCR correction is visible on the car: Overview shows "SCR / AdBlue · Not monitored", the Diesel view says what is missing (a definition file), the report lists the evidence.
- New cars are a profile entry plus evidence, not code.
- The package policy is unchanged (same seven units): adding a unit needs its address from a public, licence-compatible source first.

## Alternatives considered

- Auto-selecting a profile from the DDE index: the index list (nf-gauges) spans several engines and chassis; it says "a known diesel computer", not which car.
- Probing addresses for an SCR unit: guessing addresses on a car's bus is exactly the unverified behaviour this project avoids.
