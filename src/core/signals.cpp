// SPDX-License-Identifier: MPL-2.0
#include "core/signals.hpp"

#include <string.h>

namespace hs {

namespace {

#define N kNoLimit
/* Thresholds are deliberately generic and conservative: guidance for a
 * healthy road car, not a BMW specification (docs/data-catalog.md says where
 * each comes from). Electrical limits depend on the engine state and live in
 * health.cpp; the ones here are only the absolute extremes. */
const SignalDef kDefs[kSignalCount] = {
    // key               system           quantity       dec ess   lo     hi      wlo   whi    clo   chi  period
    {"rpm",              kSysEngine,      kQRpm,          0, true,  0,     5000,   N,    N,     N,    N,    500},
    {"load",             kSysEngine,      kQPercent,      0, true,  0,     100,    N,    N,     N,    N,    1000},
    {"torque",           kSysEngine,      kQTorque,       0, false, -100,  700,    N,    N,     N,    N,    1000},
    {"pedal",            kSysEngine,      kQPercent,      0, false, 0,     100,    N,    N,     N,    N,    1000},
    {"engine_runtime",   kSysEngine,      kQTime,         0, false, 0,     86400,  N,    N,     N,    N,    10000},
    {"engine_state",     kSysEngine,      kQState,        0, true,  0,     1,      N,    N,     N,    N,    2000},
    {"coolant",          kSysCooling,     kQTemp,         0, true,  -40,   130,    N,    112,   N,    120,  2000},
    {"oil_temp",         kSysLubrication, kQTemp,         0, true,  -40,   150,    N,    135,   N,    145,  2000},
    {"intake_air",       kSysAirBoost,    kQTemp,         0, false, -40,   100,    N,    70,    N,    85,   2000},
    {"map",              kSysAirBoost,    kQPressure,     0, false, 0,     350,    N,    N,     N,    N,    500},
    {"baro",             kSysAirBoost,    kQPressure,     1, false, 60,    110,    N,    N,     N,    N,    10000},
    {"boost",            kSysAirBoost,    kQPressure,     0, true,  -50,   250,    N,    N,     N,    N,    500},
    {"boost_target",     kSysAirBoost,    kQPressure,     0, false, -50,   250,    N,    N,     N,    N,    1000},
    {"maf",              kSysAirBoost,    kQMassFlow,     1, false, 0,     300,    N,    N,     N,    N,    1000},
    {"egr_cmd",          kSysAirBoost,    kQPercent,      0, false, 0,     100,    N,    N,     N,    N,    2000},
    {"rail_pressure",    kSysFuel,        kQPressureHi,   0, false, 0,     220000, N,    N,     N,    N,    1000},
    {"fuel_rate",        kSysFuel,        kQFuelRate,     1, false, 0,     60,     N,    N,     N,    N,    1000},
    {"fuel_level",       kSysFuel,        kQPercent,      0, true,  0,     100,    10,   N,     N,    N,    10000},
    {"fuel_litres",      kSysFuel,        kQVolume,       0, true,  0,     100,    N,    N,     N,    N,    10000},
    {"range",            kSysFuel,        kQDistance,     0, true,  0,     1500,   50,   N,     N,    N,    10000},
    {"avg_consumption",  kSysFuel,        kQConsumption,  1, false, 0,     30,     N,    N,     N,    N,    10000},
    {"module_voltage",   kSysElectrical,  kQVoltage,      2, true,  8,     16,     N,    N,     11.5, 15.8, 2000},
    {"battery_charge",   kSysElectrical,  kQPercent,      0, true,  0,     100,    50,   N,     30,   N,    10000},
    {"battery_soh",      kSysElectrical,  kQPercent,      0, false, 0,     100,    60,   N,     40,   N,    30000},
    {"battery_current",  kSysElectrical,  kQCurrent,      1, false, -200,  200,    N,    N,     N,    N,    2000},
    {"egt",              kSysExhaust,     kQTemp,         0, false, -40,   1000,   N,    850,   N,    950,  1000},
    {"dpf_dp",           kSysExhaust,     kQPressure,     2, false, -5,    60,     N,    N,     N,    N,    2000},
    {"dpf_in",           kSysExhaust,     kQTemp,         0, false, -40,   900,    N,    N,     N,    N,    2000},
    {"dpf_out",          kSysExhaust,     kQTemp,         0, false, -40,   900,    N,    N,     N,    N,    2000},
    {"dpf_soot",         kSysExhaust,     kQMass,         1, false, 0,     60,     N,    N,     N,    N,    10000},
    {"dpf_since",        kSysExhaust,     kQDistance,     0, false, 0,     3000,   N,    N,     N,    N,    10000},
    {"dpf_avg",          kSysExhaust,     kQDistance,     0, false, 0,     3000,   N,    N,     N,    N,    30000},
    {"adblue_level",     kSysScr,     kQPercent,      0, false, 0,     100,    15,   N,     5,    N,    30000},
    {"speed",            kSysDrivetrain,  kQSpeed,        0, true,  0,     260,    N,    N,     N,    N,    500},
    {"gear",             kSysDrivetrain,  kQState,        0, true,  0,     8,      N,    N,     N,    N,    1000},
    {"gearbox_oil",      kSysDrivetrain,  kQTemp,         0, false, -40,   150,    N,    125,   N,    135,  5000},
    {"tpms",             kSysChassis,     kQState,        0, true,  0,     255,    N,    N,     N,    N,    10000},
    {"park_brake",       kSysChassis,     kQState,        0, true,  0,     1,      N,    N,     N,    N,    5000},
    {"ambient",          kSysClimate,     kQTemp,         1, true,  -40,   60,     N,    N,     N,    N,    10000},
    {"odometer",         kSysVehicle,     kQDistance,     0, true,  0,     999999, N,    N,     N,    N,    30000},
    {"mil",              kSysVehicle,     kQState,        0, true,  0,     1,      N,    N,     N,    N,    10000},
    {"obd_dtc_count",    kSysVehicle,     kQCount,        0, true,  0,     127,    N,    N,     N,    N,    10000},
    {"dist_mil",         kSysVehicle,     kQDistance,     0, false, 0,     65535,  N,    N,     N,    N,    30000},
    {"dist_clear",       kSysVehicle,     kQDistance,     0, false, 0,     65535,  N,    N,     N,    N,    30000},
    {"day_night",        kSysVehicle,     kQState,        0, true,  0,     3,      N,    N,     N,    N,    10000},
    {"adblue_temp",      kSysScr,         kQTemp,         0, false, -40,   80,     N,    N,     N,    N,    10000},
    {"adblue_pressure",  kSysScr,         kQPressureHi,   1, false, 0,     1000,   N,    N,     N,    N,    2000},
    {"adblue_heater",    kSysScr,         kQState,        0, false, 0,     1,      N,    N,     N,    N,    5000},
    {"adblue_range",     kSysScr,         kQDistance,     0, false, 0,     20000,  N,    N,     N,    N,    30000},
    {"nox_up",           kSysScr,         kQPpm,          0, false, 0,     1500,   N,    N,     N,    N,    2000},
    {"nox_down",         kSysScr,         kQPpm,          0, false, 0,     1500,   N,    N,     N,    N,    2000},
    {"battery_temp",     kSysElectrical,  kQTemp,         0, false, -40,   80,     N,    N,     N,    N,    10000},
    {"battery_voltage",  kSysElectrical,  kQVoltage,      2, false, 8,     16,     N,    N,     N,    N,    2000},
    {"alternator_load",  kSysElectrical,  kQPercent,      0, false, 0,     100,    N,    N,     N,    N,    2000},
    {"dpf_load",         kSysExhaust,     kQPercent,      0, false, 0,     150,    N,    N,     N,    N,    10000},
    {"dpf_regen",        kSysExhaust,     kQState,        0, false, 0,     1,      N,    N,     N,    N,    3000},
    {"fuel_temp",        kSysFuel,        kQTemp,         0, false, -40,   120,    N,    N,     N,    N,    5000},
    {"custom0",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom1",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom2",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom3",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom4",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom5",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom6",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
    {"custom7",          kSysVehicle,     kQNone,         2, false, 0,     0,      N,    N,     N,    N,    2000},
};
#undef N

}  // namespace

const SignalDef& signal_def(int signal) {
  if (signal < 0 || signal >= kSignalCount) return kDefs[0];
  return kDefs[signal];
}

int signal_by_key(const char* key) {
  if (!key) return -1;
  for (int i = 0; i < kSignalCount; ++i) {
    if (!strcmp(kDefs[i].key, key)) return i;
  }
  return -1;
}

bool signal_is_custom(int signal) { return signal >= kCustom0 && signal < kCustom0 + kCustomCount; }

}  // namespace hs
