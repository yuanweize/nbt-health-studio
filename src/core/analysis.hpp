// SPDX-License-Identifier: MPL-2.0
/* Interpretations shown next to the values: the battery's charge state and
 * a value's trend. Each says whether it is measured (from a current) or
 * estimated (from a voltage alone), and none is a diagnosis. */
#ifndef HS_CORE_ANALYSIS_HPP
#define HS_CORE_ANALYSIS_HPP

#include <stdint.h>

#include "core/store.hpp"

namespace hs {

enum ChargeState {
  kChgUnknown,
  kChgCharging,     // current into the battery, or a charging voltage
  kChgHolding,      // engine running, voltage between rest and charging: BMW's
                    // energy management lets it sit there (intelligent alternator)
  kChgDischarging,  // current out of the battery, or a voltage below rest
  kChgResting,      // engine off, no current to speak of
};

struct ChargeView {
  uint8_t state;      // ChargeState
  bool measured;      // from the battery sensor's current (else from voltage: estimated)
  int voltage_signal; // which voltage was used (-1 none)
  float voltage;
  float current;      // A, + into the battery; NaN unknown
};

/* `engine_known`/`engine_running` as health_evaluate found them. */
ChargeView charge_view(const Snapshot& s, bool engine_known, bool engine_running);

/* The least-squares slope of the last `n` points of a history (NaN gaps
 * skipped), in units per minute for points `step_ms` apart; false when fewer
 * than 8 points are there. */
bool trend_slope(const float* v, int n, uint32_t step_ms, float* per_minute);

/* -1 falling, 0 steady, 1 rising: a slope over a window, against a span
 * (the signal's display range): steady below 1 % of the span a minute. */
int trend_direction(float per_minute, float span);

}  // namespace hs

#endif
