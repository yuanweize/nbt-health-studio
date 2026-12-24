// SPDX-License-Identifier: MPL-2.0
/* What the values say, per system: OK only when there are fresh values and
 * none is outside its guidance; UNKNOWN when there is nothing fresh to judge
 * (never OK by default); ABSENT when the car answered that it has none of
 * them. Rules are generic guidance for a road car, documented in
 * docs/data-catalog.md, and every finding names the value behind it. They are
 * not a diagnosis and never replace the car's own warnings. */
#ifndef HS_CORE_HEALTH_HPP
#define HS_CORE_HEALTH_HPP

#include <stdint.h>

#include "core/signals.hpp"
#include "core/store.hpp"

namespace hs {

enum Level { kLvlUnknown, kLvlAbsent, kLvlOk, kLvlInfo, kLvlWarn, kLvlCrit };

enum Reason {
  kRsnNoData,
  kRsnStale,
  kRsnNotReported,
  kRsnNormal,
  kRsnAboveGuidance,     // a value above its guidance (signal named)
  kRsnBelowGuidance,     // a value below its guidance
  kRsnCritical,          // beyond the critical limit
  kRsnVoltLowRunning,    // charging voltage low with the engine running
  kRsnVoltHighRunning,   // charging voltage high
  kRsnVoltLowRest,       // battery low at rest
  kRsnColdLong,          // engine still cold after a long run (thermostat?)
  kRsnBoostShort,        // boost well below target under load (heuristic)
  kRsnRegenOverdue,      // distance since regeneration well above its average (heuristic)
  kRsnMil,               // the engine computer requests the warning light
  kRsnObdCodes,          // emission codes stored
  kRsnTpms,              // the tyre pressure system reports a status
  kRsnUnitCodes,         // fault memory entries (from the last read)
  kRsnCount
};

struct SystemHealth {
  uint8_t level;   // Level
  uint8_t reason;  // Reason
  int16_t signal;  // the value behind it, or -1
  uint8_t live, total;
};

enum DriveState { kDriveUnknown, kDriveParked, kDriveMoving };

/* State that outlives one evaluation (timers for the heuristics). */
struct HealthMemory {
  uint64_t parked_since_ms;
  uint64_t boost_short_since_ms;
  uint64_t engine_on_since_ms;
  DriveState drive;
};

struct HealthInput {
  const Snapshot* snap;
  int unit_fault_count;  // from the last fault memory read, -1 not read
};

struct HealthReport {
  SystemHealth sys[kSysCount];
  uint8_t overall;       // Level, the worst judged
  int8_t worst_system;   // or -1
  DriveState drive;
  bool engine_running;   // known running
  bool engine_known;
};

void health_init(HealthMemory* m);
void health_evaluate(const HealthInput& in, HealthMemory* m, HealthReport* out);

/* The level of one value against its catalog guidance (no context): Ok,
 * Info/Warn/Crit, or Unknown when not fresh. */
Level signal_level(int signal, const Reading& r);

}  // namespace hs

#endif
