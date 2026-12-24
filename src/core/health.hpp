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

#include "core/profile.hpp"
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
  kRsnBatteryLowRest,    // battery state of charge low (IBS, definition file)
  kRsnNotMonitored,      // fitted (profile or discovery) but no source gives its values
  kRsnPartial,           // no findings, but key values missing: not fully checked
  kRsnCount
};

/* What a system's tile says, worst first for the eye (ADR 0009): a finding,
 * then how much was actually checked. Only kStOk means "checked, nothing
 * found"; partial coverage, missing and stale data each look different. */
enum SysStatus {
  kStNotFitted,    // the profile says it is not fitted: left out
  kStNotReported,  // the car declined every value; presence unknown
  kStNotMonitored, // fitted, but nothing here can read it
  kStNoData,       // no fresh value yet
  kStStale,        // values stopped coming
  kStPartial,      // fresh values within guidance, key values missing
  kStOk,           // key values live and within guidance
  kStNote,
  kStAttention,
  kStCritical,
  kStCount
};

/* Coverage of a system's key values (health.cpp lists them): slots whose
 * value is fresh, of the slots the car did not decline. */
enum Coverage { kCovNone, kCovPartial, kCovGood };

struct SystemHealth {
  uint8_t level;   // Level
  uint8_t reason;  // Reason
  int16_t signal;  // the value behind it, or -1
  uint8_t live, total;
  uint8_t key_live, key_total;  // key value slots: fresh / not declined
  uint8_t coverage;   // Coverage
  uint8_t status;     // SysStatus
  uint8_t presence;   // Presence (capabilities)
  uint8_t evidence;   // Evidence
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
  const Capabilities* caps;  // NULL: presence unknown everywhere but data
  /* Signals a definition file (or the demo) can deliver this session, 1 each;
   * NULL: none. Values only definition files give are otherwise "not
   * monitored" rather than "no data yet". */
  const uint8_t* defined;
};

struct HealthReport {
  SystemHealth sys[kSysCount];
  uint8_t overall;       // Level, the worst judged
  int8_t worst_system;   // or -1
  DriveState drive;
  bool engine_running;   // known running
  bool engine_known;
  /* The coverage summary the overall verdict states. */
  uint8_t considered;    // systems fitted or with data (not "not fitted", not "not reported")
  uint8_t checked;       // of them: kStOk or a finding with good coverage
  uint8_t partial;       // kStPartial, or a finding with partial coverage
  uint8_t unchecked;     // no data, stale, not monitored
  uint8_t findings;      // systems with a note or worse
};

/* The key value slots of `system`: up to 5 slots of up to 2 alternatives
 * each (-1 ends); returns the slot count. */
int health_key_slots(int system, int8_t (*out)[2]);
/* The status as a Level-like severity for colours (kLvl*). */
int status_level(int status);

void health_init(HealthMemory* m);
void health_evaluate(const HealthInput& in, HealthMemory* m, HealthReport* out);

/* The level of one value against its catalog guidance (no context): Ok,
 * Info/Warn/Crit, or Unknown when not fresh. */
Level signal_level(int signal, const Reading& r);

}  // namespace hs

#endif
