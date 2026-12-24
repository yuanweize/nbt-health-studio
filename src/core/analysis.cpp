// SPDX-License-Identifier: MPL-2.0
#include "core/analysis.hpp"

#include <math.h>

#include "core/signals.hpp"

namespace hs {

ChargeView charge_view(const Snapshot& s, bool engine_known, bool engine_running) {
  ChargeView c;
  c.state = kChgUnknown;
  c.measured = false;
  c.voltage_signal = fresh(s.r[kModuleVoltage]) ? kModuleVoltage : fresh(s.r[kBatteryVoltage]) ? kBatteryVoltage : -1;
  c.voltage = c.voltage_signal >= 0 ? s.r[c.voltage_signal].value : NAN;
  c.current = fresh(s.r[kBatteryCurrent]) ? s.r[kBatteryCurrent].value : NAN;
  /* A current is a measurement: +2 A / -2 A either way (the sensor's own
   * noise and the car's quiescent loads are below that). */
  if (c.current == c.current) {
    c.measured = true;
    if (c.current > 2.0f) c.state = kChgCharging;
    else if (c.current < -2.0f) c.state = kChgDischarging;
    else c.state = engine_known && engine_running ? kChgHolding : kChgResting;
    return c;
  }
  if (c.voltage_signal < 0) return c;
  /* From the voltage alone (estimated): generic 12 V lead-acid/AGM bands. */
  if (engine_known && engine_running) {
    if (c.voltage >= 13.3f) c.state = kChgCharging;
    else if (c.voltage >= 12.2f) c.state = kChgHolding;
    else c.state = kChgDischarging;
  } else if (engine_known) {
    c.state = c.voltage < 12.2f ? kChgDischarging : kChgResting;
  }
  return c;
}

bool trend_slope(const float* v, int n, uint32_t step_ms, float* per_minute) {
  double sx = 0, sy = 0, sxx = 0, sxy = 0;
  int k = 0;
  for (int i = 0; i < n; ++i) {
    if (!(v[i] == v[i])) continue;
    const double x = i;
    sx += x;
    sy += v[i];
    sxx += x * x;
    sxy += x * v[i];
    ++k;
  }
  if (k < 8) return false;
  const double den = k * sxx - sx * sx;
  if (den <= 0) return false;
  const double slope = (k * sxy - sx * sy) / den;  // per point
  *per_minute = static_cast<float>(slope * 60000.0 / static_cast<double>(step_ms ? step_ms : 1));
  return true;
}

int trend_direction(float per_minute, float span) {
  const float th = span > 0 ? span * 0.01f : 0.01f;
  if (per_minute > th) return 1;
  if (per_minute < -th) return -1;
  return 0;
}

}  // namespace hs
