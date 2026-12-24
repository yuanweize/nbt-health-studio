// SPDX-License-Identifier: MPL-2.0
/* The standard engine values (SAE J1979 / ISO 15031-5 "PIDs"): which ones
 * Health Studio asks for, how a reply decodes into signals, and the support
 * bitmaps that say which ones an engine computer has. The same bytes arrive
 * as UDS `22 F4xx` (data after the identifier) or OBD mode 01 (`41 xx` then
 * the data). Formulas are the public SAE ones; nothing manufacturer specific. */
#ifndef HS_CORE_OBD_HPP
#define HS_CORE_OBD_HPP

#include <stddef.h>
#include <stdint.h>

namespace hs {

class Store;

/* Pids the support bitmaps report: 256 bits, bit `pid` set when supported. */
struct PidSet {
  uint8_t bits[32];
  bool has(uint8_t pid) const { return bits[pid >> 3] & (0x80 >> (pid & 7)); }
  void add(uint8_t pid) { bits[pid >> 3] |= static_cast<uint8_t>(0x80 >> (pid & 7)); }
  void clear();
  int count() const;
};

/* A support bitmap reply for `base` (0x00, 0x20 ... 0xE0): 4 bytes, bit 7 of
 * the first byte is pid base+1. Adds the pids; returns whether the next
 * bitmap (base + 0x20) is listed as supported. */
bool obd_parse_support(uint8_t base, const uint8_t* data, size_t size, PidSet* out);

/* A pid Health Studio reads, with its rate class. */
struct PidInfo {
  uint8_t pid;
  uint8_t bytes;  // data bytes expected (minimum)
  bool fast;      // every cycle, else in turn
  bool driving;   // also asked while the car moves (low-impact set)
};
const PidInfo* obd_wanted(size_t* count);
const PidInfo* obd_info(uint8_t pid);

/* Context a decode needs from earlier replies. */
struct ObdContext {
  float baro_kpa;          // 0: unknown (101.3 assumed, marked estimated)
  float reference_torque;  // pid 0x63, 0: unknown
};

/* Decodes the data of `pid` into the store. Returns how many signals it set
 * (0: the data was too short or carried nothing usable). */
int obd_decode(uint8_t pid, const uint8_t* data, size_t size, ObdContext* ctx, Store* store,
               int source, uint64_t now_ms);

/* The signals a pid feeds, for marking them unsupported; up to 4, returns the count. */
int obd_signals(uint8_t pid, int out[4]);

}  // namespace hs

#endif
