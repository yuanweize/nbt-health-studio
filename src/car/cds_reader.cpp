// SPDX-License-Identifier: MPL-2.0
#include "car/cds_reader.hpp"

#include <string.h>

#include "core/store.hpp"
#include "nbt/app/log.hpp"

namespace hs {

CdsReader::CdsReader() : granted_(false), last_change_ms_(0), next_poll_ms_(0) {
  memset(seq_, 0, sizeof(seq_));
  memset(seen_, 0, sizeof(seen_));
  memset(last_, 0, sizeof(last_));
  info_.fuel_type = info_.cylinders = info_.gears = -1;
}

bool CdsReader::init() {
  granted_ = car_.init();
  return granted_;
}

int CdsReader::names_with_values() const {
  int n = 0;
  for (int i = 0; i < kCdsCount; ++i) n += seen_[i] ? 1 : 0;
  return n;
}

void CdsReader::poll(Store* store, uint64_t now) {
  if (!granted_ || now < next_poll_ms_) return;
  next_poll_ms_ = now + 250;
  for (int i = 0; i < kCdsCount; ++i) {
    char value[208];
    uint64_t seq = 0;
    if (!car_.read(cds_name(i), value, sizeof(value), &seq)) continue;
    if (!seen_[i] || seq != seq_[i]) {
      if (!seen_[i]) nbt::app::log_info("car data: %s first value %s", cds_name(i), value);
      seen_[i] = true;
      seq_[i] = seq;
      memcpy(last_[i], value, sizeof(last_[i]));
      last_[i][sizeof(last_[i]) - 1] = 0;
      last_change_ms_ = now;
    }
  }
  /* Values are re-stamped while the channel lives (see the header). */
  if (!alive(now)) return;
  for (int i = 0; i < kCdsCount; ++i) {
    if (seen_[i]) cds_decode(i, last_[i], store, now, &info_);
  }
}

}  // namespace hs
