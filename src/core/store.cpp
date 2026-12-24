// SPDX-License-Identifier: MPL-2.0
#include "core/store.hpp"

#include <math.h>
#include <string.h>

namespace hs {

uint32_t stale_after_ms(uint16_t period_ms) {
  /* Three missed refreshes, and never less than 3 s: a slow round of
   * diagnostic requests must not flicker a value to stale. */
  const uint32_t t = 3u * period_ms + 1500u;
  return t < 3000u ? 3000u : t;
}

Store::Store() : hist_head_(0), hist_count_(0), hist_next_ms_(0) {
  pthread_mutex_init(&mu_, NULL);
  reset();
}

Store::~Store() { pthread_mutex_destroy(&mu_); }

void Store::reset() {
  pthread_mutex_lock(&mu_);
  memset(slots_, 0, sizeof(slots_));
  for (int i = 0; i < kSignalCount; ++i) {
    slots_[i].period_ms = signal_def(i).period_ms;
    for (int k = 0; k < kHistoryPoints; ++k) hist_[i][k] = NAN;
  }
  hist_head_ = 0;
  hist_count_ = 0;
  hist_next_ms_ = 0;
  pthread_mutex_unlock(&mu_);
}

void Store::set_period(int signal, uint16_t period_ms) {
  if (signal < 0 || signal >= kSignalCount || !period_ms) return;
  pthread_mutex_lock(&mu_);
  slots_[signal].period_ms = period_ms;
  pthread_mutex_unlock(&mu_);
}

Quality Store::quality_of(const Slot& s, uint64_t now_ms) const {
  if (!s.time_ms) return s.unsupported ? kQualUnsupported : kQualNone;
  const uint64_t age = now_ms > s.time_ms ? now_ms - s.time_ms : 0;
  if (age > stale_after_ms(s.period_ms)) return kQualStale;
  if (s.source == kSrcDemo) return kQualSimulated;
  if (s.source == kSrcReplay) return kQualReplayed;
  return s.estimated ? kQualEstimated : kQualLive;
}

void Store::set(int signal, float value, Source source, uint64_t now_ms, bool estimated) {
  if (signal < 0 || signal >= kSignalCount || source == kSrcNone) return;
  if (!(value == value) || isinf(value)) return;  // NaN or infinite: no reading
  pthread_mutex_lock(&mu_);
  Slot& s = slots_[signal];
  const bool current_fresh = s.time_ms && quality_of(s, now_ms) != kQualStale;
  if (current_fresh && source < s.source) {
    pthread_mutex_unlock(&mu_);
    return;
  }
  s.value = value;
  s.time_ms = now_ms ? now_ms : 1;
  s.source = static_cast<uint8_t>(source);
  s.estimated = estimated;
  if (!s.count) {
    s.min = s.max = value;
  } else {
    if (value < s.min) s.min = value;
    if (value > s.max) s.max = value;
  }
  s.sum += value;
  ++s.count;
  pthread_mutex_unlock(&mu_);
}

void Store::unsupported(int signal, Source source) {
  if (signal < 0 || signal >= kSignalCount) return;
  pthread_mutex_lock(&mu_);
  slots_[signal].unsupported = true;
  slots_[signal].unsupported_by = static_cast<uint8_t>(source);
  pthread_mutex_unlock(&mu_);
}

void Store::snapshot(uint64_t now_ms, Snapshot* out) const {
  out->now_ms = now_ms;
  out->live = out->stale = out->unavailable = out->unsupported = 0;
  pthread_mutex_lock(&mu_);
  for (int i = 0; i < kSignalCount; ++i) {
    const Slot& s = slots_[i];
    Reading& r = out->r[i];
    r.value = s.value;
    r.time_ms = s.time_ms;
    r.source = s.time_ms ? s.source : (s.unsupported ? s.unsupported_by : 0);
    r.quality = static_cast<uint8_t>(quality_of(s, now_ms));
    r.age_ms = s.time_ms && now_ms > s.time_ms ? static_cast<uint32_t>(now_ms - s.time_ms) : 0;
    r.min = s.min;
    r.max = s.max;
    r.mean = s.count ? static_cast<float>(s.sum / s.count) : 0.0f;
    r.samples = s.count;
    if (signal_is_custom(i) && !s.time_ms && !s.unsupported) continue;  // not defined: not counted
    switch (r.quality) {
      case kQualLive:
      case kQualEstimated:
      case kQualSimulated:
      case kQualReplayed: ++out->live; break;
      case kQualStale: ++out->stale; break;
      case kQualUnsupported: ++out->unsupported; break;
      default: ++out->unavailable; break;
    }
  }
  pthread_mutex_unlock(&mu_);
}

void Store::tick(uint64_t now_ms) {
  pthread_mutex_lock(&mu_);
  if (!hist_next_ms_ || now_ms > hist_next_ms_ + 10u * kHistoryStepMs) {
    hist_next_ms_ = now_ms;  // the first point, or after a long pause (no backlog of gaps)
  }
  while (now_ms >= hist_next_ms_) {
    for (int i = 0; i < kSignalCount; ++i) {
      const Slot& s = slots_[i];
      const Quality q = quality_of(s, now_ms);
      const bool ok = q == kQualLive || q == kQualEstimated || q == kQualSimulated || q == kQualReplayed;
      hist_[i][hist_head_] = ok ? s.value : NAN;
    }
    hist_head_ = (hist_head_ + 1) % kHistoryPoints;
    if (hist_count_ < kHistoryPoints) ++hist_count_;
    hist_next_ms_ += kHistoryStepMs;
  }
  pthread_mutex_unlock(&mu_);
}

int Store::history(int signal, float* out, int count) const {
  if (signal < 0 || signal >= kSignalCount || count <= 0) return 0;
  pthread_mutex_lock(&mu_);
  const int n = hist_count_ < count ? hist_count_ : count;
  for (int k = 0; k < n; ++k) {
    int idx = hist_head_ - n + k;
    if (idx < 0) idx += kHistoryPoints;
    out[k] = hist_[signal][idx];
  }
  pthread_mutex_unlock(&mu_);
  return n;
}

}  // namespace hs
