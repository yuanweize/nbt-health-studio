// SPDX-License-Identifier: MPL-2.0
#include "core/trip.hpp"

#include <string.h>

namespace hs {

namespace {
const uint32_t kTripEndMs = 120000;  // two minutes without engine or movement
}

TripMeter::TripMeter() : idle_since_ms_(0), last_update_ms_(0), last_dpf_since_(-1) {
  memset(&trip_, 0, sizeof(trip_));
}

uint32_t TripMeter::duration_s() const {
  return trip_.active ? static_cast<uint32_t>((trip_.last_ms - trip_.start_ms) / 1000u) : 0;
}

void TripMeter::start(const Snapshot& s, int64_t wall_now) {
  memset(&trip_, 0, sizeof(trip_));
  trip_.active = true;
  trip_.start_ms = trip_.last_ms = s.now_ms;
  trip_.wall_start = wall_now;
  trip_.fuel_l = -1;
  trip_.odo_start = has_value(s.r[kOdometer]) ? s.r[kOdometer].value : -1.0f;
  trip_.max_coolant = trip_.max_oil = trip_.max_speed = trip_.max_egt = -1000;
  trip_.min_voltage = 1000;
  last_dpf_since_ = -1;
}

bool TripMeter::update(const Snapshot& s, int64_t wall_now, Trip* ended) {
  const uint64_t now = s.now_ms;
  const uint64_t dt = last_update_ms_ && now > last_update_ms_ ? now - last_update_ms_ : 0;
  last_update_ms_ = now;
  const bool running = (fresh(s.r[kRpm]) && s.r[kRpm].value > 300) ||
                       (fresh(s.r[kEngineState]) && s.r[kEngineState].value > 0.5f);
  const bool moving = fresh(s.r[kSpeed]) && s.r[kSpeed].value > 1.0f;
  const bool busy = running || moving;

  if (!trip_.active) {
    if (busy) start(s, wall_now);
    return false;
  }
  if (busy) {
    idle_since_ms_ = 0;
  } else if (!idle_since_ms_) {
    idle_since_ms_ = now;
  } else if (now - idle_since_ms_ > kTripEndMs) {
    trip_.active = false;
    if (ended) *ended = trip_;
    return true;
  }
  trip_.last_ms = now;
  if (dt > 0 && dt < 10000) {
    const double h = dt / 3600000.0;
    if (fresh(s.r[kFuelRate])) {
      if (trip_.fuel_l < 0) trip_.fuel_l = 0;
      trip_.fuel_l += s.r[kFuelRate].value * h;
    }
    if (moving) trip_.moving_ms += static_cast<uint32_t>(dt);
    const Reading& odo = s.r[kOdometer];
    if (trip_.odo_start < 0 && has_value(odo)) trip_.odo_start = odo.value - static_cast<float>(trip_.distance_km);
    if (trip_.odo_start >= 0 && has_value(odo)) {
      trip_.distance_km = odo.value - trip_.odo_start;
      trip_.distance_estimated = false;
    } else if (fresh(s.r[kSpeed])) {
      trip_.distance_km += s.r[kSpeed].value * h;
      trip_.distance_estimated = true;
    }
  }
#define HS_MAX(field, sig) \
  if (fresh(s.r[sig]) && s.r[sig].value > trip_.field) trip_.field = s.r[sig].value
  HS_MAX(max_coolant, kCoolant);
  HS_MAX(max_oil, kOilTemp);
  HS_MAX(max_speed, kSpeed);
  HS_MAX(max_egt, kEgt);
#undef HS_MAX
  if (fresh(s.r[kModuleVoltage]) && running && s.r[kModuleVoltage].value < trip_.min_voltage)
    trip_.min_voltage = s.r[kModuleVoltage].value;
  const Reading& since = s.r[kDpfSinceRegen];
  if (fresh(since)) {
    if (last_dpf_since_ > 20.0f && since.value < 2.0f) trip_.regen_seen = true;
    last_dpf_since_ = since.value;
  }
  return false;
}

int service_brake_months(const Service& s, int64_t now_wall) {
  if (!wall_valid(s.brake_done_wall) || !wall_valid(now_wall) || now_wall < s.brake_done_wall) return -1;
  return static_cast<int>((now_wall - s.brake_done_wall) / 2629746);  // 30.44 days
}

int service_used_percent(const Service& s, float odometer_km, float interval_km) {
  if (s.oil_done_km < 0 || odometer_km <= 0 || interval_km <= 0) return -1;
  const float used = odometer_km - s.oil_done_km;
  if (used < 0) return -1;
  return static_cast<int>(used * 100.0f / interval_km + 0.5f);
}

}  // namespace hs
