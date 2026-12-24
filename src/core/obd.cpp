// SPDX-License-Identifier: MPL-2.0
#include "core/obd.hpp"

#include <string.h>

#include "core/signals.hpp"
#include "core/store.hpp"

namespace hs {

void PidSet::clear() { memset(bits, 0, sizeof(bits)); }

int PidSet::count() const {
  int n = 0;
  for (int i = 1; i < 256; ++i) n += has(static_cast<uint8_t>(i)) ? 1 : 0;
  return n;
}

bool obd_parse_support(uint8_t base, const uint8_t* data, size_t size, PidSet* out) {
  if (size < 4) return false;
  for (int i = 0; i < 32; ++i) {
    if (data[i >> 3] & (0x80 >> (i & 7))) out->add(static_cast<uint8_t>(base + i + 1));
  }
  return (data[3] & 0x01) != 0;
}

namespace {

/* fast: each cycle; driving: also while moving. The set while driving is
 * small on purpose: a few requests a second (docs/architecture.md,
 * "Bus etiquette"). */
const PidInfo kWanted[] = {
    {0x0C, 2, true, true},    // engine speed
    {0x0D, 1, true, true},    // vehicle speed
    {0x04, 1, true, true},    // calculated load
    {0x0B, 1, true, true},    // intake manifold absolute pressure
    {0x70, 5, true, false},   // boost pressure control (diesel)
    {0x62, 1, false, false},  // actual engine torque, %
    {0x05, 1, false, true},   // coolant temperature
    {0x5C, 1, false, true},   // oil temperature
    {0x42, 2, false, true},   // control module voltage
    {0x0F, 1, false, false},  // intake air temperature
    {0x33, 1, false, false},  // barometric pressure
    {0x10, 2, false, false},  // air flow (MAF)
    {0x23, 2, false, false},  // fuel rail gauge pressure (diesel)
    {0x5E, 2, false, false},  // engine fuel rate
    {0x2F, 1, false, true},   // fuel tank level
    {0x46, 1, false, false},  // ambient air temperature
    {0x49, 1, false, false},  // accelerator pedal position D
    {0x2C, 1, false, false},  // commanded EGR
    {0x78, 3, false, false},  // exhaust gas temperature bank 1
    {0x7A, 3, false, false},  // DPF bank 1 pressures
    {0x7C, 3, false, false},  // DPF bank 1 temperatures
    {0x01, 4, false, true},   // monitor status: MIL, DTC count
    {0x1F, 2, false, false},  // run time since engine start
    {0x21, 2, false, false},  // distance with MIL on
    {0x31, 2, false, false},  // distance since codes cleared
    {0x63, 2, false, false},  // engine reference torque
    /* SCR (AdBlue) tank level, where an engine computer offers these newer
     * standard values (rare on EU cars: the support bitmaps decide). Only
     * the level byte is decoded: it is the one byte whose formula the public
     * PID table gives (0x85 byte F, 0x9B byte D: 100/255 %). */
    {0x85, 10, false, false}, // NOx reagent system
    {0x9B, 4, false, false},  // diesel exhaust fluid sensor data
};

inline float u16(const uint8_t* d) { return static_cast<float>(d[0] << 8 | d[1]); }
inline float s16(const uint8_t* d) { return static_cast<float>(static_cast<int16_t>(d[0] << 8 | d[1])); }

}  // namespace

const PidInfo* obd_wanted(size_t* count) {
  *count = sizeof(kWanted) / sizeof(kWanted[0]);
  return kWanted;
}

const PidInfo* obd_info(uint8_t pid) {
  for (size_t i = 0; i < sizeof(kWanted) / sizeof(kWanted[0]); ++i) {
    if (kWanted[i].pid == pid) return &kWanted[i];
  }
  return NULL;
}

int obd_signals(uint8_t pid, int out[4]) {
  switch (pid) {
    case 0x0C: out[0] = kRpm; return 1;
    case 0x0D: out[0] = kSpeed; return 1;
    case 0x04: out[0] = kLoad; return 1;
    case 0x0B: out[0] = kMap; return 1;
    case 0x70: out[0] = kBoostTarget; out[1] = kMap; return 2;
    case 0x62: out[0] = kTorque; return 1;
    case 0x05: out[0] = kCoolant; return 1;
    case 0x5C: out[0] = kOilTemp; return 1;
    case 0x42: out[0] = kModuleVoltage; return 1;
    case 0x0F: out[0] = kIntakeAir; return 1;
    case 0x33: out[0] = kBaro; return 1;
    case 0x10: out[0] = kMaf; return 1;
    case 0x23: out[0] = kRailPressure; return 1;
    case 0x5E: out[0] = kFuelRate; return 1;
    case 0x2F: out[0] = kFuelLevelPct; return 1;
    case 0x46: out[0] = kAmbient; return 1;
    case 0x49: out[0] = kPedal; return 1;
    case 0x2C: out[0] = kEgrCmd; return 1;
    case 0x78: out[0] = kEgt; return 1;
    case 0x7A: out[0] = kDpfDeltaP; return 1;
    case 0x7C: out[0] = kDpfInTemp; out[1] = kDpfOutTemp; return 2;
    case 0x01: out[0] = kMil; out[1] = kObdDtcCount; return 2;
    case 0x1F: out[0] = kEngineRuntime; return 1;
    case 0x21: out[0] = kDistMil; return 1;
    case 0x31: out[0] = kDistSinceClear; return 1;
    case 0x85:
    case 0x9B: out[0] = kAdblueLevel; return 1;
    default: return 0;
  }
}

int obd_decode(uint8_t pid, const uint8_t* d, size_t n, ObdContext* ctx, Store* st, int source,
               uint64_t now) {
  const Source src = static_cast<Source>(source);
  const PidInfo* info = obd_info(pid);
  if (!info || n < info->bytes) return 0;
  const float baro = ctx->baro_kpa > 0 ? ctx->baro_kpa : 101.3f;
  const bool baro_known = ctx->baro_kpa > 0;
  switch (pid) {
    case 0x0C: st->set(kRpm, u16(d) / 4.0f, src, now); return 1;
    case 0x0D: st->set(kSpeed, d[0], src, now); return 1;
    case 0x04: st->set(kLoad, d[0] * 100.0f / 255.0f, src, now); return 1;
    case 0x0B:
      st->set(kMap, d[0], src, now);
      st->set(kBoost, d[0] - baro, kSrcDerived, now, !baro_known);
      return 2;
    case 0x70: {
      /* A: which of the four values follow; B-C commanded boost A, D-E actual
       * boost A, 1/32 kPa absolute each. */
      int k = 0;
      if (d[0] & 0x01) {
        st->set(kBoostTarget, u16(d + 1) / 32.0f - baro, kSrcDerived, now, !baro_known);
        ++k;
      }
      if ((d[0] & 0x02) && n >= 5) {
        const float map = u16(d + 3) / 32.0f;
        st->set(kMap, map, src, now);
        st->set(kBoost, map - baro, kSrcDerived, now, !baro_known);
        k += 2;
      }
      return k;
    }
    case 0x62: {
      const float pct = d[0] - 125.0f;
      if (ctx->reference_torque > 0) {
        st->set(kTorque, pct * ctx->reference_torque / 100.0f, kSrcDerived, now);
        return 1;
      }
      return 0;
    }
    case 0x05: st->set(kCoolant, d[0] - 40.0f, src, now); return 1;
    case 0x5C: st->set(kOilTemp, d[0] - 40.0f, src, now); return 1;
    case 0x42: st->set(kModuleVoltage, u16(d) / 1000.0f, src, now); return 1;
    case 0x0F: st->set(kIntakeAir, d[0] - 40.0f, src, now); return 1;
    case 0x33:
      ctx->baro_kpa = d[0];
      st->set(kBaro, d[0], src, now);
      return 1;
    case 0x10: st->set(kMaf, u16(d) / 100.0f, src, now); return 1;
    case 0x23: st->set(kRailPressure, u16(d) * 10.0f, src, now); return 1;
    case 0x5E: st->set(kFuelRate, u16(d) / 20.0f, src, now); return 1;
    case 0x2F: st->set(kFuelLevelPct, d[0] * 100.0f / 255.0f, src, now); return 1;
    case 0x46: st->set(kAmbient, d[0] - 40.0f, src, now); return 1;
    case 0x49: st->set(kPedal, d[0] * 100.0f / 255.0f, src, now); return 1;
    case 0x2C: st->set(kEgrCmd, d[0] * 100.0f / 255.0f, src, now); return 1;
    case 0x78:
      /* A: sensors 1-4 present; then 2 bytes each, 1/10 degC - 40. The first
       * present sensor is shown (on most diesels before the turbine). */
      for (int i = 0; i < 4; ++i) {
        if ((d[0] & (1 << i)) && n >= static_cast<size_t>(3 + 2 * i)) {
          st->set(kEgt, u16(d + 1 + 2 * i) / 10.0f - 40.0f, src, now);
          return 1;
        }
      }
      return 0;
    case 0x7A:
      /* A: delta, inlet, outlet present; delta pressure B-C, signed 1/100 kPa. */
      if (d[0] & 0x01) {
        st->set(kDpfDeltaP, s16(d + 1) / 100.0f, src, now);
        return 1;
      }
      return 0;
    case 0x7C: {
      int k = 0;
      if (d[0] & 0x01) {
        st->set(kDpfInTemp, u16(d + 1) / 10.0f - 40.0f, src, now);
        ++k;
      }
      if ((d[0] & 0x02) && n >= 5) {
        st->set(kDpfOutTemp, u16(d + 3) / 10.0f - 40.0f, src, now);
        ++k;
      }
      return k;
    }
    case 0x01:
      st->set(kMil, (d[0] & 0x80) ? 1.0f : 0.0f, src, now);
      st->set(kObdDtcCount, d[0] & 0x7F, src, now);
      return 2;
    case 0x1F: st->set(kEngineRuntime, u16(d), src, now); return 1;
    case 0x21: st->set(kDistMil, u16(d), src, now); return 1;
    case 0x31: st->set(kDistSinceClear, u16(d), src, now); return 1;
    case 0x63:
      ctx->reference_torque = u16(d);
      return 0;
    case 0x85: st->set(kAdblueLevel, d[5] * 100.0f / 255.0f, src, now); return 1;
    case 0x9B: st->set(kAdblueLevel, d[3] * 100.0f / 255.0f, src, now); return 1;
    default: return 0;
  }
}

}  // namespace hs
