// SPDX-License-Identifier: MPL-2.0
#include "core/regen.hpp"

#include <string.h>

#include "core/signals.hpp"

namespace hs {

const float RegenTracker::kHotC = 500.0f;
const float RegenTracker::kCoolC = 420.0f;

RegenTracker::RegenTracker()
    : active_(false), start_ms_(0), hot_since_ms_(0), cool_since_ms_(0), last_ms_(0), last_since_(-1),
      last_end_ms_(0), last_pending_(false) {
  memset(&cur_, 0, sizeof(cur_));
  memset(&last_, 0, sizeof(last_));
}

uint32_t RegenTracker::active_s() const {
  return active_ && last_ms_ > start_ms_ ? static_cast<uint32_t>((last_ms_ - start_ms_) / 1000u) : 0;
}

void RegenTracker::start(const Snapshot& s, int64_t wall_now, uint8_t evidence) {
  active_ = true;
  memset(&cur_, 0, sizeof(cur_));
  start_ms_ = s.now_ms;
  cur_.wall_start = wall_now;
  cur_.max_temp = -999;
  cur_.since_before_km = last_since_;
  cur_.evidence = evidence;
  cur_.outcome = kRegenOngoing;
}

bool RegenTracker::finish(uint8_t outcome, RegenEvent* ended) {
  active_ = false;
  cur_.outcome = outcome;
  cur_.duration_s = last_ms_ > start_ms_ ? static_cast<uint32_t>((last_ms_ - start_ms_) / 1000u) : 0;
  if (outcome == kRegenUnconfirmed) {
    /* Kept back for a few minutes: the counter may still confirm it. */
    last_ = cur_;
    last_end_ms_ = last_ms_;
    last_pending_ = true;
    return false;
  }
  if (ended) *ended = cur_;
  return true;
}

bool RegenTracker::update(const Snapshot& s, int64_t wall_now, RegenEvent* ended) {
  const uint64_t now = s.now_ms;
  const uint64_t dt = last_ms_ && now > last_ms_ ? now - last_ms_ : 0;
  last_ms_ = now;
  bool done = false;

  const Reading& flag = s.r[kDpfRegen];
  const bool ecu_flag = fresh(flag) && flag.source != kSrcDerived;
  const Reading& in = s.r[kDpfInTemp];
  const Reading& egt = s.r[kEgt];
  const bool temp_known = fresh(in) || fresh(egt);
  const float temp = fresh(in) ? in.value : fresh(egt) ? egt.value : 0;
  const bool running = fresh(s.r[kRpm]) ? s.r[kRpm].value > 300.0f
                                        : fresh(s.r[kEngineState]) && s.r[kEngineState].value > 0.5f;

  /* The distance-since counter going back: a completed regeneration. */
  bool counter_reset = false;
  float before = -1;
  const Reading& since = s.r[kDpfSinceRegen];
  if (fresh(since)) {
    if (last_since_ > 30.0f && since.value < 5.0f) {
      counter_reset = true;
      before = last_since_;
    }
    last_since_ = since.value;
  }

  if (active_) {
    if (fresh(s.r[kSpeed])) cur_.distance_km += s.r[kSpeed].value * static_cast<float>(dt) / 3600000.0f;
    if (temp_known && temp > cur_.max_temp) cur_.max_temp = temp;
    if (counter_reset) {
      cur_.evidence = cur_.evidence < kRegenEvCounter ? static_cast<uint8_t>(kRegenEvCounter) : cur_.evidence;
      cur_.since_before_km = before;
    }
    if (ecu_flag && cur_.evidence < kRegenEvEcu) cur_.evidence = kRegenEvEcu;
    if (!running) return finish(kRegenInterrupted, ended);
    if (cur_.evidence == kRegenEvEcu) {
      if (ecu_flag && flag.value < 0.5f) return finish(kRegenConfirmed, ended);
    } else {
      if (temp_known && temp < kCoolC) {
        if (!cool_since_ms_) cool_since_ms_ = now;
        if (now - cool_since_ms_ >= kCoolForMs)
          return finish(cur_.evidence == kRegenEvCounter ? kRegenConfirmed : kRegenUnconfirmed, ended);
      } else {
        cool_since_ms_ = 0;
      }
    }
    return false;
  }

  /* A temperature event that cooled down, confirmed later by the counter. */
  if (last_pending_) {
    if (counter_reset) {
      last_.evidence = kRegenEvCounter;
      last_.outcome = kRegenConfirmed;
      last_.since_before_km = before;
      last_pending_ = false;
      if (ended) *ended = last_;
      return true;
    }
    if (now - last_end_ms_ > 10u * 60000u) {
      last_pending_ = false;
      if (ended) *ended = last_;
      return true;
    }
  }

  if (ecu_flag && flag.value > 0.5f && running) {
    start(s, wall_now, kRegenEvEcu);
    return false;
  }
  if (counter_reset) {
    /* Seen only afterwards (the app was not running, or no temperatures). */
    RegenEvent e;
    memset(&e, 0, sizeof(e));
    e.wall_start = wall_now;
    e.max_temp = -999;
    e.since_before_km = before;
    e.evidence = kRegenEvCounter;
    e.outcome = kRegenConfirmed;
    if (ended) *ended = e;
    return true;
  }
  if (running && temp_known && temp >= kHotC) {
    if (!hot_since_ms_) hot_since_ms_ = now;
    if (now - hot_since_ms_ >= kHotForMs) {
      start(s, wall_now, kRegenEvTemperature);
      start_ms_ = hot_since_ms_;
      cur_.max_temp = temp;
      cool_since_ms_ = 0;
    }
  } else {
    hot_since_ms_ = 0;
  }
  return done;
}

}  // namespace hs
