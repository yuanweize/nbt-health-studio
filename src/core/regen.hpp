// SPDX-License-Identifier: MPL-2.0
/* Particulate filter regenerations, as far as the values show them.
 *
 * Three kinds of evidence, strongest first, and each event says which:
 *  - the engine computer's own flag (a definition file's dpf_regen);
 *  - its distance-since-regeneration counter going back to about zero (the
 *    DDE identifier nf-gauges documents): a regeneration did complete;
 *  - temperatures alone (filter inlet, else exhaust gas, at or above 500 degC
 *    for a minute with the engine running): a heuristic, shown as
 *    "estimated" and never as a diagnosis.
 * Nothing here asks the engine computer to regenerate: that would be a
 * routine (31), which Health Studio's package cannot send. */
#ifndef HS_CORE_REGEN_HPP
#define HS_CORE_REGEN_HPP

#include <stdint.h>

#include "core/store.hpp"

namespace hs {

enum RegenEvidence { kRegenEvTemperature, kRegenEvCounter, kRegenEvEcu };
enum RegenOutcome {
  kRegenOngoing,
  kRegenConfirmed,    // the counter went back: it completed
  kRegenUnconfirmed,  // it cooled down; no counter to confirm it
  kRegenInterrupted,  // the engine stopped while hot
};

struct RegenEvent {
  int64_t wall_start;   // 0 unknown
  uint32_t duration_s;  // 0: unknown (a counter reset seen alone)
  float distance_km;    // driven during it (from speed)
  float max_temp;       // highest filter inlet / exhaust temperature, -999 none
  float since_before_km;// the counter before it went back, < 0 unknown
  uint8_t evidence;     // RegenEvidence (the strongest seen)
  uint8_t outcome;      // RegenOutcome
};

class RegenTracker {
 public:
  RegenTracker();
  /* About once a second. True when an event ended (*ended filled). */
  bool update(const Snapshot& s, int64_t wall_now, RegenEvent* ended);
  bool active() const { return active_; }
  /* The event in progress (valid while active()). */
  const RegenEvent& current() const { return cur_; }
  uint32_t active_s() const;
  /* Hot without a stronger source yet: what the derived dpf_regen says. */
  bool estimated() const { return active_ && cur_.evidence == kRegenEvTemperature; }

  static const float kHotC;      // 500 degC: start counting
  static const float kCoolC;     // 420 degC: cooling down
  static const uint32_t kHotForMs = 60000;
  static const uint32_t kCoolForMs = 30000;

 private:
  void start(const Snapshot& s, int64_t wall_now, uint8_t evidence);
  bool finish(uint8_t outcome, RegenEvent* ended);
  bool active_;
  RegenEvent cur_;
  uint64_t start_ms_, hot_since_ms_, cool_since_ms_, last_ms_;
  float last_since_;
  /* A counter reset shortly after a temperature event confirms it. */
  RegenEvent last_;
  uint64_t last_end_ms_;
  bool last_pending_;
};

}  // namespace hs

#endif
