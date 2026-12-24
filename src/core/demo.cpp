// SPDX-License-Identifier: MPL-2.0
#include "core/demo.hpp"

#include <math.h>

#include "core/signals.hpp"
#include "core/store.hpp"

namespace hs {

namespace {

/* A small deterministic noise, the same at the same time. */
float noise(uint64_t t, uint32_t seed) {
  uint32_t x = static_cast<uint32_t>(t / 100) * 2654435761u ^ seed * 40503u;
  x ^= x >> 13;
  x *= 0x5bd1e995u;
  x ^= x >> 15;
  return (static_cast<float>(x & 0xFFFF) / 65535.0f) - 0.5f;
}

float ramp(float x, float x0, float x1) {
  if (x <= x0) return 0;
  if (x >= x1) return 1;
  return (x - x0) / (x1 - x0);
}

}  // namespace

void demo_step(Store* st, uint64_t t_ms, uint64_t now, int scenario) {
  if (scenario == kDemoNoData) return;
  if (scenario == kDemoStale && t_ms > 30000) return;
  const uint64_t loop = scenario == kDemoParked ? t_ms % 30000 : t_ms % kDemoLoopMs;
  const float t = loop / 1000.0f;       // s in the loop
  const float total = t_ms / 1000.0f;   // s since the start (warm-up)
  const bool parked = t < 40 || t >= 560;
  const bool motorway = t >= 200 && t < 480;
  /* A regeneration: hot from 400 s to 500 s; the DDE's counter goes back at
   * 490 s, as it does when one completes. */
  const bool regen = t >= 400 && t < 500;

  float speed = 0;
  if (!parked) {
    if (motorway) {
      speed = 118 + 10 * sinf(t / 23.0f) + 2 * noise(loop, 1);
      if (t < 215) speed = 50 + (t - 200) * 4.5f;
    } else {
      /* Town: stop and go. */
      const float phase = fmodf(t, 40.0f);
      speed = phase < 6 ? phase * 7.0f : phase < 28 ? 42 + 6 * sinf(t / 5.0f) : phase < 34 ? (34 - phase) * 7.0f : 0;
    }
    if (speed < 0) speed = 0;
  }
  const float accel = motorway ? 0.25f + 0.15f * sinf(t / 7.0f) : (fmodf(t, 40.0f) < 8 ? 0.55f : 0.12f);
  const float load = parked ? 14 + 2 * noise(loop, 2) : speed < 1 ? 16 : 20 + 70 * accel + 5 * noise(loop, 3);
  const int gear = speed < 1 ? 0 : speed < 18 ? 1 : speed < 30 ? 2 : speed < 45 ? 3 : speed < 60 ? 4 : speed < 80 ? 5 : speed < 100 ? 6 : speed < 115 ? 7 : 8;
  static const float kRatio[9] = {0, 4.7f, 3.1f, 2.1f, 1.67f, 1.29f, 1.0f, 0.84f, 0.67f};
  float rpm = parked || speed < 1 ? 760 + 15 * noise(loop, 4) : speed * kRatio[gear] * 2.65f * 9.5f + 900;
  if (rpm > 4200) rpm = 4200;
  if (speed > 1 && rpm < 1100) rpm = 1100 + 40 * noise(loop, 5);

  const float warm = ramp(total, 0, 420);
  const float coolant = 18 + 70 * warm + (motorway ? 3 : 0) + 0.6f * noise(loop, 6);
  const float oil = 16 + 82 * ramp(total, 30, 700) + (motorway ? 8 : 0) + 0.5f * noise(loop, 7);
  const float baro = 99.6f;
  const float boost_target = load < 30 ? 15 + load : 30 + load * 1.6f;
  const float boost = boost_target * (0.93f + 0.04f * noise(loop, 8)) - (accel > 0.5f ? 8 : 0);
  const float map = baro + boost;
  float voltage = 14.15f + 0.12f * noise(loop, 9);
  if (scenario == kDemoWarning) voltage = 12.05f + 0.08f * noise(loop, 10);
  /* Intelligent alternator control: long low-voltage phases while pulling, charging on overrun. */
  if (motorway && fmodf(t, 150.0f) < 50 && scenario != kDemoWarning) voltage = 12.72f + 0.04f * noise(loop, 11);
  const float egt = regen ? 610 + 25 * noise(loop, 11) : 180 + load * 4.4f + 10 * noise(loop, 12);
  const float dpf_in = regen ? 590 + 20 * noise(loop, 13) : egt * 0.82f;
  const float fuel_rate = parked ? 0.9f : 1.2f + load * 0.16f;
  const float odo = scenario == kDemoParked ? 186420.0f
                                             : 186420.0f + static_cast<float>(t_ms) / 3600000.0f * 62.0f;  // ~62 km/h
  const float dpf_since = t < 490 ? 512 + t * 0.03f : (t - 490) * 0.02f;
  const float dpf_load = t < 490 ? 78 + t * 0.04f : 4 + (t - 490) * 0.01f;

  const Source cds = kSrcDemo, uds = kSrcDemo;
  st->set(kSpeed, speed, cds, now);
  st->set(kRpm, rpm, cds, now);
  st->set(kGear, static_cast<float>(gear), cds, now);
  st->set(kCoolant, coolant, cds, now);
  st->set(kOilTemp, oil, cds, now);
  st->set(kEngineState, 1, cds, now);
  st->set(kTorque, load * 5.6f, cds, now);
  st->set(kFuelLitres, 48.0f - t * 0.006f, cds, now);
  st->set(kRange, 690.0f - t * 0.1f, cds, now);
  st->set(kBatteryCharge, scenario == kDemoWarning ? 46 : 81, cds, now);
  st->set(kAmbient, 7.5f, cds, now);
  st->set(kOdometer, odo, cds, now);
  st->set(kParkBrake, parked ? 1 : 0, cds, now);
  st->set(kAvgConsumption, 6.9f, cds, now);
  st->set(kTpmsStatus, 0, cds, now);
  st->set(kDayNight, 0, cds, now);
  if (scenario == kDemoCarData) return;

  st->set(kLoad, load, uds, now);
  st->set(kPedal, parked ? 0 : accel * 100, uds, now);
  st->set(kEngineRuntime, total, uds, now);
  st->set(kIntakeAir, 24 + load * 0.15f, uds, now);
  st->set(kMap, map, uds, now);
  st->set(kBaro, baro, uds, now);
  st->set(kBoost, boost, uds, now);
  st->set(kBoostTarget, boost_target, uds, now);
  st->set(kMaf, 12 + load * 1.9f, uds, now);
  st->set(kEgrCmd, load < 40 ? 35 - load * 0.5f : 0, uds, now);
  st->set(kRailPressure, 28000 + load * 1350, uds, now);
  st->set(kFuelRate, fuel_rate, uds, now);
  st->set(kFuelLevelPct, 68.0f - t * 0.008f, uds, now);
  st->set(kModuleVoltage, voltage, uds, now);
  st->set(kEgt, egt, uds, now);
  st->set(kDpfDeltaP, regen ? 4.1f : 2.2f + load * 0.06f, uds, now);
  st->set(kDpfInTemp, dpf_in, uds, now);
  st->set(kDpfOutTemp, dpf_in - 25, uds, now);
  st->set(kDpfSinceRegen, dpf_since, uds, now);
  st->set(kDpfAvgRegen, 468, uds, now);
  st->set(kGearboxOil, 20 + 60 * ramp(total, 60, 900), uds, now);
  st->set(kMil, scenario == kDemoWarning ? 1 : 0, uds, now);
  st->set(kObdDtcCount, scenario == kDemoWarning ? 2 : 0, uds, now);
  st->set(kDistSinceClear, 3124, uds, now);
  st->set(kDistMil, scenario == kDemoWarning ? 37 : 0, uds, now);
  if (!demo_has_definitions(scenario)) {
    /* As an EU car's support bitmap would say: no AdBlue standard PIDs. */
    if (scenario == kDemoStandard) st->unsupported(kAdblueLevel, kSrcObdMode01);
    return;
  }

  /* Values only definition files give (the battery sensor, SCR, DPF load):
   * shown in the demo so the panels can be seen; on a car they need an
   * owner-verified definition file (docs/data-catalog.md). */
  const float current = scenario == kDemoWarning ? -6.5f : parked ? 3.2f : voltage < 13.0f ? -0.4f : 11.0f + 2 * noise(loop, 14);
  st->set(kBatteryCurrent, current, uds, now);
  st->set(kBatteryVoltage, voltage - 0.08f, uds, now);
  st->set(kBatterySoh, scenario == kDemoWarning ? 58 : 84, uds, now);
  st->set(kBatteryTemp, 9 + 10 * warm, uds, now);
  st->set(kAlternatorLoad, current > 2 ? 38 + 8 * noise(loop, 15) : 6, uds, now);
  st->set(kDpfLoad, dpf_load, uds, now);
  st->set(kFuelTemp, 12 + 30 * warm, uds, now);
  st->set(kAdblueLevel, scenario == kDemoWarning ? 12 : 63, uds, now);
  st->set(kAdblueRange, scenario == kDemoWarning ? 1800 : 6100, uds, now);
  st->set(kAdblueTemp, 6 + 14 * warm, uds, now);
  st->set(kAdbluePressure, coolant > 40 ? 495 + 8 * noise(loop, 16) : 0, uds, now);
  st->set(kAdblueHeater, 0, uds, now);  // 7.5 degC outside: the tank heater stays off
  st->set(kNoxUp, 180 + load * 3.2f + 10 * noise(loop, 17), uds, now);
  st->set(kNoxDown, coolant > 60 ? 12 + 4 * noise(loop, 18) : 160, uds, now);
}

bool demo_has_definitions(int scenario) {
  return scenario != kDemoStandard && scenario != kDemoCarData && scenario != kDemoNoData;
}

int demo_faults(int scenario, Dtc* out, int cap) {
  if (scenario == kDemoNoData || scenario == kDemoCarData || cap < 3) return 0;
  int n = 0;
  if (scenario == kDemoWarning) {
    out[n++] = Dtc{kDtcObdStored, 0x12, 0x0401, 0};   // P0401
    out[n++] = Dtc{kDtcObdPending, 0x12, 0x2463, 0};  // P2463
  }
  out[n++] = Dtc{kDtcUnit, 0x29, 0x480A2Bu, kDtcConfirmed | kDtcNotCompletedThisCycle};  // history entry
  return n;
}

}  // namespace hs
