// SPDX-License-Identifier: MPL-2.0
/* iDrive's car data through NBT Manager (capability `car-data`), read from
 * the main loop. The manager writes a value when iDrive reports a change, not
 * periodically: a steady coolant temperature arrives once. So a value is
 * held as live while the channel shows life (some name changed in the last
 * kAliveMs); when nothing changes for that long (the car asleep, iDrive
 * silent) the held values are no longer refreshed and turn stale. */
#ifndef HS_CAR_CDS_READER_HPP
#define HS_CAR_CDS_READER_HPP

#include <stdint.h>

#include "core/cds.hpp"
#include "nbt/app/car_data.hpp"

namespace hs {

class Store;

class CdsReader {
 public:
  static const uint32_t kAliveMs = 15000;
  CdsReader();
  /* False when NBT Manager did not grant car data. */
  bool init();
  bool granted() const { return granted_; }
  void poll(Store* store, uint64_t now_ms);
  int names_with_values() const;
  bool alive(uint64_t now_ms) const { return last_change_ms_ && now_ms - last_change_ms_ < kAliveMs; }
  const CdsVehicleInfo& info() const { return info_; }

 private:
  nbt::app::CarData car_;
  bool granted_;
  uint64_t seq_[kCdsCount];
  bool seen_[kCdsCount];
  char last_[kCdsCount][208];
  uint64_t last_change_ms_;
  uint64_t next_poll_ms_;
  CdsVehicleInfo info_;
};

}  // namespace hs

#endif
