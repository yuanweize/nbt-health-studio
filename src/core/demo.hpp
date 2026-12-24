// SPDX-License-Identifier: MPL-2.0
/* The simulated drive for the desktop, screenshots and tests: a diesel
 * touring car's ten-minute loop (parked warm-up, town, motorway with a
 * filter regeneration, town, parked). Every value is marked simulated and
 * every screen says DEMO: it can never pass for the car. Scenarios exercise
 * the data states the real car can produce. */
#ifndef HS_CORE_DEMO_HPP
#define HS_CORE_DEMO_HPP

#include <stdint.h>

#include "core/dtc.hpp"

namespace hs {

class Store;

enum DemoScenario {
  kDemoFull,     // every value, as a car with diagnostics through NBT Manager
  kDemoCarData,  // only what iDrive's car data gives
  kDemoStale,    // values stop after 30 s: stale, then old
  kDemoWarning,  // a weak charging voltage and stored emission codes
  kDemoNoData,   // nothing at all
  kDemoParked,   // every value, the car parked with the engine idling (desktop tour)
  kDemoStandard, // what the classic NBT can be expected to give without definition files:
                 // standard values and the DDE's documented identifiers; no SCR, no battery sensor
};

/* Whether `scenario` simulates definition files (values only they give). */
bool demo_has_definitions(int scenario);

static const uint32_t kDemoLoopMs = 600000;
/* Times in the loop the screenshots use. */
static const uint32_t kDemoParkedMs = 20000;
static const uint32_t kDemoMotorwayMs = 300000;
static const uint32_t kDemoRegenMs = 475000;

/* Writes the values at drive time `t_ms` (wraps around the loop), stamped
 * `now_ms`. */
void demo_step(Store* store, uint64_t t_ms, uint64_t now_ms, int scenario);
/* The fault memory the demo "reads" (scenario-dependent); returns the count. */
int demo_faults(int scenario, Dtc* out, int cap);

}  // namespace hs

#endif
