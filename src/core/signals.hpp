// SPDX-License-Identifier: MPL-2.0
/* The signal catalog: every value Health Studio knows, independent of where it
 * comes from. Each entry names its system, its physical quantity (for unit
 * conversion), the display range, generic guidance thresholds and how often a
 * source is expected to refresh it (for staleness). Nothing here says that a
 * car HAS the value: sources discover that at run time (docs/data-catalog.md).
 * Plain data, no SDK or LVGL, so it builds and tests anywhere. */
#ifndef HS_CORE_SIGNALS_HPP
#define HS_CORE_SIGNALS_HPP

#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace hs {

enum System {
  kSysEngine,
  kSysCooling,
  kSysLubrication,
  kSysAirBoost,
  kSysFuel,
  kSysElectrical,
  kSysExhaust,
  kSysDrivetrain,
  kSysChassis,
  kSysClimate,
  kSysVehicle,
  kSysScr,      // SCR / AdBlue (0.2.0; appended: system indices stay stable)
  kSysCount
};

/* Physical quantity: the base unit values are stored in (metric). */
enum Quantity {
  kQNone,       // a plain number
  kQState,      // an enumerated state (0/1, codes)
  kQRpm,        // 1/min
  kQPercent,    // %
  kQTemp,       // degC
  kQPressure,   // kPa (gauge or absolute: see the signal)
  kQPressureHi, // kPa, shown in bar (rail pressure)
  kQSpeed,      // km/h
  kQDistance,   // km
  kQVolume,     // L
  kQFuelRate,   // L/h
  kQConsumption,// L/100 km
  kQTorque,     // Nm
  kQVoltage,    // V
  kQCurrent,    // A
  kQMassFlow,   // g/s
  kQMass,       // g
  kQTime,       // s
  kQCount,      // occurrences
  kQPpm,        // parts per million (NOx)
};

/* The signals. The order is the catalog's order (data catalog, CSV columns,
 * texts): append only, never reorder, so logs stay readable. */
enum Signal {
  // Engine
  kRpm,
  kLoad,
  kTorque,
  kPedal,
  kEngineRuntime,
  kEngineState,
  // Cooling, lubrication
  kCoolant,
  kOilTemp,
  // Air and boost
  kIntakeAir,
  kMap,
  kBaro,
  kBoost,
  kBoostTarget,
  kMaf,
  kEgrCmd,
  // Fuel
  kRailPressure,
  kFuelRate,
  kFuelLevelPct,
  kFuelLitres,
  kRange,
  kAvgConsumption,
  // Electrical
  kModuleVoltage,
  kBatteryCharge,
  kBatterySoh,
  kBatteryCurrent,
  // Exhaust and aftertreatment
  kEgt,
  kDpfDeltaP,
  kDpfInTemp,
  kDpfOutTemp,
  kDpfSoot,
  kDpfSinceRegen,
  kDpfAvgRegen,
  kAdblueLevel,
  // Drivetrain
  kSpeed,
  kGear,
  kGearboxOil,
  // Chassis
  kTpmsStatus,
  kParkBrake,
  // Climate
  kAmbient,
  // Vehicle
  kOdometer,
  kMil,
  kObdDtcCount,
  kDistMil,
  kDistSinceClear,
  kDayNight,
  // 0.2.0, appended (history files name their columns, so older files stay
  // readable; the custom slots stay last).
  kAdblueTemp,
  kAdbluePressure,
  kAdblueHeater,
  kAdblueRange,
  kNoxUp,
  kNoxDown,
  kBatteryTemp,
  kBatteryVoltage,
  kAlternatorLoad,
  kDpfLoad,
  kDpfRegen,
  kFuelTemp,
  // Values from definition files without a built-in meaning.
  kCustom0,
  kCustom1,
  kCustom2,
  kCustom3,
  kCustom4,
  kCustom5,
  kCustom6,
  kCustom7,
  kSignalCount
};

static const int kCustomCount = 8;

/* No threshold. */
constexpr float kNoLimit = HUGE_VALF;

struct SignalDef {
  const char* key;    // stable ASCII id: logs, definition files, phone page
  uint8_t system;     // System
  uint8_t quantity;   // Quantity
  uint8_t decimals;   // shown in the base unit
  bool essential;     // a key value of daily driving (documentation; polling is obd.cpp's)
  float lo, hi;       // display range, base unit
  float warn_lo, warn_hi, crit_lo, crit_hi;  // generic guidance; kNoLimit: none
  uint16_t period_ms; // how often a source is expected to refresh it
};

const SignalDef& signal_def(int signal);
/* The signal named `key`, or -1. */
int signal_by_key(const char* key);
bool signal_is_custom(int signal);

}  // namespace hs

#endif
