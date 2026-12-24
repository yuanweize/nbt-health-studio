// SPDX-License-Identifier: MPL-2.0
/* The one place values live: the latest sample of each signal with where it
 * came from and when, its data quality, a short history for trends and the
 * session's minimum, maximum and mean. Sources write from any thread; the
 * screens take a snapshot. A value is never shown as live once it is older
 * than its signal's refresh period allows (stale), and a signal that no
 * source gave is "unavailable", never zero. */
#ifndef HS_CORE_STORE_HPP
#define HS_CORE_STORE_HPP

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>

#include "core/signals.hpp"

namespace hs {

/* Where a value came from, in the order of preference: a better source takes
 * over a signal; a worse one only fills in when the better one went stale. */
enum Source {
  kSrcNone = 0,
  kSrcDerived,     // calculated from other signals (boost = MAP - baro)
  kSrcCarData,     // iDrive's car data (CDS) through NBT Manager
  kSrcObdMode01,   // OBD mode 01 through NBT Manager's diagnostics
  kSrcUdsStandard, // UDS 22 F4xx: the standard values, through the same
  kSrcUdsBuiltIn,  // UDS 22: a manufacturer identifier documented upstream
  kSrcDefinition,  // UDS 22: a definition file the owner supplied
  kSrcDemo,        // the simulated drive: never mixed with the others
  kSrcReplay,      // a recorded history file played back (desktop): never mixed either
  kSrcCount
};

enum Quality {
  kQualNone = 0,     // no source has given it (unavailable)
  kQualUnsupported,  // a source asked and the car said it has no such value
  kQualLive,         // fresh
  kQualEstimated,    // fresh, but calculated or approximated
  kQualStale,        // older than its refresh period allows: shown muted with its age
  kQualSimulated,    // the demo
  kQualReplayed,     // a recorded value played back: real once, not live now
};

struct Reading {
  float value;
  uint64_t time_ms;  // when it was sampled (monotonic)
  uint8_t source;    // Source
  uint8_t quality;   // Quality, as of the snapshot's time
  uint32_t age_ms;   // at the snapshot's time
  float min, max, mean;  // this session's, live samples only
  uint32_t samples;
};

/* Has a usable value: live, estimated or simulated. Stale values are shown
 * but never judged. */
inline bool fresh(const Reading& r) {
  return r.quality == kQualLive || r.quality == kQualEstimated || r.quality == kQualSimulated ||
         r.quality == kQualReplayed;
}
inline bool has_value(const Reading& r) { return fresh(r) || r.quality == kQualStale; }

struct Snapshot {
  Reading r[kSignalCount];
  uint64_t now_ms;
  int live, stale, unavailable, unsupported;
};

/* One history point per kHistoryStepMs; kHistoryPoints of them (10 min). A
 * signal without a fresh value at a step records a gap (NaN). */
static const uint32_t kHistoryStepMs = 2500;
static const int kHistoryPoints = 240;

class Store {
 public:
  Store();
  ~Store();
  /* A sample of `signal` from `source`. `estimated`: approximated or
   * calculated. Ignored when a better source has a fresh value. */
  void set(int signal, float value, Source source, uint64_t now_ms, bool estimated = false);
  /* `source` asked and the car has no such value (an NRC, a support bitmap). */
  void unsupported(int signal, Source source);
  /* Forgets every value (another data source chosen). */
  void reset();
  /* Every signal as of `now_ms`. */
  void snapshot(uint64_t now_ms, Snapshot* out) const;
  /* Records a history point when one is due. */
  void tick(uint64_t now_ms);
  /* The last `count` history points of `signal`, oldest first, NaN for gaps;
   * returns how many there are. */
  int history(int signal, float* out, int count) const;
  /* Overrides the refresh period of a custom signal (from its definition). */
  void set_period(int signal, uint16_t period_ms);

 private:
  Store(const Store&);
  Store& operator=(const Store&);
  struct Slot {
    float value;
    uint64_t time_ms;
    uint8_t source;
    bool estimated;
    bool unsupported;
    uint8_t unsupported_by;
    float min, max;
    double sum;
    uint32_t count;
    uint16_t period_ms;
  };
  Quality quality_of(const Slot& s, uint64_t now_ms) const;
  mutable pthread_mutex_t mu_;
  Slot slots_[kSignalCount];
  float hist_[kSignalCount][kHistoryPoints];
  int hist_head_;   // next point written
  int hist_count_;
  uint64_t hist_next_ms_;
};

/* How long a value may be without a new sample and still count as live. */
uint32_t stale_after_ms(uint16_t period_ms);

}  // namespace hs

#endif
