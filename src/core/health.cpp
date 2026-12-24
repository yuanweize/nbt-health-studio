// SPDX-License-Identifier: MPL-2.0
#include "core/health.hpp"

#include <string.h>

namespace hs {

namespace {

const uint32_t kParkedAfterMs = 2000;      // standing still this long: parked
const uint32_t kColdAfterMs = 20u * 60000; // running this long and still cold
const uint32_t kBoostShortMs = 8000;       // boost short of target this long

/* Each system's key values: the slots coverage is measured on, each with up
 * to two alternatives (either counts). Chosen as what a technician would
 * look at first for that system (docs/data-catalog.md, "Coverage"). */
const int8_t kKeys[kSysCount][5][2] = {
    /* Engine */      {{kRpm, -1}, {kLoad, kTorque}, {-1, -1}, {-1, -1}, {-1, -1}},
    /* Cooling */     {{kCoolant, -1}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
    /* Lubrication */ {{kOilTemp, -1}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
    /* Air & boost */ {{kBoost, kMap}, {kBoostTarget, -1}, {kIntakeAir, -1}, {kMaf, -1}, {-1, -1}},
    /* Fuel */        {{kFuelLitres, kFuelLevelPct}, {kRailPressure, -1}, {kFuelRate, -1}, {-1, -1}, {-1, -1}},
    /* Electrical */  {{kModuleVoltage, kBatteryVoltage}, {kBatteryCharge, -1}, {kBatteryCurrent, -1}, {kBatterySoh, -1}, {-1, -1}},
    /* Exhaust */     {{kEgt, kDpfInTemp}, {kDpfDeltaP, kDpfLoad}, {kDpfSinceRegen, kDpfSoot}, {-1, -1}, {-1, -1}},
    /* Drivetrain */  {{kSpeed, -1}, {kGear, -1}, {kGearboxOil, -1}, {-1, -1}, {-1, -1}},
    /* Chassis */     {{kTpmsStatus, -1}, {kParkBrake, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
    /* Climate */     {{kAmbient, -1}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
    /* Vehicle */     {{kMil, kObdDtcCount}, {kOdometer, -1}, {-1, -1}, {-1, -1}, {-1, -1}},
    /* SCR */         {{kAdblueLevel, kAdblueRange}, {kAdblueTemp, -1}, {kAdbluePressure, kAdblueHeater}, {kNoxDown, kNoxUp}, {-1, -1}},
};

/* Values no built-in source gives: only a definition file (or the demo). */
bool definition_only(int sig) {
  switch (sig) {
    case kAvgConsumption: case kBatterySoh: case kBatteryCurrent: case kDpfSoot: case kDayNight:
    case kAdblueTemp: case kAdbluePressure: case kAdblueHeater: case kAdblueRange: case kNoxUp: case kNoxDown:
    case kBatteryTemp: case kBatteryVoltage: case kAlternatorLoad: case kDpfLoad: case kFuelTemp:
      return true;
    default: return false;
  }
}

void raise(SystemHealth& s, Level level, Reason reason, int signal) {
  if (level > s.level) {
    s.level = static_cast<uint8_t>(level);
    s.reason = static_cast<uint8_t>(reason);
    s.signal = static_cast<int16_t>(signal);
  }
}

}  // namespace

void health_init(HealthMemory* m) { memset(m, 0, sizeof(*m)); }

Level signal_level(int signal, const Reading& r) {
  if (!fresh(r)) return kLvlUnknown;
  const SignalDef& d = signal_def(signal);
  const float v = r.value;
  if ((d.crit_hi != kNoLimit && v >= d.crit_hi) || (d.crit_lo != kNoLimit && v <= d.crit_lo)) return kLvlCrit;
  if ((d.warn_hi != kNoLimit && v >= d.warn_hi) || (d.warn_lo != kNoLimit && v <= d.warn_lo)) return kLvlWarn;
  return kLvlOk;
}

void health_evaluate(const HealthInput& in, HealthMemory* m, HealthReport* out) {
  const Snapshot& s = *in.snap;
  const uint64_t now = s.now_ms;
  memset(out, 0, sizeof(*out));
  out->worst_system = -1;

  /* Drive state: from a fresh speed only. Unknown speed is never "parked". */
  const Reading& speed = s.r[kSpeed];
  if (fresh(speed)) {
    if (speed.value >= 3.0f) {
      m->drive = kDriveMoving;
      m->parked_since_ms = 0;
    } else if (speed.value < 1.0f) {
      if (!m->parked_since_ms) m->parked_since_ms = now ? now : 1;
      if (now - m->parked_since_ms >= kParkedAfterMs) m->drive = kDriveParked;
    }
    if (m->drive == kDriveUnknown && speed.value >= 1.0f) m->drive = kDriveMoving;
  } else {
    m->drive = kDriveUnknown;
    m->parked_since_ms = 0;
  }
  out->drive = m->drive;

  /* Engine running: rpm first, else iDrive's engine state. */
  const Reading& rpm = s.r[kRpm];
  if (fresh(rpm)) {
    out->engine_known = true;
    out->engine_running = rpm.value > 300.0f;
  } else if (fresh(s.r[kEngineState])) {
    out->engine_known = true;
    out->engine_running = s.r[kEngineState].value > 0.5f;
  }
  if (out->engine_running) {
    if (!m->engine_on_since_ms) m->engine_on_since_ms = now ? now : 1;
  } else if (out->engine_known) {
    m->engine_on_since_ms = 0;
  }

  /* Each system: counts, then the catalog's thresholds. */
  for (int i = 0; i < kSignalCount; ++i) {
    if (signal_is_custom(i)) continue;
    const SignalDef& d = signal_def(i);
    SystemHealth& sh = out->sys[d.system];
    const Reading& r = s.r[i];
    if (r.quality == kQualUnsupported) continue;
    ++sh.total;
    if (!fresh(r)) continue;
    ++sh.live;
    if (i == kModuleVoltage || i == kBatteryVoltage || i == kBatteryCharge) continue;  // context below
    const Level l = signal_level(i, r);
    if (l == kLvlCrit) {
      raise(sh, kLvlCrit, kRsnCritical, i);
    } else if (l == kLvlWarn) {
      const bool low = d.warn_lo != kNoLimit && r.value <= d.warn_lo;
      /* A low fuel level or range is a notice, not a fault. */
      const bool notice = i == kFuelLevelPct || i == kRange || i == kAdblueLevel;
      raise(sh, notice ? kLvlInfo : kLvlWarn, low ? kRsnBelowGuidance : kRsnAboveGuidance, i);
    } else {
      raise(sh, kLvlOk, kRsnNormal, -1);
    }
  }

  /* Electrical: the voltage at the engine computer means different things
   * with the engine running (charging; BMW's regenerative charging lets it
   * fall to about 12.5 V at times) and at rest (the battery itself). */
  {
    SystemHealth& e = out->sys[kSysElectrical];
    /* At the engine computer, else the battery sensor's own (definition file). */
    const Reading& v = fresh(s.r[kModuleVoltage]) ? s.r[kModuleVoltage] : s.r[kBatteryVoltage];
    if (fresh(v)) {
      const float u = v.value;
      const int vs = fresh(s.r[kModuleVoltage]) ? kModuleVoltage : kBatteryVoltage;
      if (u <= 11.5f || u >= 15.8f) {
        raise(e, kLvlCrit, kRsnCritical, vs);
      } else if (out->engine_known && out->engine_running) {
        if (u < 12.2f) raise(e, kLvlWarn, kRsnVoltLowRunning, vs);
        else if (u > 15.3f) raise(e, kLvlWarn, kRsnVoltHighRunning, vs);
        else raise(e, kLvlOk, kRsnNormal, -1);
      } else if (out->engine_known) {
        if (u < 12.2f) raise(e, kLvlWarn, kRsnVoltLowRest, vs);
        else raise(e, kLvlOk, kRsnNormal, -1);
      } else {
        raise(e, kLvlOk, kRsnNormal, -1);
      }
    }
    const Reading& c = s.r[kBatteryCharge];
    if (fresh(c)) {
      const Level l = signal_level(kBatteryCharge, c);
      if (l == kLvlCrit) raise(e, kLvlWarn, kRsnBatteryLowRest, kBatteryCharge);
      else if (l == kLvlWarn) raise(e, kLvlInfo, kRsnBatteryLowRest, kBatteryCharge);
      else raise(e, kLvlOk, kRsnNormal, -1);
    }
  }

  /* Cooling: still cold after a long run (a thermostat stuck open is the
   * usual cause; ambient below -10 degC excuses it). */
  {
    const Reading& c = s.r[kCoolant];
    const Reading& amb = s.r[kAmbient];
    const bool cold_weather = fresh(amb) && amb.value < -10.0f;
    if (fresh(c) && out->engine_running && m->engine_on_since_ms && !cold_weather &&
        now - m->engine_on_since_ms > kColdAfterMs && c.value < 60.0f) {
      raise(out->sys[kSysCooling], kLvlInfo, kRsnColdLong, kCoolant);
    }
  }

  /* Boost: well short of the engine computer's own target under load for a
   * while. A heuristic, said so on screen. */
  {
    const Reading& b = s.r[kBoost];
    const Reading& t = s.r[kBoostTarget];
    const Reading& load = s.r[kLoad];
    const bool short_now = fresh(b) && fresh(t) && fresh(load) && load.value > 70.0f && t.value > 50.0f &&
                           t.value - b.value > 40.0f;
    if (short_now) {
      if (!m->boost_short_since_ms) m->boost_short_since_ms = now ? now : 1;
      if (now - m->boost_short_since_ms > kBoostShortMs)
        raise(out->sys[kSysAirBoost], kLvlInfo, kRsnBoostShort, kBoost);
    } else {
      m->boost_short_since_ms = 0;
    }
  }

  /* Particulate filter: far beyond its usual distance between regenerations. */
  {
    const Reading& since = s.r[kDpfSinceRegen];
    const Reading& avg = s.r[kDpfAvgRegen];
    if (fresh(since) && fresh(avg) && avg.value > 50.0f && since.value > 2.0f * avg.value)
      raise(out->sys[kSysExhaust], kLvlInfo, kRsnRegenOverdue, kDpfSinceRegen);
  }

  /* Vehicle: the engine computer's own verdicts. */
  {
    SystemHealth& v = out->sys[kSysVehicle];
    if (fresh(s.r[kMil]) && s.r[kMil].value > 0.5f) raise(v, kLvlWarn, kRsnMil, kMil);
    if (fresh(s.r[kObdDtcCount]) && s.r[kObdDtcCount].value > 0.5f) raise(v, kLvlWarn, kRsnObdCodes, kObdDtcCount);
    if (in.unit_fault_count > 0) raise(v, kLvlInfo, kRsnUnitCodes, -1);
  }
  {
    const Reading& t = s.r[kTpmsStatus];
    if (fresh(t) && t.value > 0.5f) raise(out->sys[kSysChassis], kLvlInfo, kRsnTpms, kTpmsStatus);
  }

  /* What could not be judged, then coverage and status. */
  {
    for (int k = 0; k < kSysCount; ++k) {
      SystemHealth& sh = out->sys[k];
      sh.presence = in.caps ? in.caps->presence[k] : static_cast<uint8_t>(kPresUnknown);
      sh.evidence = in.caps ? in.caps->evidence[k] : static_cast<uint8_t>(kEvNone);
      int8_t slots[5][2];
      const int n = health_key_slots(k, slots);
      bool obtainable = false;
      for (int j = 0; j < n; ++j) {
        bool declined = true, live = false;
        for (int a = 0; a < 2 && slots[j][a] >= 0; ++a) {
          const int sig = slots[j][a];
          const Reading& r = s.r[sig];
          if (r.quality != kQualUnsupported) declined = false;
          if (fresh(r)) live = true;
          if (r.quality != kQualUnsupported &&
              (!definition_only(sig) || r.time_ms || (in.defined && in.defined[sig])))
            obtainable = true;
        }
        if (declined) continue;
        ++sh.key_total;
        if (live) ++sh.key_live;
      }
      sh.coverage = !sh.key_live ? kCovNone : sh.key_live * 10 >= sh.key_total * 6 ? kCovGood : kCovPartial;
      if (!obtainable && sh.level < kLvlOk) {
        /* Nothing here can read it: fitted means "not monitored", unknown
         * presence "not reported" (left out of the count). */
        sh.level = kLvlUnknown;
        sh.status = sh.presence == kPresFitted ? kStNotMonitored : kStNotReported;
      }
    }
  }
  for (int k = 0; k < kSysCount; ++k) {
    SystemHealth& sh = out->sys[k];
    if (sh.level == kLvlUnknown) {
      sh.signal = -1;
      if (!sh.total) {
        sh.level = kLvlAbsent;
        sh.reason = kRsnNotReported;
      } else {
        bool any_stale = false;
        for (int i = 0; i < kSignalCount; ++i) {
          if (!signal_is_custom(i) && signal_def(i).system == k && s.r[i].quality == kQualStale) any_stale = true;
        }
        sh.reason = any_stale ? kRsnStale : kRsnNoData;
      }
    }
    if (sh.level >= kLvlOk && sh.level > out->overall) {
      out->overall = sh.level;
      out->worst_system = static_cast<int8_t>(k);
    }
  }
  if (out->overall == 0) out->overall = kLvlUnknown;

  for (int k = 0; k < kSysCount; ++k) {
    SystemHealth& sh = out->sys[k];
    if (sh.presence == kPresAbsent) {
      sh.status = kStNotFitted;
      continue;
    }
    if (sh.status == kStNotMonitored) {
      sh.reason = kRsnNotMonitored;  // fitted, and nothing here can read it
    } else if (sh.status == kStNotReported) {
      sh.level = kLvlAbsent;
      sh.reason = kRsnNotReported;
    } else if (sh.level == kLvlCrit) {
      sh.status = kStCritical;
    } else if (sh.level == kLvlWarn) {
      sh.status = kStAttention;
    } else if (sh.level == kLvlInfo) {
      sh.status = kStNote;
    } else if (sh.level == kLvlOk) {
      sh.status = sh.coverage == kCovGood ? kStOk : kStPartial;
      if (sh.status == kStPartial) sh.reason = kRsnPartial;
    } else if (sh.level == kLvlAbsent) {
      sh.status = sh.presence == kPresFitted ? kStNotMonitored : kStNotReported;
      if (sh.status == kStNotMonitored) sh.reason = kRsnNotMonitored;
    } else {
      sh.status = sh.reason == kRsnStale ? kStStale : kStNoData;
    }
    if (sh.status == kStNotReported) continue;
    ++out->considered;
    if (sh.level >= kLvlInfo) ++out->findings;
    switch (sh.status) {
      case kStOk: ++out->checked; break;
      case kStPartial: ++out->partial; break;
      case kStNote:
      case kStAttention:
      case kStCritical:
        if (sh.coverage == kCovGood) ++out->checked;
        else ++out->partial;
        break;
      default: ++out->unchecked; break;
    }
  }
}

int health_key_slots(int system, int8_t (*out)[2]) {
  if (system < 0 || system >= kSysCount) return 0;
  int n = 0;
  for (int j = 0; j < 5 && kKeys[system][j][0] >= 0; ++j) {
    out[n][0] = kKeys[system][j][0];
    out[n][1] = kKeys[system][j][1];
    ++n;
  }
  return n;
}

int status_level(int status) {
  switch (status) {
    case kStCritical: return kLvlCrit;
    case kStAttention: return kLvlWarn;
    case kStNote: return kLvlInfo;
    case kStOk: return kLvlOk;
    case kStNotFitted:
    case kStNotReported: return kLvlAbsent;
    default: return kLvlUnknown;
  }
}

}  // namespace hs
