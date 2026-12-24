// SPDX-License-Identifier: MPL-2.0
/* The current trip and the service reminder. A trip starts when the engine
 * runs or the car moves, and ends after two minutes with neither. Distance
 * comes from the odometer when iDrive gives it, else from integrating the
 * speed (marked estimated); fuel from integrating the fuel rate (estimated). */
#ifndef HS_CORE_TRIP_HPP
#define HS_CORE_TRIP_HPP

#include <stdint.h>

#include "core/store.hpp"

namespace hs {

struct Trip {
  bool active;
  uint64_t start_ms, last_ms;
  int64_t wall_start;      // seconds since 1970 (the head unit's clock), 0 unknown
  double distance_km;
  bool distance_estimated; // from speed, not the odometer
  double fuel_l;           // integrated fuel rate; < 0: none
  float odo_start;         // < 0 unknown
  float max_coolant, max_oil, min_voltage, max_speed, max_egt;
  uint32_t moving_ms;
  bool regen_seen;         // distance since regeneration went back to near zero
};

class TripMeter {
 public:
  TripMeter();
  /* Once a second or so. Returns true when a trip just ended (`*ended` set). */
  bool update(const Snapshot& s, int64_t wall_now, Trip* ended);
  const Trip& current() const { return trip_; }
  uint32_t duration_s() const;

 private:
  void start(const Snapshot& s, int64_t wall_now);
  Trip trip_;
  uint64_t idle_since_ms_;
  uint64_t last_update_ms_;
  float last_dpf_since_;
};

/* Maintenance reminders the owner keeps: the odometer at the last oil
 * service (interval from the settings) and the date of the last brake fluid
 * change. They are the owner's marks, not BMW's Condition Based Service,
 * which the head unit does not give to applications. */
struct Service {
  float oil_done_km;       // < 0: never marked
  int64_t oil_done_wall;   // when it was marked
  int64_t brake_done_wall; // 0: never marked
};
/* Percent of the interval used (0-100+), or -1 when unknown. */
int service_used_percent(const Service& s, float odometer_km, float interval_km);
/* Brake fluid: generic guidance is a change every 24 months; the car's own
 * service display and the service booklet decide. */
const int kBrakeFluidMonths = 24;
/* Whether a wall clock reading can be trusted for a date (after 2020). */
inline bool wall_valid(int64_t wall) { return wall >= 1577836800; }
/* Whole months since the brake fluid was marked changed, or -1 when unknown
 * (never marked, or the clock is not set). */
int service_brake_months(const Service& s, int64_t now_wall);

}  // namespace hs

#endif
