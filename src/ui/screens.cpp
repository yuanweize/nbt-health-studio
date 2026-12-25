// SPDX-License-Identifier: MPL-2.0
#include "ui/screens.hpp"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "core/cds.hpp"
#include "core/obd.hpp"
#include "nbt/ui/text.hpp"
#include "text.hpp"

namespace hs {

using namespace healthstudio;

namespace {

/* The catalog's signals, in signals.hpp's order. */
const TextId kSigText[kCustom0] = {
    T_SIG_RPM,          T_SIG_LOAD,          T_SIG_TORQUE,         T_SIG_PEDAL,           T_SIG_ENGINE_RUNTIME,
    T_SIG_ENGINE_STATE, T_SIG_COOLANT,       T_SIG_OIL_TEMP,       T_SIG_INTAKE_AIR,      T_SIG_MAP,
    T_SIG_BARO,         T_SIG_BOOST,         T_SIG_BOOST_TARGET,   T_SIG_MAF,             T_SIG_EGR_CMD,
    T_SIG_RAIL_PRESSURE, T_SIG_FUEL_RATE,    T_SIG_FUEL_LEVEL,     T_SIG_FUEL_LITRES,     T_SIG_RANGE,
    T_SIG_AVG_CONSUMPTION, T_SIG_MODULE_VOLTAGE, T_SIG_BATTERY_CHARGE, T_SIG_BATTERY_SOH, T_SIG_BATTERY_CURRENT,
    T_SIG_EGT,          T_SIG_DPF_DP,        T_SIG_DPF_IN,         T_SIG_DPF_OUT,         T_SIG_DPF_SOOT,
    T_SIG_DPF_SINCE,    T_SIG_DPF_AVG,       T_SIG_ADBLUE_LEVEL,   T_SIG_SPEED,           T_SIG_GEAR,
    T_SIG_GEARBOX_OIL,  T_SIG_TPMS,          T_SIG_PARK_BRAKE,     T_SIG_AMBIENT,         T_SIG_ODOMETER,
    T_SIG_MIL,          T_SIG_OBD_DTC_COUNT, T_SIG_DIST_MIL,       T_SIG_DIST_CLEAR,      T_SIG_DAY_NIGHT,
    T_SIG_ADBLUE_TEMP,  T_SIG_ADBLUE_PRESSURE, T_SIG_ADBLUE_HEATER, T_SIG_ADBLUE_RANGE,  T_SIG_NOX_UP,
    T_SIG_NOX_DOWN,     T_SIG_BATTERY_TEMP,  T_SIG_BATTERY_VOLTAGE, T_SIG_ALTERNATOR_LOAD, T_SIG_DPF_LOAD,
    T_SIG_DPF_REGEN,    T_SIG_FUEL_TEMP,
};
/* Shorter names where the full ones do not fit in a tile or a row. */
struct Short {
  int8_t sig;
  TextId text;
};
const Short kShort[] = {
    {kMap, T_SS_MAP},                   {kAvgConsumption, T_SS_AVG_CONSUMPTION}, {kModuleVoltage, T_SS_MODULE_VOLTAGE},
    {kBatteryCharge, T_SS_BATTERY_CHARGE}, {kBatteryCurrent, T_SS_BATTERY_CURRENT}, {kDpfDeltaP, T_SS_DPF_DP},
    {kDpfSoot, T_SS_DPF_SOOT},          {kDpfSinceRegen, T_SS_DPF_SINCE},  {kDpfAvgRegen, T_SS_DPF_AVG},
    {kTpmsStatus, T_SS_TPMS},           {kDistMil, T_SS_DIST_MIL},         {kDistSinceClear, T_SS_DIST_CLEAR},
    {kAdblueTemp, T_SS_ADBLUE_TEMP},    {kAdbluePressure, T_SS_ADBLUE_PRESSURE}, {kNoxUp, T_SS_NOX_UP},
    {kNoxDown, T_SS_NOX_DOWN},          {kBatteryTemp, T_SS_BATTERY_TEMP}, {kBatteryVoltage, T_SS_BATTERY_VOLTAGE},
    {kAlternatorLoad, T_SS_ALTERNATOR_LOAD}, {kDpfRegen, T_SS_DPF_REGEN},  {kFuelTemp, T_SS_FUEL_TEMP},
};
const TextId kSysText[kSysCount] = {T_SYS_ENGINE,  T_SYS_COOLING,    T_SYS_LUBRICATION, T_SYS_AIR,
                                    T_SYS_FUEL,    T_SYS_ELECTRICAL, T_SYS_EXHAUST,     T_SYS_DRIVETRAIN,
                                    T_SYS_CHASSIS, T_SYS_CLIMATE,    T_SYS_VEHICLE,     T_SYS_SCR};
const TextId kSysExplain[kSysCount] = {T_EXP_ENGINE,  T_EXP_COOLING,    T_EXP_LUBRICATION, T_EXP_AIR,
                                       T_EXP_FUEL,    T_EXP_ELECTRICAL, T_EXP_EXHAUST,     T_EXP_DRIVETRAIN,
                                       T_EXP_CHASSIS, T_EXP_CLIMATE,    T_EXP_VEHICLE,     T_EXP_SCR};
const TextId kViewText[kViewCount] = {T_VIEW_OVERVIEW, T_VIEW_ESSENTIAL, T_VIEW_TRIP,    T_VIEW_ADVANCED,
                                      T_VIEW_BATTERY,  T_VIEW_DIESEL,    T_VIEW_SYSTEMS, T_VIEW_TRENDS,
                                      T_VIEW_EXPERT,   T_VIEW_FAULTS,    T_VIEW_REPORT,  T_VIEW_SOURCES};
const int8_t kViewTier[kViewCount] = {kTierEssential, kTierEssential, kTierEssential, kTierAdvanced,
                                      kTierAdvanced,  kTierAdvanced,  kTierAdvanced,  kTierAdvanced,
                                      kTierExpert,    kTierExpert,    kTierExpert,    kTierExpert};
const TextId kTierText[3] = {T_TIER_ESSENTIAL, T_TIER_ADVANCED, T_TIER_EXPERT};
const TextId kAdvText[kAdvSetCount] = {T_ADV_ENGINE, T_ADV_DIESEL, T_ADV_THERMAL, T_ADV_ELECTRICAL, T_ADV_SCR};

/* Overview's order: the powertrain first, then the rest. */
const int8_t kOverviewOrder[kSysCount] = {kSysEngine,     kSysAirBoost,   kSysFuel,    kSysCooling,
                                          kSysLubrication, kSysExhaust,   kSysScr,     kSysElectrical,
                                          kSysDrivetrain, kSysChassis,    kSysClimate, kSysVehicle};

/* The schematic: flow lanes around the engine (docs/screens). x, y, w, h in
 * density-1 units inside the view; not a drawing of a real car. */
struct NodeDef {
  TextId name;
  int8_t sys;
  int16_t x, y, w, h;
  bool use_system;  // also the system's own findings (context rules, heuristics)
  int8_t sigs[6];
};
const int kNodes = 14;
enum {
  kNdIntake, kNdTurbo, kNdEngine, kNdExhaust, kNdDpf, kNdClimate, kNdFuel, kNdCooling, kNdScr, kNdVehicle,
  kNdElectrical, kNdOil, kNdGearbox, kNdChassis
};
const int16_t kC0 = 4, kC1 = 88, kC2 = 164, kC3 = 256, kC4 = 334, kCw = 72, kEw = 88, kC4w = 84;
const int16_t kR0 = 4, kR1 = 52, kR2 = 100, kR3 = 150, kRh = 40;
const NodeDef kNodeDefs[kNodes] = {
    {T_NODE_INTAKE, kSysAirBoost, kC0, kR0, kCw + 8, kRh, false, {kIntakeAir, kMaf, kBaro, -1, -1, -1}},
    {T_NODE_TURBO, kSysAirBoost, kC1, kR0, kCw, kRh, true, {kBoost, kBoostTarget, kMap, kEgrCmd, -1, -1}},
    {T_NODE_ENGINE, kSysEngine, kC2, kR0, kEw, kR2 + kRh - kR0, false, {kRpm, kLoad, kTorque, kPedal, kEngineRuntime, -1}},
    {T_NODE_EXHAUST, kSysExhaust, kC3, kR0, kCw + 2, kRh, false, {kEgt, -1, -1, -1, -1, -1}},
    {T_NODE_DPF, kSysExhaust, kC4, kR0, kC4w, kRh, true, {kDpfSinceRegen, kDpfAvgRegen, kDpfDeltaP, kDpfInTemp, kDpfLoad, kDpfRegen}},
    {T_NODE_CLIMATE, kSysClimate, kC0, kR1, kCw + 8, kRh, false, {kAmbient, -1, -1, -1, -1, -1}},
    {T_NODE_FUEL, kSysFuel, kC1, kR1, kCw, kRh, false, {kFuelLitres, kFuelLevelPct, kRange, kRailPressure, kFuelRate, kFuelTemp}},
    {T_NODE_COOLING, kSysCooling, kC3, kR1, kCw + 2, kRh, true, {kCoolant, -1, -1, -1, -1, -1}},
    {T_NODE_SCR, kSysScr, kC4, kR1, kC4w, kRh, true, {kAdblueLevel, kAdblueRange, kAdblueTemp, kAdbluePressure, kNoxUp, kNoxDown}},
    {T_NODE_OBD, kSysVehicle, kC0, kR2, kCw + 8, kRh, true, {kMil, kObdDtcCount, kDistMil, kDistSinceClear, kOdometer, -1}},
    {T_NODE_ELECTRICAL, kSysElectrical, kC1, kR2, kCw, kRh, true, {kModuleVoltage, kBatteryCharge, kBatteryCurrent, kBatterySoh, kBatteryTemp, kAlternatorLoad}},
    {T_NODE_OIL, kSysLubrication, kC3, kR2, kCw + 2, kRh, false, {kOilTemp, -1, -1, -1, -1, -1}},
    {T_NODE_GEARBOX, kSysDrivetrain, kC2, kR3, kEw, kRh, false, {kGearboxOil, kGear, kSpeed, -1, -1, -1}},
    {T_NODE_CHASSIS, kSysChassis, kC3, kR3, kCw + 2, kRh, true, {kTpmsStatus, kParkBrake, -1, -1, -1, -1}},
};
/* Which node a system's tile on Overview opens. */
const int8_t kSysNode[kSysCount] = {kNdEngine,  kNdCooling, kNdOil,     kNdTurbo,   kNdFuel,    kNdElectrical,
                                    kNdDpf,     kNdGearbox, kNdChassis, kNdClimate, kNdVehicle, kNdScr};
/* Links: a, b and how (0 horizontal, 1 vertical, 2 out of the tailpipe). */
struct Edge {
  int8_t a, b, kind;
};
const int kEdges = 13;
const Edge kEdgeDefs[kEdges] = {
    {kNdClimate, kNdIntake, 1}, {kNdIntake, kNdTurbo, 0},  {kNdTurbo, kNdEngine, 0},   {kNdEngine, kNdExhaust, 0},
    {kNdExhaust, kNdDpf, 0},    {kNdDpf, kNdScr, 1},       {kNdScr, kNdScr, 2},        {kNdFuel, kNdEngine, 0},
    {kNdEngine, kNdCooling, 0}, {kNdElectrical, kNdEngine, 0}, {kNdEngine, kNdOil, 0}, {kNdEngine, kNdGearbox, 1},
    {kNdGearbox, kNdChassis, 0},
};

/* Advanced's sets. */
const int8_t kAdvSets[kAdvSetCount][8] = {
    {kRpm, kLoad, kBoost, kBoostTarget, kTorque, kCoolant, kOilTemp, kIntakeAir},
    {kRailPressure, kEgt, kDpfDeltaP, kDpfInTemp, kDpfSinceRegen, kEgrCmd, kMaf, kFuelRate},
    {kCoolant, kOilTemp, kIntakeAir, kAmbient, kEgt, kGearboxOil, kFuelTemp, kBatteryTemp},
    {kModuleVoltage, kBatteryVoltage, kBatteryCurrent, kBatteryCharge, kBatterySoh, kBatteryTemp, kAlternatorLoad, kRpm},
    {kAdblueLevel, kAdblueRange, kAdblueTemp, kAdbluePressure, kNoxUp, kNoxDown, kDpfInTemp, kEgt},
};

/* Which iDrive car-data property gives a signal (source paths). */
struct CdsPath {
  int8_t sig;
  int8_t name;
};
const CdsPath kCdsPaths[] = {
    {kRpm, kCdsRpm},           {kCoolant, kCdsTemperature},  {kOilTemp, kCdsTemperature},
    {kTorque, kCdsTorque},     {kEngineState, kCdsEngineStatus}, {kSpeed, kCdsSpeed},
    {kGear, kCdsGear},         {kOdometer, kCdsOdometer},    {kParkBrake, kCdsParkingBrake},
    {kBatteryCharge, kCdsBattery}, {kFuelLitres, kCdsFuel},
    {kRange, kCdsFuel},        {kAmbient, kCdsExterior},     {kTpmsStatus, kCdsTpms},
};

/* A state signal's value as a word. */
bool state_text(int sig, float v, char* out, size_t cap) {
  switch (sig) {
    case kEngineState:
    case kMil:
    case kAdblueHeater:
    case kDpfRegen:
    case kParkBrake: snprintf(out, cap, "%s", tr(v > 0.5f ? T_ON : T_OFF)); return true;
    case kGear:
      if (v < 0.5f) snprintf(out, cap, "N");
      else snprintf(out, cap, "%d", static_cast<int>(v + 0.5f));
      return true;
    case kTpmsStatus:
    case kDayNight: snprintf(out, cap, "%d", static_cast<int>(v + 0.5f)); return true;
    default: return false;
  }
}

void age_text(uint32_t age_ms, char* out, size_t cap) {
  char n[16];
  if (age_ms < 120000) {
    snprintf(n, sizeof(n), "%u", static_cast<unsigned>(age_ms / 1000));
    nbt::ui::textf(out, cap, tr(T_SECONDS_AGO), n);
  } else {
    snprintf(n, sizeof(n), "%u", static_cast<unsigned>(age_ms / 60000));
    nbt::ui::textf(out, cap, tr(T_MINUTES_AGO), n);
  }
}

/* Where a value came from, as an engineer would look it up. */
void source_path(int sig, const Reading& r, const DefinitionSet* defs, char* out, size_t cap) {
  switch (r.source) {
    case kSrcCarData:
      for (size_t i = 0; i < sizeof(kCdsPaths) / sizeof(kCdsPaths[0]); ++i) {
        if (kCdsPaths[i].sig == sig) {
          snprintf(out, cap, "%s · %s", tr(T_SRC_CDS), cds_name(kCdsPaths[i].name));
          return;
        }
      }
      break;
    case kSrcUdsStandard:
    case kSrcObdMode01:
      for (int pid = 1; pid < 256; ++pid) {
        int s[4];
        const int k = obd_signals(static_cast<uint8_t>(pid), s);
        for (int j = 0; j < k; ++j) {
          if (s[j] == sig) {
            if (r.source == kSrcUdsStandard) snprintf(out, cap, "UDS 22 F4%02X · DME/DDE 12", pid);
            else snprintf(out, cap, "OBD 01 %02X · DME/DDE 12", pid);
            return;
          }
        }
      }
      break;
    case kSrcUdsBuiltIn:
    case kSrcDefinition:
      for (int i = 0; defs && i < defs->count; ++i) {
        if (defs->defs[i].signal == sig) {
          snprintf(out, cap, "UDS 22 %04X · %02X · %s", defs->defs[i].did, defs->defs[i].ecu,
                   tr(r.source == kSrcUdsBuiltIn ? T_SRC_BUILTIN : T_SRC_DEFINITION));
          return;
        }
      }
      break;
    default: break;
  }
  snprintf(out, cap, "%s", source_text(r.source));
}

/* "12.6 V" or "-". */
void value_with_unit(int sig, const Reading& r, const DefinitionSet* defs, const Units& u, char* out, size_t cap) {
  char num[24];
  signal_value_text(sig, r, defs, u, num, sizeof(num));
  const char* unit = signal_unit(sig, defs, u);
  if (has_value(r) && unit[0] && !(signal_def(sig).quantity == kQState)) snprintf(out, cap, "%s %s", num, unit);
  else snprintf(out, cap, "%s", num);
}

uint32_t mix(uint32_t a, uint32_t b, int t256) {
  uint32_t out = 0;
  for (int s = 0; s < 24; s += 8) {
    const int ca = (a >> s) & 0xFF, cb = (b >> s) & 0xFF;
    out |= static_cast<uint32_t>((ca * (256 - t256) + cb * t256) >> 8) << s;
  }
  return out;
}

/* A status's colour: findings in their level's colour; OK green; partial a
 * muted green; no data and not monitored grey; stale a muted amber. */
uint32_t status_color(const Look& l, int st) {
  switch (st) {
    case kStCritical: return l.crit;
    case kStAttention: return l.warn;
    case kStNote: return l.info;
    case kStOk: return l.ok;
    case kStPartial: return mix(l.ok, l.muted, 140);
    case kStStale: return mix(l.warn, l.muted, 150);
    case kStNotMonitored: return l.muted;
    case kStNotReported:
    case kStNotFitted: return l.faint;
    default: return l.muted;
  }
}

void count_text(int a, int b, char* out, size_t cap) { snprintf(out, cap, "%d/%d", a, b); }

}  // namespace

// ---------------------------------------------------------------- texts

int view_tier(int view) { return view >= 0 && view < kViewCount ? kViewTier[view] : static_cast<int>(kTierEssential); }

bool view_is_page(int view) {
  return view == kViewTrip || view == kViewFaults || view == kViewReport || view == kViewSources;
}

const char* signal_name(int sig, const DefinitionSet* defs) {
  if (sig >= 0 && sig < kCustom0) return tr(kSigText[sig]);
  for (int i = 0; defs && i < defs->count; ++i) {
    if (defs->defs[i].signal == sig && defs->defs[i].label[0]) return defs->defs[i].label;
  }
  return signal_def(sig).key;
}

const char* signal_short(int sig, const DefinitionSet* defs) {
  for (size_t i = 0; i < sizeof(kShort) / sizeof(kShort[0]); ++i)
    if (kShort[i].sig == sig) return tr(kShort[i].text);
  return signal_name(sig, defs);
}

const char* signal_unit(int sig, const DefinitionSet* defs, const Units& u) {
  if (signal_is_custom(sig)) {
    for (int i = 0; defs && i < defs->count; ++i)
      if (defs->defs[i].signal == sig) return defs->defs[i].unit;
    return "";
  }
  return units_label(signal_def(sig).quantity, u);
}

void signal_value_text(int sig, const Reading& r, const DefinitionSet* defs, const Units& u, char* out, size_t cap) {
  (void)defs;
  if (!has_value(r)) {
    snprintf(out, cap, "-");
    return;
  }
  const SignalDef& d = signal_def(sig);
  if (state_text(sig, r.value, out, cap)) return;
  format_value(out, cap, units_convert(d.quantity, r.value, u), units_decimals(d.quantity, d.decimals, u));
}

const char* level_text(int level) {
  static const TextId k[] = {T_LVL_UNKNOWN, T_LVL_ABSENT, T_LVL_OK, T_LVL_INFO, T_LVL_WARN, T_LVL_CRIT};
  return tr(k[level >= 0 && level <= kLvlCrit ? level : 0]);
}

const char* quality_text(int q) {
  static const TextId k[] = {T_Q_NONE, T_Q_UNSUPPORTED, T_Q_LIVE, T_Q_ESTIMATED, T_Q_STALE, T_Q_SIM, T_Q_REPLAY};
  return tr(k[q >= 0 && q <= kQualReplayed ? q : 0]);
}

const char* source_text(int s) {
  static const TextId k[kSrcCount] = {T_SRC_NONE, T_SRC_DERIVED,    T_SRC_CDS,  T_SRC_OBD,   T_SRC_UDS,
                                      T_SRC_BUILTIN, T_SRC_DEFINITION, T_SRC_DEMO, T_SRC_REPLAY};
  return tr(k[s >= 0 && s < kSrcCount ? s : 0]);
}

const char* system_text(int sys) { return tr(kSysText[sys >= 0 && sys < kSysCount ? sys : 0]); }

const char* status_text(int st) {
  static const TextId k[kStCount] = {T_ST_NOT_FITTED, T_ST_NOT_REPORTED, T_ST_NOT_MONITORED, T_ST_NO_DATA,
                                     T_ST_STALE,      T_ST_PARTIAL,      T_ST_OK,            T_ST_NOTE,
                                     T_ST_ATTENTION,  T_ST_CRITICAL};
  return tr(k[st >= 0 && st < kStCount ? st : kStNoData]);
}

const char* presence_text(int p) {
  return tr(p == kPresFitted ? T_PRES_FITTED : p == kPresAbsent ? T_PRES_ABSENT : T_PRES_UNKNOWN);
}

const char* evidence_text(int e) {
  static const TextId k[kEvCount] = {T_EV_NONE, T_EV_MODEL, T_EV_OWNER, T_EV_TOOL, T_EV_DISCOVERED};
  return tr(k[e >= 0 && e < kEvCount ? e : 0]);
}

const char* profile_text(int p) {
  static const TextId k[kProfileCount] = {T_PROFILE_GENERIC, T_PROFILE_F1X_N57, T_PROFILE_F11_N57_SCR};
  return tr(k[p >= 0 && p < kProfileCount ? p : 0]);
}

const char* charge_text(int c) {
  static const TextId k[] = {T_CHG_UNKNOWN, T_CHG_CHARGING, T_CHG_HOLDING, T_CHG_DISCHARGING, T_CHG_RESTING};
  return tr(k[c >= 0 && c <= kChgResting ? c : 0]);
}

const char* regen_outcome_text(int o) {
  static const TextId k[] = {T_REGEN_ACTIVE, T_REGEN_CONFIRMED, T_REGEN_UNCONFIRMED, T_REGEN_INTERRUPTED};
  return tr(k[o >= 0 && o <= kRegenInterrupted ? o : 0]);
}

const char* regen_evidence_text(int e) {
  static const TextId k[] = {T_REGEN_EV_TEMP, T_REGEN_EV_COUNTER, T_REGEN_EV_ECU};
  return tr(k[e >= 0 && e <= kRegenEvEcu ? e : 0]);
}

void reason_text(const SystemHealth& sh, const DefinitionSet* defs, char* out, size_t cap) {
  static const TextId k[kRsnCount] = {T_RSN_NO_DATA,       T_RSN_STALE,        T_RSN_NOT_REPORTED,
                                      T_RSN_NORMAL,        T_RSN_ABOVE,        T_RSN_BELOW,
                                      T_RSN_CRITICAL,      T_RSN_VOLT_LOW_RUN, T_RSN_VOLT_HIGH_RUN,
                                      T_RSN_VOLT_LOW_REST, T_RSN_COLD_LONG,    T_RSN_BOOST_SHORT,
                                      T_RSN_REGEN_OVERDUE, T_RSN_MIL,          T_RSN_OBD_CODES,
                                      T_RSN_TPMS,          T_RSN_UNIT_CODES,   T_RSN_BATTERY_LOW,
                                      T_RSN_NOT_MONITORED, T_RSN_PARTIAL};
  const int r = sh.reason < kRsnCount ? sh.reason : 0;
  nbt::ui::textf(out, cap, tr(k[r]), sh.signal >= 0 ? signal_name(sh.signal, defs) : "");
}

const char* verdict_text(int level) {
  switch (level) {
    case kLvlOk: return tr(T_VERDICT_OK);
    case kLvlInfo: return tr(T_VERDICT_INFO);
    case kLvlWarn: return tr(T_VERDICT_WARN);
    case kLvlCrit: return tr(T_VERDICT_CRIT);
    default: return tr(T_VERDICT_UNKNOWN);
  }
}

void overall_text(const HealthReport& h, char* out, size_t cap) {
  char a[12], b[12];
  if (!h.considered || (!h.checked && !h.partial && !h.findings)) {
    snprintf(out, cap, "%s", tr(T_VERDICT_UNKNOWN));
  } else if (h.findings) {
    snprintf(out, cap, "%s", verdict_text(h.overall));
  } else if (h.checked == h.considered) {
    snprintf(a, sizeof(a), "%d", h.checked);
    nbt::ui::textf(out, cap, tr(T_VERDICT_ALL_CHECKED), a);
  } else {
    snprintf(a, sizeof(a), "%d", h.checked);
    snprintf(b, sizeof(b), "%d", h.considered);
    nbt::ui::textf(out, cap, tr(T_VERDICT_PARTIAL), a, b);
  }
}

void fault_explain(const Dtc& d, char* out, size_t cap) {
  static const TextId kKnown[kObdKnownCount] = {T_SRC_NONE,         T_OBD_P0087, T_OBD_P0101, T_OBD_P0299,
                                                T_OBD_P0401,    T_OBD_P0420, T_OBD_P0562, T_OBD_P0563,
                                                T_OBD_P2002,    T_OBD_P2463, T_OBD_P20EE};
  char a[200], b[200], c[200];
  out[0] = 0;
  /* Meaning, with its evidence. */
  if (d.kind != kDtcUnit) {
    const KnownObd k = dtc_obd_known(static_cast<uint16_t>(d.code));
    if (k != kObdUnknown) snprintf(a, sizeof(a), "%s %s", tr(kKnown[k]), tr(T_FAULT_EV_GENERIC));
    else snprintf(a, sizeof(a), "%s", tr(T_FAULT_EV_GROUP));
  } else {
    snprintf(a, sizeof(a), "%s", tr(T_FAULT_EV_NOTEXT));
  }
  /* What the status byte says. */
  if (d.kind == kDtcObdStored) {
    snprintf(b, sizeof(b), "%s", tr(T_FAULT_ST_STORED));
  } else if (d.kind == kDtcObdPending) {
    snprintf(b, sizeof(b), "%s", tr(T_FAULT_ST_PENDING));
  } else {
    const int sev = dtc_severity(d);
    snprintf(b, sizeof(b), "%s%s%s",
             tr(sev == 3 ? T_FAULT_ST_ACTIVE : sev == 2 ? T_FAULT_ST_STORED : sev == 1 ? T_FAULT_ST_PENDING
                                                                                       : T_FAULT_ST_HISTORY),
             d.status & kDtcWarningIndicator ? " " : "", d.status & kDtcWarningIndicator ? tr(T_FAULT_ST_LAMP) : "");
  }
  /* Where to look, never "replace this". */
  const int sys = dtc_system(d);
  nbt::ui::textf(c, sizeof(c), tr(T_FAULT_CHECK), system_text(sys));
  snprintf(out, cap, "%s %s %s", a, b, c);
}

// ---------------------------------------------------------------- Screens

Screens::Screens()
    : screen_(NULL), w_(0), h_(0), view_(kViewOverview), focus_(false), adv_set_(0), drive_(kDriveUnknown),
      toast_until_(0), now_(0), ov_sel_(0), sys_sel_(kNdEngine), tr_sel_(kCoolant), ex_sel_(0), ex_first_(0),
      dialog_open_(false), dialog_kind_(0) {
  memset(&look_, 0, sizeof(look_));
  toast_[0] = 0;
  qr_text_[0] = 0;
  dlg_text_[0] = dlg_title_[0] = 0;
  memset(lines_, 0, sizeof(lines_));
  memset(page_focus_, 0, sizeof(page_focus_));
  status_text_[0] = hint_text_[0] = 0;
}

bool Screens::init(lv_obj_t* screen, int w, int h, int advanced_set, bool night) {
  adv_set_ = advanced_set >= 0 && advanced_set < kAdvSetCount ? advanced_set : 0;
  return rebuild(screen, w, h, night);
}

void Screens::release() { screen_ = NULL; }

bool Screens::rebuild(lv_obj_t* screen, int w, int h, bool night) {
  if (!screen) return false;
  screen_ = screen;
  w_ = w;
  h_ = h;
  look_make(&look_, w, h, night);
  lv_obj_clean(screen);
  lv_obj_set_style_bg_color(screen, lv_color_hex(look_.bg), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
  build_frame();
  build_overview();
  build_essential();
  build_advanced();
  build_battery();
  build_diesel();
  build_systems();
  build_trends();
  build_expert();
  build_locked();
  show_layer(view_);
  return true;
}

lv_obj_t* Screens::make_arc(lv_obj_t* parent, int32_t cx, int32_t cy, int32_t d, int32_t width, int rotation,
                            int span, uint32_t color, bool indicator) {
  lv_obj_t* a = lv_arc_create(parent);
  lv_obj_remove_style_all(a);
  lv_obj_set_clickable(a, false);
  lv_obj_set_pos(a, u(cx - d / 2), u(cy - d / 2));
  lv_obj_set_size(a, u(d), u(d));
  lv_arc_set_rotation(a, rotation);
  lv_arc_set_bg_angles(a, 0, span);
  lv_arc_set_angles(a, 0, 0);
  lv_obj_set_style_arc_width(a, u(width), LV_PART_MAIN);
  lv_obj_set_style_arc_color(a, lv_color_hex(indicator ? look_.track : color), LV_PART_MAIN);
  lv_obj_set_style_arc_opa(a, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_arc_rounded(a, indicator, LV_PART_MAIN);
  lv_obj_set_style_arc_width(a, u(width), LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(a, lv_color_hex(look_.data), LV_PART_INDICATOR);
  lv_obj_set_style_arc_opa(a, indicator ? LV_OPA_COVER : LV_OPA_TRANSP, LV_PART_INDICATOR);
  lv_obj_set_style_arc_rounded(a, true, LV_PART_INDICATOR);
  return a;
}

lv_obj_t* Screens::make_line(lv_obj_t* parent, lv_point_precise_t* pts, int n, int32_t width, uint32_t color) {
  lv_obj_t* line = lv_line_create(parent);
  lv_obj_remove_style_all(line);
  lv_obj_set_pos(line, 0, 0);
  lv_obj_set_size(line, u(640), u(192));
  lv_line_set_points(line, pts, static_cast<uint32_t>(n));
  lv_obj_set_style_line_width(line, width, 0);
  lv_obj_set_style_line_color(line, lv_color_hex(color), 0);
  lv_obj_set_style_line_rounded(line, true, 0);
  return line;
}

void Screens::build_frame() {
  const Look& l = look_;
  title_ = text(screen_, l.item, l.fg, u(14), u(5), u(280));
  /* The tier as an outlined pill after the title. */
  tier_ = text(screen_, l.line, l.muted, u(212), u(7), u(84), LV_TEXT_ALIGN_CENTER);
  lv_obj_set_style_border_width(tier_, u(1) > 1 ? u(1) / 2 + 1 : 1, 0);
  lv_obj_set_style_border_color(tier_, lv_color_hex(l.faint), 0);
  lv_obj_set_style_radius(tier_, u(8), 0);
  /* The views' marks, tier by tier with a gap between tiers. */
  int32_t x = 300;
  for (int v = 0; v < kViewCount; ++v) {
    if (v && kViewTier[v] != kViewTier[v - 1]) x += 6;
    dots_[v] = rect(screen_, u(x), u(12), u(6), u(6), l.faint, u(3));
    x += 9;
  }
  chip_demo_ = rect(screen_, u(422), u(6), u(54), u(17), l.sim, u(4));
  chip_demo_text_ = text(chip_demo_, l.line, 0x000000, 0, u(1), u(54), LV_TEXT_ALIGN_CENTER, tr(T_DEMO));
  status_ = text(screen_, l.line, l.muted, u(480), u(7), u(148), LV_TEXT_ALIGN_RIGHT);
  rect(screen_, u(10), u(28), u(620), u(1) > 1 ? u(1) / 2 : 1, l.rule);
  hint_ = text(screen_, l.line, l.muted, u(14), u(223), u(612));
  for (int v = 0; v < kViewCount; ++v) layer_[v] = NULL;
}

static lv_obj_t* make_layer(lv_obj_t* screen) {
  lv_obj_t* o = rect(screen, 0, u(30), u(640), u(192), 0, 0, LV_OPA_TRANSP);
  if (o) lv_obj_set_hidden(o, true);
  return o;
}

void Screens::build_overview() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewOverview] = make_layer(screen_);
  /* The health summary across the top: coverage ring, how many systems were
   * checked, the verdict and its legend. */
  lv_obj_t* card = rect(p, u(8), u(2), u(624), u(46), l.panel, u(8));
  set_border(card, l.rule, u(1));
  rect(card, u(145), u(8), u(1), u(30), l.rule);
  ov_ring_bg_ = make_arc(card, 26, 23, 38, 6, 135, 270, l.track, false);
  for (int i = 0; i < 4; ++i) ov_ring_[i] = make_arc(card, 26, 23, 38, 6, 135, 0, l.ok, false);
  ov_frac_ = text(card, l.big, l.fg, u(52), u(7), u(96), LV_TEXT_ALIGN_LEFT, "-");
  ov_frac_cap_ = NULL;
  ov_verdict_ = text(card, l.item, l.fg, u(152), u(3), u(466));
  static const int32_t kLx[3] = {152, 262, 362};
  for (int i = 0; i < 3; ++i) {
    ov_legend_dot_[i] = rect(card, u(kLx[i]), u(30), u(8), u(8), l.ok, u(4));
    ov_legend_[i] = text(card, l.line, l.muted, u(kLx[i] + 12), u(25), u(i == 2 ? 250 : 96));
  }
  ov_counts_ = NULL;
  /* The systems: 4 x 3 tiles, the powertrain first. */
  for (int i = 0; i < kSysCount; ++i) {
    const int k = kOverviewOrder[i];
    const int col = i % 4, row = i / 4;
    const int32_t w = 153, h = 44, x = 8 + col * (w + 4), y = 52 + row * (h + 3);
    ov_card_[k] = rect(p, u(x), u(y), u(w), u(h), l.panel, u(7));
    set_border(ov_card_[k], l.rule, u(1));
    ov_stripe_[k] = rect(ov_card_[k], u(4), u(6), u(2), u(h - 12), l.unknown, u(1));
    ov_name_[k] = text(ov_card_[k], l.item, l.fg, u(10), u(2), u(w - 28), LV_TEXT_ALIGN_LEFT, system_text(k));
    ov_icon_[k] = rect(ov_card_[k], u(w - 15), u(7), u(9), u(9), l.unknown, u(5));
    ov_state_[k] = text(ov_card_[k], l.line, l.muted, u(10), u(21), u(w - 16));
    ov_cov_track_[k] = rect(ov_card_[k], u(10), u(h - 4), u(w - 20), u(2), l.track, u(1));
    ov_cov_fill_[k] = rect(ov_card_[k], u(10), u(h - 4), 0, u(2), l.ok, u(1));
  }
}

void Screens::make_tile(Tile* t, lv_obj_t* parent, int32_t x, int32_t y, int32_t w, int32_t h, bool spark,
                        bool big) {
  const Look& l = look_;
  memset(t, 0, sizeof(*t));
  t->sig = -1;
  t->box = rect(parent, u(x), u(y), u(w), u(h), l.panel, u(big ? 9 : 6));
  if (big) {
    set_border(t->box, l.rule, u(1));
    lv_obj_set_style_bg_grad_color(t->box, lv_color_hex(mix(l.panel, l.bg, 90)), 0);
    lv_obj_set_style_bg_grad_dir(t->box, LV_GRAD_DIR_VER, 0);
  }
  t->name = text(t->box, l.line, l.muted, u(9), u(5), u(w - 30));
  t->quality = text(t->box, l.line, l.muted, u(w - 84), u(5), u(76), LV_TEXT_ALIGN_RIGHT);
  t->dot = rect(t->box, u(w - 15), u(10), u(6), u(6), l.ok, u(3));
  t->w = w;
  const lv_font_t* vf = big ? l.huge : l.big;
  t->value = text(t->box, vf, l.fg, u(6), u(20), u(w - 58), LV_TEXT_ALIGN_RIGHT, "-");
  t->unit = text(t->box, l.item, l.muted, u(w - 48), u(big ? 46 : 30), u(44));
  if (spark) {
    for (int i = 0; i < 4; ++i) {
      t->spark[i] = lv_line_create(t->box);
      lv_obj_remove_style_all(t->spark[i]);
      lv_obj_set_pos(t->spark[i], 0, 0);
      lv_obj_set_size(t->spark[i], u(w), u(h));
      lv_obj_set_style_line_width(t->spark[i], u(1) + 1, 0);
      lv_obj_set_style_line_color(t->spark[i], lv_color_hex(l.data), 0);
      lv_obj_set_style_line_rounded(t->spark[i], true, 0);
    }
    t->extra = text(t->box, l.line, l.muted, u(9), u(h - 17), u(w - 18));
  } else {
    t->bar_track = rect(t->box, u(9), u(h - 11), u(w - 18), u(4), l.track, u(2));
    t->bar_fill = rect(t->box, u(9), u(h - 11), 0, u(4), l.ok, u(2));
    t->bar_mark = rect(t->box, u(9), u(h - 14), u(1) > 1 ? u(1) : 1, u(10), l.warn, 0);
    set_visible(t->bar_mark, false);
  }
}

void Screens::make_chart(Chart* c, lv_obj_t* parent, int32_t x, int32_t y, int32_t w, int32_t h) {
  const Look& l = look_;
  memset(c, 0, sizeof(*c));
  c->x = x;
  c->y = y;
  c->w = w;
  c->h = h;
  for (int i = 0; i < 3; ++i) c->grid[i] = rect(parent, u(x), u(y + i * h / 2), u(w), 1, l.rule);
  for (int i = 0; i < 3; ++i) {
    c->band_pts[i][0].x = u(x);
    c->band_pts[i][1].x = u(x + w);
    c->band[i] = make_line(parent, c->band_pts[i], 2, u(1) > 1 ? u(1) : 1, l.warn);
    lv_obj_set_style_line_dash_width(c->band[i], u(3), 0);
    lv_obj_set_style_line_dash_gap(c->band[i], u(3), 0);
    set_visible(c->band[i], false);
  }
  for (int i = 0; i < 8; ++i) {
    c->lines[i] = lv_line_create(parent);
    lv_obj_remove_style_all(c->lines[i]);
    lv_obj_set_pos(c->lines[i], 0, 0);
    lv_obj_set_size(c->lines[i], u(640), u(192));
    lv_obj_set_style_line_width(c->lines[i], u(2), 0);
    lv_obj_set_style_line_color(c->lines[i], lv_color_hex(l.data), 0);
    lv_obj_set_style_line_rounded(c->lines[i], true, 0);
  }
  c->ylab[0] = text(parent, l.line, l.muted, u(x - 44), u(y - 8), u(40), LV_TEXT_ALIGN_RIGHT);
  c->ylab[1] = text(parent, l.line, l.muted, u(x - 44), u(y + h - 9), u(40), LV_TEXT_ALIGN_RIGHT);
  c->axis[0] = text(parent, l.line, l.faint, u(x), u(y + h + 2), u(70), LV_TEXT_ALIGN_LEFT, tr(T_AXIS_10MIN));
  c->axis[1] = text(parent, l.line, l.faint, u(x + w / 2 - 35), u(y + h + 2), u(70), LV_TEXT_ALIGN_CENTER, tr(T_AXIS_5MIN));
  c->axis[2] = text(parent, l.line, l.faint, u(x + w - 70), u(y + h + 2), u(70), LV_TEXT_ALIGN_RIGHT, tr(T_AXIS_NOW));
  c->empty = text(parent, l.item, l.muted, u(x), u(y + h / 2 - 10), u(w), LV_TEXT_ALIGN_CENTER, tr(T_NO_SIGNAL));
}

void Screens::build_essential() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewEssential] = make_layer(screen_);
  /* A physical-instrument-inspired bezel. Speed is the primary driving value;
   * the surrounding graduated arc remains engine speed, never a speed scale.
   * All objects are LVGL CPU-drawable, including on the classic NBT. */
  lv_obj_t* dial_panel = rect(p, u(8), u(4), u(220), u(186), l.panel, u(9));
  set_border(dial_panel, l.rule, u(1));
  lv_obj_set_style_bg_grad_color(dial_panel, lv_color_hex(mix(l.panel, l.bg, 110)), 0);
  lv_obj_set_style_bg_grad_dir(dial_panel, LV_GRAD_DIR_VER, 0);
  const int32_t cx = 118, cy = 82, d = 140;
  lv_obj_t* dial_face = rect(p, u(cx - 53), u(cy - 53), u(106), u(106), mix(l.panel, l.bg, 125), u(53));
  set_border(dial_face, mix(l.rule, l.panel, 96), u(1));
  /* Motorsport-inspired, not a vehicle-specific redline: calibrated scale
   * marks only. Warning red is reserved for actual health assessments. */
  rect(p, u(19), u(12), u(30), u(2), mix(l.data, l.panel, 140), u(1));
  rect(p, u(187), u(12), u(30), u(2), mix(l.crit, l.panel, 75), u(1));
  for (int i = 0; i < 11; ++i) {
    const float a = (135.0f + i * 27.0f) * 3.14159265f / 180.0f;
    const float r0 = d / 2.0f + 2, r1 = d / 2.0f + (i % 2 ? 5 : 8);
    es_tick_pts_[i][0].x = u(cx) + static_cast<int32_t>(u(1) * r0 * cosf(a));
    es_tick_pts_[i][0].y = u(cy) + static_cast<int32_t>(u(1) * r0 * sinf(a));
    es_tick_pts_[i][1].x = u(cx) + static_cast<int32_t>(u(1) * r1 * cosf(a));
    es_tick_pts_[i][1].y = u(cy) + static_cast<int32_t>(u(1) * r1 * sinf(a));
    es_ticks_[i] = make_line(p, es_tick_pts_[i], 2, u(1) + (i % 2 ? 0 : 1), l.muted);
  }
  es_red_ = make_arc(p, cx, cy, d, 2, 135, 270, mix(l.rule, l.panel, 100), false);
  es_arc_ = make_arc(p, cx, cy, d - 10, 7, 135, 270, l.track, true);
  make_arc(p, cx, cy, d - 31, 1, 135, 270, mix(l.rule, l.panel, 64), false);
  es_speed_q_ = text(p, l.line, l.muted, u(cx - 55), u(30), u(110), LV_TEXT_ALIGN_CENTER, tr(T_SIG_SPEED));
  es_speed_ = text(p, l.huge, l.fg, u(cx - 57), u(47), u(114), LV_TEXT_ALIGN_CENTER, "-");
  lv_obj_set_style_text_letter_space(es_speed_, -u(1), 0);
  es_speed_unit_ = text(p, l.line, l.muted, u(cx - 55), u(101), u(110), LV_TEXT_ALIGN_CENTER);
  /* Label the RPM scale in thousands; the exact value is still shown below. */
  text(p, l.line, l.muted, u(35), u(119), u(25), LV_TEXT_ALIGN_CENTER, "0");
  text(p, l.line, l.muted, u(14), u(60), u(25), LV_TEXT_ALIGN_CENTER, "1");
  text(p, l.line, l.muted, u(59), u(11), u(25), LV_TEXT_ALIGN_CENTER, "2");
  text(p, l.line, l.muted, u(152), u(11), u(25), LV_TEXT_ALIGN_CENTER, "3");
  text(p, l.line, l.muted, u(197), u(60), u(25), LV_TEXT_ALIGN_CENTER, "4");
  text(p, l.line, l.muted, u(64), u(119), u(108), LV_TEXT_ALIGN_CENTER, "rpm x1000");
  text(p, l.line, l.muted, u(176), u(119), u(25), LV_TEXT_ALIGN_CENTER, "5");
  rect(p, u(19), u(140), u(198), u(1), l.rule);
  rect(p, u(118), u(143), u(1), u(25), l.rule);
  /* Keep the gear number independent of the localized label: a long
   * translation can ellipsize its caption but never hide the value. */
  text(p, l.line, l.muted, u(19), u(144), u(64), LV_TEXT_ALIGN_LEFT, tr(T_SIG_GEAR));
  es_sub_ = text(p, l.item, l.fg, u(85), u(141), u(31), LV_TEXT_ALIGN_CENTER, "-");
  es_rpm_ = text(p, l.item, l.fg, u(121), u(141), u(99), LV_TEXT_ALIGN_CENTER, "-");
  es_gear_q_ = text(p, l.line, l.muted, u(17), u(157), u(99), LV_TEXT_ALIGN_CENTER);
  es_rpm_q_ = text(p, l.line, l.muted, u(121), u(157), u(99), LV_TEXT_ALIGN_CENTER);
  es_badge_ = rect(p, u(16), u(173), u(204), u(16), l.panel_hi, u(7));
  es_badge_text_ = text(es_badge_, l.line, l.fg, 0, 0, u(204), LV_TEXT_ALIGN_CENTER);
  set_visible(es_badge_, false);
  const int32_t x0 = 236, y0 = 4, tw = 196, th = 91;
  for (int i = 0; i < 4; ++i)
    make_tile(&es_tile_[i], p, x0 + (i % 2) * (tw + 4), y0 + (i / 2) * (th + 4), tw, th, false, true);
}

void Screens::build_advanced() {
  lv_obj_t* p = layer_[kViewAdvanced] = make_layer(screen_);
  for (int i = 0; i < 8; ++i) make_tile(&adv_tile_[i], p, 8 + (i % 4) * 157, 4 + (i / 4) * 94, 153, 90, true, false);
  adv_set_label_ = NULL;
}

void Screens::build_battery() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewBattery] = make_layer(screen_);
  /* Left: the battery, its charge and health. */
  lv_obj_t* left = rect(p, u(8), u(4), u(188), u(186), l.panel, u(6));
  bt_body_ = rect(left, u(14), u(12), u(146), u(54), l.panel, u(7));
  set_border(bt_body_, l.muted, u(2));
  bt_cap_ = rect(left, u(160), u(28), u(8), u(22), l.muted, u(2));
  bt_fill_ = rect(bt_body_, u(4), u(4), 0, u(46) - u(4), l.ok, u(4));
  bt_soc_ = text(left, l.big, l.fg, u(10), u(74), u(168), LV_TEXT_ALIGN_LEFT, "-");
  bt_soc_cap_ = text(left, l.line, l.muted, u(10), u(106), u(168));
  bt_soh_ = text(left, l.item, l.fg, u(10), u(128), u(168));
  bt_src_ = text(left, l.line, l.faint, u(10), u(158), u(170));
  /* Middle: charge state and the electrical values. */
  lv_obj_t* mid = rect(p, u(202), u(4), u(212), u(186), l.panel, u(6));
  bt_state_ = text(mid, l.item, l.fg, u(10), u(4), u(194));
  bt_state_q_ = text(mid, l.line, l.muted, u(10), u(25), u(194));
  for (int i = 0; i < 5; ++i) {
    bt_row_name_[i] = text(mid, l.line, l.muted, u(10), u(42 + i * 15), u(112));
    bt_row_value_[i] = text(mid, l.line, l.fg, u(118), u(42 + i * 15), u(86), LV_TEXT_ALIGN_RIGHT);
  }
  bt_note_ = para(mid, l.line, l.faint, u(10), u(119), u(194), 4);
  /* Right: the voltage over 10 minutes, with the bands it is judged by. */
  lv_obj_t* right = rect(p, u(420), u(4), u(212), u(186), l.panel, u(6));
  bt_chart_title_ = text(right, l.line, l.fg, u(10), u(4), u(194), LV_TEXT_ALIGN_LEFT, tr(T_BAT_VOLT_TREND));
  make_chart(&bt_chart_, right, 54, 30, 148, 120);
  bt_chart_stats_ = text(right, l.line, l.muted, u(10), u(166), u(194));
}

void Screens::build_diesel() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewDiesel] = make_layer(screen_);
  /* Particulate filter. */
  lv_obj_t* dpf = rect(p, u(8), u(4), u(206), u(186), l.panel, u(6));
  text(dpf, l.line, l.muted, u(10), u(4), u(186), LV_TEXT_ALIGN_LEFT, tr(T_DPF_TITLE));
  /* A half-dial; the figure sits on its baseline, inside the ring. */
  ds_dpf_arc_bg_ = make_arc(dpf, 103, 86, 128, 9, 180, 180, l.track, false);
  ds_dpf_arc_ = make_arc(dpf, 103, 86, 128, 9, 180, 0, l.data, false);
  ds_dpf_value_ = text(dpf, l.big, l.fg, u(48), u(58), u(110), LV_TEXT_ALIGN_CENTER, "-");
  ds_dpf_cap_ = text(dpf, l.line, l.muted, u(10), u(89), u(186), LV_TEXT_ALIGN_CENTER);
  ds_regen_ = text(dpf, l.line, l.fg, u(10), u(105), u(186), LV_TEXT_ALIGN_CENTER);
  for (int i = 0; i < 4; ++i) {
    ds_dpf_row_name_[i] = text(dpf, l.line, l.muted, u(10), u(124 + i * 15), u(110));
    ds_dpf_row_value_[i] = text(dpf, l.line, l.fg, u(116), u(124 + i * 15), u(80), LV_TEXT_ALIGN_RIGHT);
  }
  /* Regenerations: the last six. */
  lv_obj_t* hist = rect(p, u(220), u(4), u(200), u(186), l.panel, u(6));
  ds_hist_title_ = text(hist, l.line, l.muted, u(10), u(4), u(180), LV_TEXT_ALIGN_LEFT, tr(T_REGEN_TITLE));
  for (int i = 0; i < 4; ++i) {
    ds_hist_label_[i] = text(hist, l.line, l.fg, u(10), u(24 + i * 40), u(182));
    ds_hist_sub_[i] = text(hist, l.line, l.muted, u(10), u(40 + i * 40), u(182));
    ds_hist_bar_[i] = rect(hist, u(10), u(58 + i * 40), 0, u(2), l.data, u(1));
  }
  ds_hist_empty_ = para(hist, l.line, l.muted, u(10), u(30), u(180), 6);
  /* SCR / AdBlue. */
  lv_obj_t* scr = rect(p, u(426), u(4), u(206), u(186), l.panel, u(6));
  text(scr, l.line, l.muted, u(10), u(4), u(186), LV_TEXT_ALIGN_LEFT, tr(T_SCR_TITLE));
  ds_scr_tank_ = rect(scr, u(12), u(26), u(30), u(72), l.panel, u(5));
  set_border(ds_scr_tank_, l.muted, u(2));
  ds_scr_fill_ = rect(ds_scr_tank_, u(3), u(3), u(24) - u(2), 0, l.data, u(3));
  ds_scr_level_ = text(scr, l.big, l.fg, u(50), u(30), u(146), LV_TEXT_ALIGN_LEFT, "-");
  ds_scr_state_ = text(scr, l.line, l.muted, u(50), u(64), u(146));
  for (int i = 0; i < 4; ++i) {
    ds_scr_row_name_[i] = text(scr, l.line, l.muted, u(10), u(106 + i * 18), u(108));
    ds_scr_row_value_[i] = text(scr, l.line, l.fg, u(114), u(106 + i * 18), u(82), LV_TEXT_ALIGN_RIGHT);
  }
  ds_scr_note_ = para(scr, l.line, l.muted, u(10), u(106), u(188), 4);
}

void Screens::build_systems() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewSystems] = make_layer(screen_);
  /* Pipes first, under the components. */
  for (int e = 0; e < kEdges; ++e) {
    const NodeDef& a = kNodeDefs[kEdgeDefs[e].a];
    const NodeDef& b = kNodeDefs[kEdgeDefs[e].b];
    int n = 2;
    int32_t x1, y1, x2, y2;
    if (kEdgeDefs[e].kind == 1) {  // vertical: a above b
      const NodeDef& top = a.y < b.y ? a : b;
      const NodeDef& bot = a.y < b.y ? b : a;
      const NodeDef& thin = top.w <= bot.w ? top : bot;
      x1 = x2 = thin.x + thin.w / 2;
      y1 = top.y + top.h;
      y2 = bot.y;
    } else if (kEdgeDefs[e].kind == 2) {  // out of the tailpipe
      x1 = x2 = a.x + a.w / 2;
      y1 = a.y + a.h;
      y2 = a.y + a.h + 20;
    } else {
      const NodeDef& lft = a.x < b.x ? a : b;
      const NodeDef& rgt = a.x < b.x ? b : a;
      const NodeDef& thin = lft.h <= rgt.h ? lft : rgt;
      x1 = lft.x + lft.w;
      x2 = rgt.x;
      y1 = y2 = thin.y + thin.h / 2;
    }
    sys_pts_[e][0].x = u(x1);
    sys_pts_[e][0].y = u(y1);
    sys_pts_[e][1].x = u(x2);
    sys_pts_[e][1].y = u(y2);
    if (kEdgeDefs[e].kind == 2) {  // an arrow head: down, out, back, out
      sys_pts_[e][2].x = u(x2 - 5);
      sys_pts_[e][2].y = u(y2 - 6);
      sys_pts_[e][3] = sys_pts_[e][1];
      sys_pts_[e][4].x = u(x2 + 5);
      sys_pts_[e][4].y = u(y2 - 6);
      n = 5;
    }
    sys_lines_[e] = make_line(p, sys_pts_[e], n, u(3), l.rule);
  }
  for (int n = 0; n < kNodes; ++n) {
    const NodeDef& d = kNodeDefs[n];
    Node& nd = node_[n];
    nd.box = rect(p, u(d.x), u(d.y), u(d.w), u(d.h), l.panel, u(5));
    nd.stripe = rect(nd.box, 0, 0, u(3), u(d.h), l.unknown, 0);
    nd.name = text(nd.box, l.line, l.muted, u(8), u(3), u(d.w - 12), LV_TEXT_ALIGN_LEFT, tr(d.name));
    nd.value = text(nd.box, l.line, l.fg, u(8), u(d.h > kRh ? d.h / 2 - 6 : 20), u(d.w - 12));
  }
  /* The engine: a block with a cylinder head, drawn, not to scale. */
  {
    const NodeDef& e = kNodeDefs[kNdEngine];
    for (int i = 0; i < 6; ++i) rect(node_[kNdEngine].box, u(10 + i * 12), u(e.h - 30), u(9), u(18), l.track, u(2));
  }
  /* The detail panel. */
  lv_obj_t* panel = rect(p, u(432), u(4), u(200), u(186), l.panel, u(6));
  sys_title_ = text(panel, l.item, l.fg, u(10), u(4), u(180));
  sys_state_ = text(panel, l.line, l.muted, u(10), u(26), u(180));
  sys_reason_ = para(panel, l.line, l.muted, u(10), u(42), u(180), 2);
  sys_evidence_ = text(panel, l.line, l.faint, u(10), u(76), u(180));
  for (int i = 0; i < 6; ++i) {
    sys_row_name_[i] = text(panel, l.line, l.muted, u(10), u(94 + i * 15), u(104));
    sys_row_value_[i] = text(panel, l.line, l.fg, u(112), u(94 + i * 15), u(80), LV_TEXT_ALIGN_RIGHT);
  }
  sys_note_ = para(p, l.line, l.faint, u(kC0 + 2), u(kR3 + 4), u(146), 2);
  set_text(sys_note_, tr(T_SCHEMATIC));
}

void Screens::build_trends() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewTrends] = make_layer(screen_);
  rect(p, u(8), u(4), u(418), u(186), l.panel, u(6));
  make_chart(&tr_chart_, p, 60, 18, 356, 140);
  lv_obj_t* panel = rect(p, u(432), u(4), u(200), u(186), l.panel, u(6));
  tr_name_ = text(panel, l.item, l.fg, u(10), u(4), u(180));
  tr_value_ = text(panel, l.big, l.fg, u(10), u(26), u(124), LV_TEXT_ALIGN_LEFT, "-");
  tr_unit_ = text(panel, l.item, l.muted, u(136), u(36), u(56));
  tr_quality_ = text(panel, l.line, l.muted, u(10), u(62), u(180));
  tr_trend_ = text(panel, l.line, l.fg, u(10), u(80), u(180));
  for (int i = 0; i < 3; ++i) tr_stats_[i] = text(panel, l.line, l.fg, u(10), u(102 + i * 18), u(180));
  tr_window_ = text(panel, l.line, l.muted, u(10), u(164), u(180), LV_TEXT_ALIGN_LEFT, tr(T_WINDOW_10MIN));
}

void Screens::build_expert() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewExpert] = make_layer(screen_);
  for (int i = 0; i < 9; ++i) {
    ex_row_[i] = rect(p, u(8), u(4 + i * 20), u(414), u(19), i % 2 ? l.bg : l.panel, u(3));
    ex_name_[i] = text(ex_row_[i], l.line, l.fg, u(8), u(2), u(190));
    ex_value_[i] = text(ex_row_[i], l.line, l.fg, u(198), u(2), u(116), LV_TEXT_ALIGN_RIGHT);
    ex_q_[i] = text(ex_row_[i], l.line, l.muted, u(318), u(2), u(90), LV_TEXT_ALIGN_RIGHT);
  }
  lv_obj_t* panel = rect(p, u(428), u(4), u(204), u(186), l.panel, u(6));
  ex_d_name_ = text(panel, l.item, l.fg, u(10), u(4), u(184));
  ex_d_value_ = text(panel, l.big, l.fg, u(10), u(26), u(184));
  ex_d_source_ = text(panel, l.line, l.muted, u(10), u(60), u(184));
  ex_d_quality_ = text(panel, l.line, l.muted, u(10), u(76), u(184));
  ex_d_stats_ = text(panel, l.line, l.fg, u(10), u(94), u(184));
  ex_d_guide_ = text(panel, l.line, l.muted, u(10), u(110), u(184));
  ex_d_explain_ = para(panel, l.line, l.muted, u(10), u(126), u(184), 2);
  ex_d_pos_ = text(panel, l.line, l.faint, u(10), u(166), u(184), LV_TEXT_ALIGN_RIGHT);
}

void Screens::build_locked() {
  const Look& l = look_;
  locked_ = make_layer(screen_);
  text(locked_, l.title, l.fg, u(40), u(64), u(560), LV_TEXT_ALIGN_CENTER, tr(T_LOCKED_TITLE));
  text(locked_, l.item, l.muted, u(40), u(100), u(560), LV_TEXT_ALIGN_CENTER, tr(T_LOCKED_TEXT));
}

void Screens::show_layer(int view) {
  for (int v = 0; v < kViewCount; ++v)
    if (layer_[v]) set_visible(layer_[v], v == view && allowed(v, drive_, false));
  const bool locked = !allowed(view, drive_, false) && !view_is_page(view);
  set_visible(locked_, locked);
}

bool Screens::allowed(int view, int drive, bool demo) {
  (void)demo;
  if (drive == kDriveParked) return true;
  switch (view) {
    case kViewOverview:
    case kViewEssential:
    case kViewAdvanced:
    case kViewTrip: return true;
    case kViewSources: return drive == kDriveUnknown;
    default: return false;
  }
}

void Screens::set_view(int view) {
  if (view < 0 || view >= kViewCount) return;
  if (view != view_) {
    if (is_page_view()) page_focus_[view_] = page_.focus;
    focus_ = false;
    dialog_open_ = false;
  }
  view_ = view;
  if (is_page_view()) page_.focus = page_focus_[view_];
  show_layer(view_);
}

void Screens::prompt_developer() {
  if (drive_ != kDriveParked) return;
  set_view(kViewSources);
  dialog_ = nbt::ui::Dialog();
  dialog_.title = tr(T_DEV_MODE);
  dialog_.text = tr(T_DEV_PROMPT);
  dialog_.lines = 4;
  dialog_.items[0] = tr(T_DEV_ENABLE);
  dialog_.items[1] = tr(T_DEV_KEEP_OFF);
  dialog_.items[2] = tr(T_DEV_LATER);
  dialog_.item_count = 3;
  dialog_.focus = 2;
  dialog_open_ = true;
  dialog_kind_ = 3;
  page_.dialog = &dialog_;
}

void Screens::set_advanced(int set) { adv_set_ = set >= 0 && set < kAdvSetCount ? set : 0; }

bool Screens::focusable() const {
  return view_ == kViewOverview || view_ == kViewSystems || view_ == kViewTrends || view_ == kViewExpert;
}

void Screens::step_view(int delta, const UiState& s) {
  int v = view_;
  for (int i = 0; i < kViewCount; ++i) {
    v = (v + delta + kViewCount) % kViewCount;
    if (allowed(v, drive_, s.demo)) break;
  }
  set_view(v);
}

void Screens::move_selection(int delta, const UiState& s) {
  switch (view_) {
    case kViewOverview: ov_sel_ = (ov_sel_ + delta + kSysCount) % kSysCount; break;
    case kViewSystems: sys_sel_ = (sys_sel_ + delta + kNodes) % kNodes; break;
    case kViewTrends: {
      int sig = tr_sel_;
      for (int i = 0; i < kSignalCount; ++i) {
        sig = (sig + delta + kSignalCount) % kSignalCount;
        const int q = signal_def(sig).quantity;
        if (q != kQState && q != kQNone && has_value(s.snap->r[sig])) break;
        if (signal_is_custom(sig) && has_value(s.snap->r[sig])) break;
      }
      tr_sel_ = sig;
      break;
    }
    case kViewExpert: {
      int count = 0;
      for (int i = 0; i < kSignalCount; ++i) count += !signal_is_custom(i) || s.snap->r[i].time_ms ? 1 : 0;
      ex_sel_ = (ex_sel_ + delta + count) % count;
      break;
    }
    default: break;
  }
}

Command Screens::on_nav(const nbt::ui::NavEvent& e, const UiState& s) {
  using namespace nbt::ui;
  switch (e.key) {
    case kNavQuit: return kCmdQuit;
    case kNavLeft: step_view(-1, s); return kCmdNone;
    case kNavRight: step_view(1, s); return kCmdNone;
    case kNavPrev:
    case kNavUp:
      if (focus_) move_selection(-1, s);
      else step_view(-1, s);
      return kCmdNone;
    case kNavNext:
    case kNavDown:
      if (focus_) move_selection(1, s);
      else step_view(1, s);
      return kCmdNone;
    case kNavSelect:
      if (!allowed(view_, drive_, s.demo)) return kCmdNone;
      if (view_ == kViewAdvanced) return kCmdNextAdvanced;  // a push: the next set
      if (focus_ && view_ == kViewOverview) {
        sys_sel_ = kSysNode[kOverviewOrder[ov_sel_]];
        if (allowed(kViewSystems, drive_, s.demo)) {
          set_view(kViewSystems);
          focus_ = true;
        }
        return kCmdNone;
      }
      if (focusable()) focus_ = true;
      return kCmdNone;
    case kNavBack:
      if (focus_) focus_ = false;
      else if (view_ != kViewOverview) set_view(kViewOverview);
      return kCmdNone;
    case kNavOption:
      if (view_ == kViewAdvanced) return kCmdNextAdvanced;
      return kCmdNone;
    default: return kCmdNone;
  }
}

Command Screens::on_action(const nbt::ui::Action& a, const UiState& s) {
  using namespace nbt::ui;
  if (is_page_view()) page_focus_[view_] = page_.focus;  // the kit moved it
  if (dialog_open_) {
    if (a.kind == Action::kAnswer) {
      dialog_open_ = false;
      page_.dialog = NULL;
      if (dialog_kind_ == 3)
        return drive_ != kDriveParked ? kCmdNone : a.index == 0 ? kCmdDevOn : a.index == 1 ? kCmdDevOff : kCmdNone;
      if (a.index != 0) return kCmdNone;
      return dialog_kind_ == 0 ? kCmdMarkService : dialog_kind_ == 2 ? kCmdMarkBrake : kCmdNone;
    }
    if (a.kind == Action::kDismiss) {
      dialog_open_ = false;
      page_.dialog = NULL;
    }
    return a.kind == Action::kQuit ? kCmdQuit : kCmdNone;
  }
  switch (a.kind) {
    case Action::kQuit: return kCmdQuit;
    case Action::kBack: set_view(kViewOverview); return kCmdNone;
    case Action::kOther:
      if (a.event.key == kNavLeft) step_view(-1, s);
      else if (a.event.key == kNavRight) step_view(1, s);
      return kCmdNone;
    case Action::kChoose:
      if (view_ == kViewSources && a.index == 0 && drive_ == kDriveParked) {
        prompt_developer();
        return kCmdNone;
      }
      if (view_ == kViewFaults && a.index > 0) {
        open_fault_dialog(s, static_cast<int>(a.index) - 1);
        return kCmdNone;
      }
      if (view_ == kViewTrip && a.index == 1 && drive_ == kDriveParked && wall_valid(s.wall)) {
        dialog_ = Dialog();
        dialog_.title = tr(T_SERVICE_BRAKE);
        dialog_.text = tr(T_SERVICE_BRAKE_CONFIRM);
        dialog_.lines = 3;
        dialog_.items[0] = tr(T_DLG_MARK);
        dialog_.items[1] = tr(T_DLG_CANCEL);
        dialog_.item_count = 2;
        dialog_.focus = 1;
        dialog_open_ = true;
        dialog_kind_ = 2;
        page_.dialog = &dialog_;
        return kCmdNone;
      }
      if (a.index != 0) return kCmdNone;
      if (view_ == kViewFaults) return kCmdReadFaults;
      if (view_ == kViewReport) return kCmdSaveReport;
      if (view_ == kViewTrip && drive_ == kDriveParked && has_value(s.snap->r[kOdometer])) {
        char km[24];
        snprintf(km, sizeof(km), "%.0f %s", static_cast<double>(units_convert(kQDistance, s.snap->r[kOdometer].value, s.units)),
                 units_label(kQDistance, s.units));
        nbt::ui::textf(dlg_text_, sizeof(dlg_text_), tr(T_SERVICE_CONFIRM), km);
        dialog_ = Dialog();
        dialog_.title = tr(T_SERVICE_OIL);
        dialog_.text = dlg_text_;
        dialog_.lines = 2;
        dialog_.items[0] = tr(T_DLG_MARK);
        dialog_.items[1] = tr(T_DLG_CANCEL);
        dialog_.item_count = 2;
        dialog_.focus = 1;
        dialog_open_ = true;
        dialog_kind_ = 0;
        page_.dialog = &dialog_;
      }
      return kCmdNone;
    default: return kCmdNone;
  }
}

void Screens::open_fault_dialog(const UiState& s, int index) {
  if (index < 0 || index >= s.dtc_count) return;
  const Dtc& d = s.dtcs[index];
  char code[8];
  if (d.kind == kDtcUnit) dtc_unit_text(d.code, code);
  else dtc_obd_text(static_cast<uint16_t>(d.code), code);
  const char* unit = ecu_name(d.ecu);
  snprintf(dlg_title_, sizeof(dlg_title_), "%s · %s %02X", code, unit ? unit : "ECU", d.ecu);
  fault_explain(d, dlg_text_, sizeof(dlg_text_));
  dialog_ = nbt::ui::Dialog();
  dialog_.title = dlg_title_;
  dialog_.text = dlg_text_;
  dialog_.lines = 5;
  dialog_.items[0] = tr(T_DLG_CLOSE);
  dialog_.item_count = 1;
  dialog_.focus = 0;
  dialog_open_ = true;
  dialog_kind_ = 1;
  page_.dialog = &dialog_;
}

// ---------------------------------------------------------------- updates

void Screens::update(const UiState& s) {
  now_ = s.snap->now_ms;
  const int drive = s.health->drive;
  if (drive != drive_) {
    drive_ = drive;
    if (drive_ != kDriveParked && dialog_open_ && dialog_kind_ == 3) { dialog_open_ = false; page_.dialog = NULL; }
    if (!allowed(view_, drive_, s.demo)) {
      snprintf(toast_, sizeof(toast_), "%s", tr(T_LOCKED_TEXT));
      toast_until_ = now_ + 5000;
      set_view(drive_ == kDriveMoving ? kViewEssential : view_);
    }
    show_layer(view_);
  }
  if (toast_[0] && now_ > toast_until_) toast_[0] = 0;
  if (is_page_view()) {
    if (!allowed(view_, drive_, s.demo)) {
      set_view(kViewOverview);
    } else {
      switch (view_) {
        case kViewTrip: fill_trip(s); break;
        case kViewFaults: fill_faults(s); break;
        case kViewReport: fill_report(s); break;
        default: fill_sources(s); break;
      }
      if ((s.demo || s.replay) && !page_.status) page_.status = tr(s.replay ? T_REPLAY : T_DEMO);
      return;
    }
  }
  update_frame(s);
  if (!allowed(view_, drive_, s.demo)) return;
  switch (view_) {
    case kViewOverview: update_overview(s); break;
    case kViewEssential: update_essential(s); break;
    case kViewAdvanced: update_advanced(s); break;
    case kViewBattery: update_battery(s); break;
    case kViewDiesel: update_diesel(s); break;
    case kViewSystems: update_systems(s); break;
    case kViewTrends: update_trends(s); break;
    case kViewExpert: update_expert(s); break;
    default: break;
  }
}

void Screens::update_frame(const UiState& s) {
  const Look& l = look_;
  if (view_ == kViewAdvanced) {
    char t[64];
    snprintf(t, sizeof(t), "%s · %s", tr(kViewText[view_]), tr(kAdvText[adv_set_]));
    set_text(title_, t);
  } else {
    set_text(title_, tr(kViewText[view_]));
  }
  /* The tier after the title, where there is room before the marks. */
  {
    const char* t = lv_label_get_text(title_);
    const int32_t tw = nbt::ui::draw::text_width(t, l.item);
    const char* tn = tr(kTierText[kViewTier[view_]]);
    const int32_t pw = nbt::ui::draw::text_width(tn, l.line) + u(14);
    const int32_t x = u(14) + tw + u(8), room = u(296) - x;
    const bool show_tier = room >= pw && strcmp(t, tn) != 0;
    set_visible(tier_, show_tier);
    if (show_tier) {
      lv_obj_set_x(tier_, x);
      set_width(tier_, pw);
      set_text(tier_, tn);
    }
  }
  for (int v = 0; v < kViewCount; ++v) {
    set_bg(dots_[v], v == view_ ? l.accent : allowed(v, drive_, s.demo) ? l.muted : l.faint);
    set_width(dots_[v], u(6));
  }
  set_visible(chip_demo_, s.demo || s.replay);
  set_text(chip_demo_text_, tr(s.replay ? T_REPLAY : T_DEMO));
  char st[64];
  const TextId drive = drive_ == kDriveParked ? T_DRIVE_PARKED : drive_ == kDriveMoving ? T_DRIVE_MOVING : T_DRIVE_UNKNOWN;
  char n[12];
  snprintf(n, sizeof(n), "%d", s.snap->live);
  char live[32];
  nbt::ui::textf(live, sizeof(live), tr(T_SRC_VALUES), n);
  snprintf(st, sizeof(st), "%s · %s", tr(drive), live);
  /* Never hide the moving/unknown/parked state behind a truncated counter. */
  if (nbt::ui::draw::text_width(st, l.line) > u(148))
    snprintf(st, sizeof(st), "%s", tr(drive));
  set_text(status_, st);
  if (toast_[0]) {
    set_text(hint_, toast_);
    set_text_color(hint_, l.warn);
  } else {
    set_text(hint_, tr(view_ == kViewAdvanced ? T_HINT_ADVANCED : focus_ ? T_HINT_FOCUS : T_HINT_BROWSE));
    set_text_color(hint_, l.muted);
  }
}

void Screens::update_overview(const UiState& s) {
  const Look& l = look_;
  const HealthReport& h = *s.health;
  /* The verdict: findings first; otherwise how much was checked. */
  char line[128];
  if (h.findings && h.worst_system >= 0) {
    snprintf(line, sizeof(line), "%s: %s", verdict_text(h.overall), system_text(h.worst_system));
  } else if (!h.considered || (!h.checked && !h.partial)) {
    snprintf(line, sizeof(line), "%s", tr(T_VERDICT_UNKNOWN));
  } else {
    snprintf(line, sizeof(line), "%s", tr(h.checked == h.considered ? T_VERDICT_NONE_ALL : T_VERDICT_NONE));
  }
  set_text(ov_verdict_, line);
  set_text_color(ov_verdict_, h.findings ? level_color(l, h.overall) : l.fg);
  /* The ring: checked, partly, not checked; findings colour their share. */
  const int total = h.considered ? h.considered : 1;
  const int parts[3] = {h.checked, h.partial, h.unchecked};
  const uint32_t colors[3] = {h.findings && h.overall >= kLvlWarn ? level_color(l, h.overall) : l.ok,
                              status_color(l, kStPartial), l.muted};
  int at = 0;
  for (int i = 0; i < 3; ++i) {
    const int span = parts[i] * 270 / total;
    const int gap = span > 6 ? 3 : 0;
    set_visible(ov_ring_[i], span > 0);
    if (span > 0) {
      lv_arc_set_bg_angles(ov_ring_[i], static_cast<lv_value_precise_t>(at), static_cast<lv_value_precise_t>(at + span - gap));
      lv_obj_set_style_arc_color(ov_ring_[i], lv_color_hex(colors[i]), LV_PART_MAIN);
    }
    at += span;
  }
  set_visible(ov_ring_[3], false);
  char frac[16];
  if (h.considered) count_text(h.checked, h.considered, frac, sizeof(frac));
  else snprintf(frac, sizeof(frac), "-");
  set_text(ov_frac_, frac);
  static const TextId kLegend[3] = {T_COV_CHECKED, T_COV_PARTIAL, T_COV_UNCHECKED};
  for (int i = 0; i < 3; ++i) {
    char n[8];
    snprintf(n, sizeof(n), "%d", parts[i]);
    nbt::ui::textf(line, sizeof(line), tr(kLegend[i]), n);
    set_text(ov_legend_[i], line);
    set_bg(ov_legend_dot_[i], colors[i]);
  }
  /* The legend packed after its text, not on fixed columns. */
  {
    int32_t x = u(152);
    for (int i = 0; i < 3; ++i) {
      lv_obj_set_x(ov_legend_dot_[i], x);
      lv_obj_set_x(ov_legend_[i], x + u(12));
      const int32_t tw = nbt::ui::draw::text_width(lv_label_get_text(ov_legend_[i]), l.line);
      set_width(ov_legend_[i], tw + u(4));
      x += u(12) + tw + u(18);
    }
  }
  for (int k = 0; k < kSysCount; ++k) {
    const SystemHealth& sh = h.sys[k];
    const uint32_t c = status_color(l, sh.status);
    set_bg(ov_stripe_[k], sh.status == kStOk ? mix(l.ok, l.panel, 175) : c);
    /* The icon: filled for a verdict (OK or a finding), hollow for
     * anything not fully checked. */
    const bool filled = sh.status == kStOk || sh.status >= kStNote;
    set_bg(ov_icon_[k], c);
    lv_obj_set_style_bg_opa(ov_icon_[k], filled ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    set_border(ov_icon_[k], c, filled ? 0 : u(2));
    lv_obj_set_style_radius(ov_icon_[k], sh.status == kStNotMonitored ? u(2) : u(5), 0);
    /* The status in words (the bar under it shows the coverage); a finding
     * names its value. */
    if (sh.level >= kLvlInfo && sh.signal >= 0) {
      snprintf(line, sizeof(line), "%s: %s", status_text(sh.status), signal_short(sh.signal, s.defs));
    } else {
      snprintf(line, sizeof(line), "%s", status_text(sh.status));
    }
    set_text(ov_state_[k], line);
    set_text_color(ov_state_[k], sh.status >= kStNote || sh.status == kStOk ? c : l.muted);
    set_text_color(ov_name_[k], sh.status <= kStNotReported ? l.muted : l.fg);
    const int32_t full = lv_obj_get_style_width(ov_cov_track_[k], LV_PART_MAIN);
    set_width(ov_cov_fill_[k], sh.key_total ? full * sh.key_live / sh.key_total : 0);
    set_bg(ov_cov_fill_[k], c);
    const bool sel = focus_ && kOverviewOrder[ov_sel_] == k;
    set_bg(ov_card_[k], sel ? l.panel_hi : l.panel);
    set_border(ov_card_[k], sel ? l.accent : sh.status >= kStNote ? mix(c, l.panel, 80) : l.rule,
               sel ? u(2) : u(1));
  }
}

void Screens::update_tile(Tile* t, int sig, const UiState& s, bool spark) {
  const Look& l = look_;
  const Reading& r = s.snap->r[sig];
  if (t->sig != sig) {
    t->sig = sig;
    set_text(t->name, signal_short(sig, s.defs));
  }
  char v[24];
  signal_value_text(sig, r, s.defs, s.units, v, sizeof(v));
  set_text(t->value, v);
  const int level = signal_level(sig, r);
  const bool alarming = !spark && fresh(r) && level >= kLvlWarn;
  set_text_color(t->value, alarming ? level_color(l, level) : fresh(r) ? l.fg : l.muted);
  if (!spark) set_border(t->box, alarming ? mix(level_color(l, level), l.panel, 70) : l.rule, u(1));
  set_text(t->unit, has_value(r) && signal_def(sig).quantity != kQState ? signal_unit(sig, s.defs, s.units) : "");
  /* Live, simulated and replayed values carry a dot (the chip says which);
   * any other quality is spelled out. */
  const bool plain = !alarming && (r.quality == kQualLive || r.quality == kQualSimulated || r.quality == kQualReplayed);
  set_text(t->quality, alarming ? level_text(level) : plain ? "" : quality_text(r.quality));
  set_text_color(t->quality, alarming ? level_color(l, level) : quality_color(l, r.quality));
  set_visible(t->dot, plain);
  set_bg(t->dot, quality_color(l, r.quality));
  set_width(t->name, u(plain ? t->w - 28 : t->w - 92));
  const SignalDef& d = signal_def(sig);
  if (t->bar_fill) {
    float f = 0;
    if (fresh(r) && d.hi > d.lo) f = (r.value - d.lo) / (d.hi - d.lo);
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    const int32_t full = lv_obj_get_style_width(t->bar_track, LV_PART_MAIN);
    set_width(t->bar_fill, static_cast<int32_t>(full * f));
    set_bg(t->bar_fill, level == kLvlUnknown ? l.muted : level >= kLvlWarn ? level_color(l, level) : l.data);
    /* The guidance limit on the bar. */
    const float lim = d.warn_hi != kNoLimit ? d.warn_hi : d.warn_lo != kNoLimit ? d.warn_lo : kNoLimit;
    if (lim != kNoLimit && d.hi > d.lo) {
      const float fm = (lim - d.lo) / (d.hi - d.lo);
      lv_obj_set_x(t->bar_mark, u(9) + static_cast<int32_t>(full * (fm < 0 ? 0 : fm > 1 ? 1 : fm)));
      set_visible(t->bar_mark, true);
    } else {
      set_visible(t->bar_mark, false);
    }
  }
  if (spark) {
    float hist[kHistoryPoints];
    const int n = s.store->history(sig, hist, 60);
    float lo = HUGE_VALF, hi = -HUGE_VALF;
    for (int i = 0; i < n; ++i) {
      if (hist[i] == hist[i]) {
        if (hist[i] < lo) lo = hist[i];
        if (hist[i] > hi) hi = hist[i];
      }
    }
    if (lo > hi) lo = d.lo, hi = d.hi;
    if (hi - lo < 1e-3f) lo -= 1, hi += 1;
    const int32_t w = lv_obj_get_style_width(t->box, LV_PART_MAIN) / nbt::ui::draw::density();
    draw_series(t->spark, t->pts, 4, hist, n, 9, 50, w - 18, 20, lo, hi, level >= kLvlWarn ? level_color(l, level) : l.data);
    char mm[64];
    if (r.samples && d.quantity != kQState) {
      char a[16], b[16];
      format_value(a, sizeof(a), units_convert(d.quantity, r.min, s.units), units_decimals(d.quantity, d.decimals, s.units));
      format_value(b, sizeof(b), units_convert(d.quantity, r.max, s.units), units_decimals(d.quantity, d.decimals, s.units));
      snprintf(mm, sizeof(mm), "%s %s  %s %s", tr(T_MIN), a, tr(T_MAX), b);
    } else {
      snprintf(mm, sizeof(mm), "%s", has_value(r) ? "" : quality_text(r.quality));
    }
    set_text(t->extra, mm);
  }
}

void Screens::update_essential(const UiState& s) {
  const Look& l = look_;
  const Reading& rpm = s.snap->r[kRpm];
  char v[24], rpm_label[36];
  signal_value_text(kRpm, rpm, s.defs, s.units, v, sizeof(v));
  snprintf(rpm_label, sizeof(rpm_label), "%s rpm", v);
  set_text(es_rpm_, rpm_label);
  set_text_color(es_rpm_, fresh(rpm) ? l.fg : l.muted);
  set_text(es_rpm_q_, fresh(rpm) ? "" : quality_text(rpm.quality));
  set_text_color(es_rpm_q_, quality_color(l, rpm.quality));
  const float max = signal_def(kRpm).hi;
  const float bounded = rpm.value > max ? max : rpm.value < 0 ? 0 : rpm.value;
  const int angle = fresh(rpm) ? static_cast<int>(bounded * 270.0f / max) : 0;
  if (lv_arc_get_angle_end(es_arc_) != angle) lv_arc_set_angles(es_arc_, 0, angle);
  lv_obj_set_style_arc_color(es_arc_, lv_color_hex(l.data), LV_PART_INDICATOR);
  char g[8], sp[16];
  const Reading& gear = s.snap->r[kGear];
  const Reading& speed = s.snap->r[kSpeed];
  signal_value_text(kGear, gear, s.defs, s.units, g, sizeof(g));
  signal_value_text(kSpeed, speed, s.defs, s.units, sp, sizeof(sp));
  set_text(es_sub_, g);
  set_text_color(es_sub_, fresh(gear) ? l.fg : l.muted);
  set_text(es_gear_q_, fresh(gear) ? "" : quality_text(gear.quality));
  set_text_color(es_gear_q_, quality_color(l, gear.quality));
  set_text(es_speed_, sp);
  set_text_color(es_speed_, fresh(speed) ? l.fg : l.muted);
  set_text(es_speed_q_, fresh(speed) ? tr(T_SIG_SPEED) : quality_text(speed.quality));
  set_text_color(es_speed_q_, fresh(speed) ? l.muted : quality_color(l, speed.quality));
  set_text(es_speed_unit_, has_value(speed) ? units_label(kQSpeed, s.units) : "");
  /* A badge for what matters while driving: a regeneration (keep driving),
   * or a weak charge. */
  const bool regen = s.regen && s.regen->active();
  const bool low_charge = s.charge.state == kChgDischarging && s.health->engine_running;
  set_visible(es_badge_, regen || low_charge);
  if (regen) {
    set_text(es_badge_text_, tr(s.regen->estimated() ? T_REGEN_ACTIVE_EST : T_REGEN_ACTIVE));
    set_bg(es_badge_, mix(l.info, l.panel, 150));
  } else if (low_charge) {
    set_text(es_badge_text_, charge_text(s.charge.state));
    set_bg(es_badge_, mix(l.warn, l.panel, 150));
  }
  /* The four tiles, each the first of its candidates that has a value. */
  static const int8_t kPick[4][3] = {{kCoolant, -1, -1},
                                     {kOilTemp, -1, -1},
                                     {kModuleVoltage, kBatteryVoltage, kBatteryCharge},
                                     {kFuelLitres, kFuelLevelPct, kRange}};
  for (int i = 0; i < 4; ++i) {
    int sig = kPick[i][0];
    for (int k = 0; k < 3 && kPick[i][k] >= 0; ++k) {
      if (has_value(s.snap->r[kPick[i][k]])) {
        sig = kPick[i][k];
        break;
      }
    }
    update_tile(&es_tile_[i], sig, s, false);
  }
}

void Screens::update_advanced(const UiState& s) {
  for (int i = 0; i < 8; ++i) update_tile(&adv_tile_[i], kAdvSets[adv_set_][i], s, true);
}

void Screens::update_battery(const UiState& s) {
  const Look& l = look_;
  const Snapshot& sn = *s.snap;
  /* State of charge: the battery sensor through iDrive. */
  const Reading& soc = sn.r[kBatteryCharge];
  char v[48], line[128];
  const int32_t full = u(146) - u(8);
  if (fresh(soc)) {
    float f = soc.value / 100.0f;
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    set_width(bt_fill_, static_cast<int32_t>(full * f));
    const int lv = signal_level(kBatteryCharge, soc);
    set_bg(bt_fill_, lv >= kLvlWarn ? (lv == kLvlCrit ? l.warn : l.info) : l.ok);
    signal_value_text(kBatteryCharge, soc, s.defs, s.units, v, sizeof(v));
    snprintf(line, sizeof(line), "%s %%", v);
    set_text(bt_soc_, line);
  } else {
    set_width(bt_fill_, 0);
    set_text(bt_soc_, "-");
  }
  set_text_color(bt_soc_, fresh(soc) ? l.fg : l.muted);
  set_text(bt_soc_cap_, tr(T_BAT_SOC));
  const Reading& soh = sn.r[kBatterySoh];
  value_with_unit(kBatterySoh, soh, s.defs, s.units, v, sizeof(v));
  snprintf(line, sizeof(line), "%s %s", tr(T_BAT_SOH), has_value(soh) ? v : quality_text(soh.quality));
  set_text(bt_soh_, line);
  /* A missing health figure in the small font, so its state fits. */
  lv_obj_set_style_text_font(bt_soh_, has_value(soh) ? l.item : l.line, 0);
  set_text_color(bt_soh_, fresh(soh) ? (signal_level(kBatterySoh, soh) >= kLvlWarn ? l.warn : l.fg) : l.muted);
  const bool ibs = has_value(sn.r[kBatteryCurrent]) || has_value(soh) || has_value(sn.r[kBatteryTemp]);
  set_text(bt_src_, has_value(soc) ? source_text(soc.source) : quality_text(soc.quality));
  /* Charge state. */
  const ChargeView& c = s.charge;
  set_text(bt_state_, charge_text(c.state));
  set_text_color(bt_state_, c.state == kChgDischarging ? l.warn : c.state == kChgCharging ? l.ok : l.fg);
  set_text(bt_state_q_, c.state == kChgUnknown ? "" : tr(c.measured ? T_MEASURED : T_ESTIMATED_V));
  const int rows[5] = {c.voltage_signal >= 0 ? c.voltage_signal : kModuleVoltage, kBatteryCurrent, kBatteryTemp,
                       kAlternatorLoad, kEngineState};
  for (int i = 0; i < 5; ++i) {
    const int sig = rows[i];
    if (i == 4) {
      /* The session's lowest voltage. */
      set_text(bt_row_name_[i], tr(T_BAT_MIN_SESSION));
      const Reading& r = sn.r[rows[0]];
      if (r.samples) {
        format_value(v, sizeof(v), r.min, 2);
        snprintf(line, sizeof(line), "%s V", v);
      } else {
        snprintf(line, sizeof(line), "-");
      }
      set_text(bt_row_value_[i], line);
      set_text_color(bt_row_value_[i], r.samples ? l.fg : l.muted);
      continue;
    }
    set_text(bt_row_name_[i], signal_short(sig, s.defs));
    const Reading& r = sn.r[sig];
    value_with_unit(sig, r, s.defs, s.units, v, sizeof(v));
    set_text(bt_row_value_[i], has_value(r) ? v : quality_text(r.quality));
    set_text_color(bt_row_value_[i], fresh(r) ? l.fg : l.muted);
  }
  set_text(bt_note_, tr(ibs ? T_BAT_NOTE : T_BAT_NO_IBS));
  /* The voltage chart with its bands: rest-low 12.2 V, charging 13.3 V, high 15.3 V. */
  float lo = 0, hi = 0;
  update_chart(&bt_chart_, rows[0], s, false, &lo, &hi);
  const float bands[3] = {12.2f, 13.3f, 15.3f};
  const uint32_t bc[3] = {l.warn, l.ok, l.warn};
  for (int i = 0; i < 3; ++i) {
    const bool in = hi > lo && bands[i] >= lo && bands[i] <= hi;
    set_visible(bt_chart_.band[i], in);
    if (in) {
      const int32_t y = u(bt_chart_.y) + static_cast<int32_t>(u(bt_chart_.h) * (1.0f - (bands[i] - lo) / (hi - lo)));
      bt_chart_.band_pts[i][0].y = bt_chart_.band_pts[i][1].y = y;
      lv_line_set_points(bt_chart_.band[i], bt_chart_.band_pts[i], 2);
      lv_obj_set_style_line_color(bt_chart_.band[i], lv_color_hex(bc[i]), 0);
    }
  }
  const Reading& r = sn.r[rows[0]];
  if (r.samples) {
    char a[16], b[16];
    format_value(a, sizeof(a), r.min, 2);
    format_value(b, sizeof(b), r.max, 2);
    snprintf(line, sizeof(line), "%s %s · %s %s V", tr(T_MIN), a, tr(T_MAX), b);
  } else {
    line[0] = 0;
  }
  set_text(bt_chart_stats_, line);
}

void Screens::update_diesel(const UiState& s) {
  const Look& l = look_;
  const Snapshot& sn = *s.snap;
  char v[48], line[160];
  /* The filter's load: the DDE's own percentage where a definition gives
   * it, else the distance since the last regeneration against its average
   * (calculated). */
  const Reading& load = sn.r[kDpfLoad];
  const Reading& since = sn.r[kDpfSinceRegen];
  const Reading& avg = sn.r[kDpfAvgRegen];
  float pct = -1;
  bool calc = false;
  if (fresh(load)) {
    pct = load.value;
  } else if (fresh(since) && fresh(avg) && avg.value > 50.0f) {
    pct = since.value * 100.0f / avg.value;
    calc = true;
  }
  set_visible(ds_dpf_arc_, pct >= 0);
  if (pct >= 0) {
    const int span = static_cast<int>((pct > 150 ? 150 : pct) * 180.0f / 150.0f);
    lv_arc_set_bg_angles(ds_dpf_arc_, 0, static_cast<lv_value_precise_t>(span > 1 ? span : 1));
    lv_obj_set_style_arc_color(ds_dpf_arc_, lv_color_hex(pct > 100 ? l.warn : l.data), LV_PART_MAIN);
    snprintf(v, sizeof(v), "%.0f %%", static_cast<double>(pct));
    set_text(ds_dpf_value_, v);
  } else {
    set_text(ds_dpf_value_, "-");
  }
  set_text(ds_dpf_cap_, pct < 0 ? tr(T_DPF_NO_LOAD) : tr(calc ? T_DPF_OF_INTERVAL : T_DPF_LOAD_ECU));
  const bool active = s.regen && s.regen->active();
  if (active) {
    char m[16];
    snprintf(m, sizeof(m), "%u", static_cast<unsigned>(s.regen->active_s() / 60u));
    char a[96];
    nbt::ui::textf(a, sizeof(a), tr(T_REGEN_FOR), m);
    snprintf(line, sizeof(line), "%s · %s", tr(s.regen->estimated() ? T_REGEN_ACTIVE_EST : T_REGEN_ACTIVE), a);
    set_text_color(ds_regen_, l.info);
  } else {
    const bool known = fresh(sn.r[kDpfInTemp]) || fresh(sn.r[kEgt]) || fresh(sn.r[kDpfRegen]);
    snprintf(line, sizeof(line), "%s", tr(known ? T_REGEN_IDLE : T_REGEN_UNKNOWN));
    set_text_color(ds_regen_, l.muted);
  }
  set_text(ds_regen_, line);
  const int dpf_rows[4] = {kDpfSinceRegen, kDpfAvgRegen, kDpfInTemp, kDpfDeltaP};
  for (int i = 0; i < 4; ++i) {
    const Reading& r = sn.r[dpf_rows[i]];
    set_text(ds_dpf_row_name_[i], signal_short(dpf_rows[i], s.defs));
    value_with_unit(dpf_rows[i], r, s.defs, s.units, v, sizeof(v));
    set_text(ds_dpf_row_value_[i], has_value(r) ? v : quality_text(r.quality));
    set_text_color(ds_dpf_row_value_[i], fresh(r) ? l.fg : l.muted);
  }
  /* Regenerations: the last six, bar length = distance before it. */
  float maxd = 1;
  for (int i = 0; i < s.regen_count && i < 4; ++i)
    if (s.regens[i].since_before_km > maxd) maxd = s.regens[i].since_before_km;
  for (int i = 0; i < 4; ++i) {
    const bool there = i < s.regen_count;
    set_visible(ds_hist_bar_[i], there && s.regens[i].since_before_km > 0);
    set_visible(ds_hist_label_[i], there);
    set_visible(ds_hist_sub_[i], there);
    if (!there) continue;
    const RegenEvent& e = s.regens[i];
    char when[32];
    format_wall(e.wall_start, when, sizeof(when));
    /* "12-24 14:05 · 9 min", then "completed · DDE counter"; the bar: the
     * distance driven before it. */
    const char* w = strlen(when) > 5 ? when + 5 : when;
    if (e.duration_s) snprintf(line, sizeof(line), "%s · %u min", w, static_cast<unsigned>(e.duration_s / 60u));
    else snprintf(line, sizeof(line), "%s", w);
    set_text(ds_hist_label_[i], line);
    snprintf(line, sizeof(line), "%s · %s", regen_outcome_text(e.outcome), regen_evidence_text(e.evidence));
    set_text(ds_hist_sub_[i], line);
    set_text_color(ds_hist_sub_[i], e.outcome == kRegenInterrupted ? l.warn : l.muted);
    set_width(ds_hist_bar_[i], static_cast<int32_t>(u(180) * (e.since_before_km > 0 ? e.since_before_km / maxd : 0)));
    set_bg(ds_hist_bar_[i], e.evidence == kRegenEvTemperature ? l.muted : l.data);
  }
  set_visible(ds_hist_empty_, s.regen_count == 0);
  set_text(ds_hist_empty_, tr(T_REGEN_NONE));
  /* SCR. */
  const SystemHealth& scr = s.health->sys[kSysScr];
  const Reading& lvl = sn.r[kAdblueLevel];
  const bool any_scr = has_value(lvl) || has_value(sn.r[kAdblueTemp]) || has_value(sn.r[kAdbluePressure]) ||
                       has_value(sn.r[kNoxDown]) || has_value(sn.r[kAdblueRange]);
  if (fresh(lvl)) {
    float f = lvl.value / 100.0f;
    f = f < 0 ? 0 : f > 1 ? 1 : f;
    const int32_t inner = u(72) - u(6);
    lv_obj_set_y(ds_scr_fill_, u(3) + static_cast<int32_t>(inner * (1 - f)));
    lv_obj_set_height(ds_scr_fill_, static_cast<int32_t>(inner * f));
    set_bg(ds_scr_fill_, signal_level(kAdblueLevel, lvl) >= kLvlWarn ? l.warn : l.data);
    signal_value_text(kAdblueLevel, lvl, s.defs, s.units, v, sizeof(v));
    snprintf(line, sizeof(line), "%s %%", v);
    set_text(ds_scr_level_, line);
  } else {
    lv_obj_set_height(ds_scr_fill_, 0);
    set_text(ds_scr_level_, "-");
  }
  snprintf(line, sizeof(line), "%s", status_text(scr.status));
  set_text(ds_scr_state_, line);
  set_text_color(ds_scr_state_, status_color(l, scr.status));
  set_visible(ds_scr_note_, !any_scr);
  for (int i = 0; i < 4; ++i) {
    set_visible(ds_scr_row_name_[i], any_scr);
    set_visible(ds_scr_row_value_[i], any_scr);
  }
  if (!any_scr) {
    if (scr.presence == kPresFitted) {
      nbt::ui::textf(line, sizeof(line), tr(T_SCR_NOT_MONITORED), evidence_text(scr.evidence));
    } else if (scr.presence == kPresAbsent) {
      snprintf(line, sizeof(line), "%s", tr(T_ST_NOT_FITTED));
    } else {
      snprintf(line, sizeof(line), "%s", tr(T_SCR_UNKNOWN));
    }
    set_text(ds_scr_note_, line);
  } else {
    const int scr_rows[3] = {kAdblueRange, kAdblueTemp, kAdbluePressure};
    for (int i = 0; i < 3; ++i) {
      const Reading& r = sn.r[scr_rows[i]];
      set_text(ds_scr_row_name_[i], signal_short(scr_rows[i], s.defs));
      value_with_unit(scr_rows[i], r, s.defs, s.units, v, sizeof(v));
      set_text(ds_scr_row_value_[i], has_value(r) ? v : quality_text(r.quality));
      set_text_color(ds_scr_row_value_[i], fresh(r) ? l.fg : l.muted);
    }
    /* NOx reduction across the catalyst, calculated from the two sensors. */
    set_text(ds_scr_row_name_[3], tr(T_NOX_REDUCTION));
    const Reading& up = sn.r[kNoxUp];
    const Reading& dn = sn.r[kNoxDown];
    if (fresh(up) && fresh(dn) && up.value > 20.0f) {
      const float red = (1.0f - dn.value / up.value) * 100.0f;
      snprintf(v, sizeof(v), "%.0f %%", static_cast<double>(red < 0 ? 0 : red));
      set_text(ds_scr_row_value_[3], v);
      set_text_color(ds_scr_row_value_[3], l.fg);
    } else {
      set_text(ds_scr_row_value_[3], "-");
      set_text_color(ds_scr_row_value_[3], l.muted);
    }
  }
}

void Screens::draw_series(lv_obj_t** lines, lv_point_precise_t (*pts)[64], int max_lines, const float* v, int n,
                          int32_t x, int32_t y, int32_t w, int32_t h, float lo, float hi, uint32_t color) {
  /* Contiguous runs of values become lines; a gap (no fresh value) breaks
   * the line, so missing data is never drawn as data. At most 64 points a
   * run: longer histories are thinned. */
  int step = 1;
  while (n / step > 63 * max_lines) ++step;
  int used = 0, count = 0;
  for (int i = 0; i < n; i += step) {
    const bool ok = v[i] == v[i];
    if (ok && count < 64 && used < max_lines) {
      float f = (v[i] - lo) / (hi - lo);
      if (f < 0) f = 0;
      if (f > 1) f = 1;
      pts[used][count].x = u(x) + static_cast<int32_t>(static_cast<float>(u(w)) * i / (n > 1 ? n - 1 : 1));
      pts[used][count].y = u(y) + static_cast<int32_t>(static_cast<float>(u(h)) * (1.0f - f));
      ++count;
    }
    if ((!ok || count == 64 || i + step >= n) && count) {
      if (count == 1) {  // a single point: a short dash
        pts[used][1] = pts[used][0];
        pts[used][1].x += u(2);
        count = 2;
      }
      lv_line_set_points(lines[used], pts[used], static_cast<uint32_t>(count));
      lv_obj_set_style_line_color(lines[used], lv_color_hex(color), 0);
      set_visible(lines[used], true);
      ++used;
      count = 0;
      if (used >= max_lines) break;
    }
  }
  for (int k = used; k < max_lines; ++k) set_visible(lines[k], false);
}

void Screens::update_chart(Chart* c, int sig, const UiState& s, bool bands, float* lo_out, float* hi_out) {
  const Look& l = look_;
  const Reading& r = s.snap->r[sig];
  const SignalDef& d = signal_def(sig);
  float hist[kHistoryPoints];
  const int n = s.store->history(sig, hist, kHistoryPoints);
  float lo = HUGE_VALF, hi = -HUGE_VALF;
  int count = 0;
  for (int i = 0; i < n; ++i) {
    if (hist[i] == hist[i]) {
      if (hist[i] < lo) lo = hist[i];
      if (hist[i] > hi) hi = hist[i];
      ++count;
    }
  }
  set_visible(c->empty, count == 0);
  /* The guidance lines the value is judged by, when near the data. */
  const float lim[3] = {d.warn_hi, d.crit_hi != kNoLimit ? d.crit_hi : d.crit_lo, d.warn_lo};
  if (count) {
    const float pad = (hi - lo) * 0.12f + (d.quantity == kQVoltage ? 0.1f : 0.5f);
    lo -= pad;
    hi += pad;
    if (bands) {
      for (int i = 0; i < 3; ++i) {
        if (lim[i] == kNoLimit) continue;
        const float span = hi - lo;
        if (lim[i] > hi && lim[i] - hi < span * 0.6f) hi = lim[i] + span * 0.05f;
        if (lim[i] < lo && lo - lim[i] < span * 0.6f) lo = lim[i] - span * 0.05f;
      }
    }
    draw_series(c->lines, c->pts, 8, hist, n, c->x, c->y, c->w, c->h, lo, hi,
                signal_level(sig, r) >= kLvlWarn ? l.warn : l.data);
    const int dec = units_decimals(d.quantity, d.decimals, s.units);
    char a[24];
    format_value(a, sizeof(a), units_convert(d.quantity, hi, s.units), dec);
    set_text(c->ylab[0], a);
    format_value(a, sizeof(a), units_convert(d.quantity, lo, s.units), dec);
    set_text(c->ylab[1], a);
  } else {
    for (int i = 0; i < 8; ++i) set_visible(c->lines[i], false);
    set_text(c->ylab[0], "");
    set_text(c->ylab[1], "");
  }
  for (int i = 0; i < 3; ++i) {
    const bool in = bands && count && lim[i] != kNoLimit && lim[i] >= lo && lim[i] <= hi;
    set_visible(c->band[i], in);
    if (in) {
      const int32_t y = u(c->y) + static_cast<int32_t>(u(c->h) * (1.0f - (lim[i] - lo) / (hi - lo)));
      c->band_pts[i][0].y = c->band_pts[i][1].y = y;
      lv_line_set_points(c->band[i], c->band_pts[i], 2);
      lv_obj_set_style_line_color(c->band[i], lv_color_hex(i == 1 ? l.crit : l.warn), 0);
    }
  }
  if (lo_out) *lo_out = count ? lo : 0;
  if (hi_out) *hi_out = count ? hi : 0;
}

void Screens::update_systems(const UiState& s) {
  const Look& l = look_;
  const HealthReport& h = *s.health;
  int node_level[kNodes];
  for (int n = 0; n < kNodes; ++n) {
    const NodeDef& d = kNodeDefs[n];
    int level = kLvlUnknown;
    bool any = false, all_unsupported = true;
    for (int k = 0; k < 6 && d.sigs[k] >= 0; ++k) {
      const Reading& r = s.snap->r[d.sigs[k]];
      if (r.quality != kQualUnsupported) all_unsupported = false;
      const int lv = signal_level(d.sigs[k], r);
      if (lv != kLvlUnknown) any = true;
      if (lv > level) level = lv;
    }
    if (d.use_system && h.sys[d.sys].level > level && h.sys[d.sys].level >= kLvlOk) level = h.sys[d.sys].level;
    if (!any && level < kLvlOk) level = all_unsupported ? kLvlAbsent : kLvlUnknown;
    node_level[n] = level;
    const bool sel = n == sys_sel_;
    Node& nd = node_[n];
    /* A node with OK values whose system is only partly checked shows the
     * system's colour: partial is never green. */
    const SystemHealth& sh = h.sys[d.sys];
    const uint32_t c = level >= kLvlInfo ? level_color(l, level)
                       : level == kLvlOk ? (sh.status == kStOk ? l.ok : status_color(l, kStPartial))
                                          : status_color(l, sh.status == kStNotMonitored ? kStNotMonitored : kStNoData);
    set_bg(nd.stripe, c);
    set_border(nd.box, sel ? l.accent : l.panel, sel ? u(2) : 0);
    set_bg(nd.box, sel ? l.panel_hi : l.panel);
    char v[40] = "";
    const int key = d.sigs[0];
    const Reading& r = s.snap->r[key];
    if (has_value(r) && key == kTpmsStatus) {
      snprintf(v, sizeof(v), "%s", level_text(level));  // its codes are not decoded
    } else if (has_value(r)) {
      value_with_unit(key, r, s.defs, s.units, v, sizeof(v));
    } else if (sh.status == kStNotMonitored) {
      snprintf(v, sizeof(v), "%s", tr(T_ST_NOT_READ));
    } else if (d.sys == kSysScr) {
      snprintf(v, sizeof(v), "%s", status_text(sh.status));
    } else {
      snprintf(v, sizeof(v), "%s", level_text(level));
    }
    set_text(nd.value, v);
    set_text_color(nd.value, level >= kLvlInfo ? level_color(l, level) : fresh(r) ? l.fg : l.muted);
  }
  for (int e = 0; e < kEdges; ++e) {
    const int a = node_level[kEdgeDefs[e].a], b = node_level[kEdgeDefs[e].b];
    const bool lit = a >= kLvlOk && b >= kLvlOk;
    const int worst = a > b ? a : b;
    lv_obj_set_style_line_color(sys_lines_[e],
                                lv_color_hex(worst >= kLvlWarn ? mix(level_color(l, worst), l.bg, 80)
                                             : lit ? mix(l.data, l.bg, 110) : l.rule),
                                0);
  }
  /* The panel: the selected component. */
  const NodeDef& d = kNodeDefs[sys_sel_];
  set_text(sys_title_, tr(d.name));
  const SystemHealth& sh = h.sys[d.sys];
  char st[96];
  snprintf(st, sizeof(st), "%s · %s", status_text(sh.status), system_text(d.sys));
  set_text(sys_state_, st);
  set_text_color(sys_state_, status_color(l, sh.status));
  char reason[160];
  if (d.use_system || node_level[sys_sel_] == sh.level || sh.status == kStNotMonitored || sh.status == kStPartial)
    reason_text(sh, s.defs, reason, sizeof(reason));
  else
    snprintf(reason, sizeof(reason), "%s", tr(kSysExplain[d.sys]));
  set_text(sys_reason_, reason);
  snprintf(st, sizeof(st), "%s · %s", presence_text(sh.presence), evidence_text(sh.evidence));
  set_text(sys_evidence_, st);
  for (int i = 0; i < 6; ++i) {
    const int sig = d.sigs[i];
    if (sig < 0) {
      set_text(sys_row_name_[i], "");
      set_text(sys_row_value_[i], "");
      continue;
    }
    const Reading& r = s.snap->r[sig];
    set_text(sys_row_name_[i], signal_short(sig, s.defs));
    char v[40];
    value_with_unit(sig, r, s.defs, s.units, v, sizeof(v));
    set_text(sys_row_value_[i], v);
    const int lv = signal_level(sig, r);
    set_text_color(sys_row_value_[i], lv >= kLvlWarn ? level_color(l, lv) : fresh(r) ? l.fg : l.muted);
  }
}

void Screens::update_trends(const UiState& s) {
  const Look& l = look_;
  const int sig = tr_sel_;
  const Reading& r = s.snap->r[sig];
  const SignalDef& d = signal_def(sig);
  update_chart(&tr_chart_, sig, s, true, NULL, NULL);
  float hist[kHistoryPoints];
  const int n = s.store->history(sig, hist, kHistoryPoints);
  float lo = HUGE_VALF, hi = -HUGE_VALF, sum = 0;
  int count = 0;
  for (int i = 0; i < n; ++i) {
    if (hist[i] == hist[i]) {
      if (hist[i] < lo) lo = hist[i];
      if (hist[i] > hi) hi = hist[i];
      sum += hist[i];
      ++count;
    }
  }
  const int dec = units_decimals(d.quantity, d.decimals, s.units);
  char a[24], line[96];
  if (count) {
    format_value(a, sizeof(a), units_convert(d.quantity, lo, s.units), dec);
    snprintf(line, sizeof(line), "%s %s", tr(T_MIN), a);
    set_text(tr_stats_[0], line);
    format_value(a, sizeof(a), units_convert(d.quantity, sum / count, s.units), dec);
    snprintf(line, sizeof(line), "%s %s", tr(T_MEAN), a);
    set_text(tr_stats_[1], line);
    format_value(a, sizeof(a), units_convert(d.quantity, hi, s.units), dec);
    snprintf(line, sizeof(line), "%s %s", tr(T_MAX), a);
    set_text(tr_stats_[2], line);
  } else {
    for (int i = 0; i < 3; ++i) set_text(tr_stats_[i], "");
  }
  /* The trend over the last 5 minutes. */
  float slope = 0;
  const int last = n > 120 ? 120 : n;
  if (d.quantity != kQState && trend_slope(hist + (n - last), last, kHistoryStepMs, &slope)) {
    const int dir = trend_direction(slope, d.hi - d.lo);
    if (dir) {
      format_value(a, sizeof(a), units_convert(d.quantity, fabsf(slope), s.units) -
                                     (d.quantity == kQTemp && s.units.imperial ? 32.0f : 0.0f),
                   dec + 1 > 2 ? 2 : dec + 1);
      char b[32];
      snprintf(b, sizeof(b), "%s %s", a, signal_unit(sig, s.defs, s.units));
      nbt::ui::textf(line, sizeof(line), tr(dir > 0 ? T_TREND_RISING : T_TREND_FALLING), b);
    } else {
      snprintf(line, sizeof(line), "%s", tr(T_TREND_STEADY));
    }
    set_text(tr_trend_, line);
  } else {
    set_text(tr_trend_, "");
  }
  set_text(tr_name_, signal_name(sig, s.defs));
  char v[24];
  signal_value_text(sig, r, s.defs, s.units, v, sizeof(v));
  set_text(tr_value_, v);
  set_text_color(tr_value_, fresh(r) ? l.fg : l.muted);
  set_text(tr_unit_, signal_unit(sig, s.defs, s.units));
  set_text(tr_quality_, quality_text(r.quality));
  set_text_color(tr_quality_, quality_color(l, r.quality));
  set_text(tr_window_, focus_ ? tr(T_HINT_FOCUS) : tr(T_WINDOW_10MIN));
}

void Screens::update_expert(const UiState& s) {
  const Look& l = look_;
  int list[kSignalCount], count = 0;
  for (int i = 0; i < kSignalCount; ++i)
    if (!signal_is_custom(i) || s.snap->r[i].time_ms) list[count++] = i;
  if (ex_sel_ >= count) ex_sel_ = count - 1;
  if (ex_sel_ < ex_first_) ex_first_ = ex_sel_;
  if (ex_sel_ >= ex_first_ + 9) ex_first_ = ex_sel_ - 8;
  for (int row = 0; row < 9; ++row) {
    const int idx = ex_first_ + row;
    if (idx >= count) {
      set_visible(ex_row_[row], false);
      continue;
    }
    set_visible(ex_row_[row], true);
    const int sig = list[idx];
    const Reading& r = s.snap->r[sig];
    set_text(ex_name_[row], signal_short(sig, s.defs));
    char v[40];
    value_with_unit(sig, r, s.defs, s.units, v, sizeof(v));
    set_text(ex_value_[row], v);
    const int lv = signal_level(sig, r);
    set_text_color(ex_value_[row], lv >= kLvlWarn ? level_color(l, lv) : fresh(r) ? l.fg : l.muted);
    set_text(ex_q_[row], quality_text(r.quality));
    set_text_color(ex_q_[row], quality_color(l, r.quality));
    const bool sel = idx == ex_sel_;
    set_bg(ex_row_[row], sel ? l.panel_hi : row % 2 ? l.bg : l.panel);
    set_border(ex_row_[row], l.accent, sel && focus_ ? u(1) : 0);
  }
  /* The detail of the selected value. */
  const int sig = list[ex_sel_ < 0 ? 0 : ex_sel_];
  const Reading& r = s.snap->r[sig];
  const SignalDef& d = signal_def(sig);
  set_text(ex_d_name_, signal_name(sig, s.defs));
  char v[48], line[128];
  value_with_unit(sig, r, s.defs, s.units, v, sizeof(v));
  set_text(ex_d_value_, v);
  set_text_color(ex_d_value_, fresh(r) ? l.fg : l.muted);
  source_path(sig, r, s.defs, line, sizeof(line));
  set_text(ex_d_source_, line);
  char age[32] = "";
  if (r.time_ms) age_text(r.age_ms, age, sizeof(age));
  snprintf(line, sizeof(line), "%s%s%s", quality_text(r.quality), age[0] ? " · " : "", age);
  set_text(ex_d_quality_, line);
  set_text_color(ex_d_quality_, quality_color(l, r.quality));
  const int dec = units_decimals(d.quantity, d.decimals, s.units);
  if (r.samples && d.quantity != kQState) {
    char a[16], b[16], c[16];
    format_value(a, sizeof(a), units_convert(d.quantity, r.min, s.units), dec);
    format_value(b, sizeof(b), units_convert(d.quantity, r.mean, s.units), dec);
    format_value(c, sizeof(c), units_convert(d.quantity, r.max, s.units), dec);
    snprintf(line, sizeof(line), "%s %s / %s / %s", tr(T_SESSION), a, b, c);
  } else {
    line[0] = 0;
  }
  set_text(ex_d_stats_, line);
  if (d.warn_hi != kNoLimit || d.warn_lo != kNoLimit) {
    char a[16];
    format_value(a, sizeof(a), units_convert(d.quantity, d.warn_hi != kNoLimit ? d.warn_hi : d.warn_lo, s.units), dec);
    snprintf(line, sizeof(line), "%s: %s %s %s", tr(T_GUIDANCE), d.warn_hi != kNoLimit ? ">" : "<", a,
             units_label(d.quantity, s.units));
  } else {
    line[0] = 0;
  }
  set_text(ex_d_guide_, line);
  set_text(ex_d_explain_, signal_is_custom(sig) ? tr(T_EXP_CUSTOM) : tr(kSysExplain[d.system]));
  snprintf(line, sizeof(line), "%d / %d", ex_sel_ + 1, count);
  set_text(ex_d_pos_, line);
}

// ---------------------------------------------------------------- pages

void Screens::fill_trip(const UiState& s) {
  using namespace nbt::ui;
  page_ = Page();
  page_.title = tr(T_VIEW_TRIP);
  page_.hint = toast_[0] ? toast_ : tr(T_HINT_LIST);
  page_.focus = page_focus_[kViewTrip];
  items_.clear();
  const Trip& t = *s.trip;
  size_t nl = 0;
  if (t.active) {
    char a[24], b[48];
    format_value(a, sizeof(a), units_convert(kQDistance, static_cast<float>(t.distance_km), s.units), 1);
    const unsigned min = static_cast<unsigned>((t.last_ms - t.start_ms) / 60000u);
    snprintf(b, sizeof(b), "%u min", min);
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s: %s %s%s%s · %s", tr(T_TRIP_CURRENT), a,
             units_label(kQDistance, s.units), t.distance_estimated ? " " : "",
             t.distance_estimated ? tr(T_TRIP_ESTIMATED) : "", b);
    char c[16] = "-", v[16] = "-", f[16] = "-";
    if (t.max_coolant > -999) format_value(c, sizeof(c), units_convert(kQTemp, t.max_coolant, s.units), 0);
    if (t.min_voltage < 999) format_value(v, sizeof(v), t.min_voltage, 2);
    if (t.fuel_l >= 0) format_value(f, sizeof(f), units_convert(kQVolume, static_cast<float>(t.fuel_l), s.units), 1);
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s %s %s · %s %s %s · %s %s V", tr(T_TRIP_FUEL), f,
             units_label(kQVolume, s.units), tr(T_TRIP_MAX_COOLANT), c, units_label(kQTemp, s.units),
             tr(T_TRIP_MIN_VOLTAGE), v);
    if (t.regen_seen) snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_TRIP_REGEN));
  } else {
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_TRIP_NONE));
  }
  /* Brake fluid: the date marked and when generic guidance says it is due. */
  {
    const int months = service_brake_months(s.service, s.wall);
    if (months >= 0) {
      char a[24], b[24];
      format_wall(s.service.brake_done_wall, a, sizeof(a));
      format_wall(s.service.brake_done_wall + static_cast<int64_t>(kBrakeFluidMonths) * 2629746, b, sizeof(b));
      a[7] = b[7] = 0;  // YYYY-MM
      char body[96];
      textf(body, sizeof(body), tr(months >= kBrakeFluidMonths ? T_SERVICE_BRAKE_OVERDUE : T_SERVICE_BRAKE_STATE), a, b);
      snprintf(lines_[nl++], sizeof(lines_[0]), "%s: %s", tr(T_SERVICE_BRAKE), body);
    } else {
      snprintf(lines_[nl++], sizeof(lines_[0]), "%s: %s", tr(T_SERVICE_BRAKE),
               wall_valid(s.wall) ? tr(T_SERVICE_BRAKE_UNSET) : tr(T_SERVICE_NO_CLOCK));
    }
  }
  const float odo = has_value(s.snap->r[kOdometer]) ? s.snap->r[kOdometer].value : -1;
  const int used = service_used_percent(s.service, odo, s.oil_interval_km);
  if (used >= 0) {
    char p[16], iv[32];
    snprintf(p, sizeof(p), "%d", used);
    snprintf(iv, sizeof(iv), "%.0f %s", static_cast<double>(units_convert(kQDistance, s.oil_interval_km, s.units)),
             units_label(kQDistance, s.units));
    char body[96];
    textf(body, sizeof(body), tr(T_SERVICE_USED), p, iv);
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s: %s", tr(T_SERVICE_OIL), body);
    page_.progress = used > 100 ? 100 : used;
  } else {
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s: %s", tr(T_SERVICE_OIL), tr(T_SERVICE_UNSET));
  }
  for (size_t i = 0; i < nl; ++i) page_.lines[i] = lines_[i];
  page_.line_count = nl;
  items_.add(drive_ == kDriveParked ? tr(T_SERVICE_MARK) : tr(T_SERVICE_LOCKED), kItemAction);
  items_.add(drive_ != kDriveParked ? tr(T_SERVICE_LOCKED) : wall_valid(s.wall) ? tr(T_SERVICE_BRAKE_MARK) : tr(T_SERVICE_NO_CLOCK),
             kItemAction);
  /* Trips, then sessions, then regenerations: each row says what it is. */
  for (int i = 0; i < s.trip_count; ++i) {
    const TripRow& r = s.trips[i];
    char when[32], v[64], a[16], t2[48];
    format_wall(r.wall_start, when, sizeof(when));
    snprintf(t2, sizeof(t2), "%s · %s", tr(T_HIST_TRIP), when);
    format_value(a, sizeof(a), units_convert(kQDistance, r.distance_km, s.units), 1);
    snprintf(v, sizeof(v), "%s %s · %u min", a, units_label(kQDistance, s.units), static_cast<unsigned>(r.duration_s / 60u));
    items_.add(t2, kItemEntry, v, r.regen ? kItemOk : 0);
  }
  for (int i = 0; i < s.session_count && items_.count() < 32; ++i) {
    const SessionSummary& m = s.sessions[i];
    char when[32], v[96], t2[48], c[16] = "-", vv[16] = "-";
    format_wall(m.wall_start, when, sizeof(when));
    snprintf(t2, sizeof(t2), "%s %d · %s", tr(T_HIST_SESSION), m.session, when);
    if (m.max_coolant > -999) format_value(c, sizeof(c), units_convert(kQTemp, m.max_coolant, s.units), 0);
    if (m.min_voltage < 999) format_value(vv, sizeof(vv), m.min_voltage, 2);
    snprintf(v, sizeof(v), "%lld min · %s %s · %s V", static_cast<long long>((m.wall_end - m.wall_start) / 60), c,
             units_label(kQTemp, s.units), vv);
    items_.add(t2, kItemEntry, v, m.regen_hot ? kItemOk : 0);
  }
  for (int i = 0; i < s.regen_count && items_.count() < 40; ++i) {
    const RegenEvent& e = s.regens[i];
    char when[32], v[96], t2[48];
    format_wall(e.wall_start, when, sizeof(when));
    snprintf(t2, sizeof(t2), "%s · %s", tr(T_HIST_REGEN), when);
    snprintf(v, sizeof(v), "%u min · %s · %s", static_cast<unsigned>(e.duration_s / 60u), regen_outcome_text(e.outcome),
             regen_evidence_text(e.evidence));
    items_.add(t2, kItemEntry, v, e.outcome == kRegenInterrupted ? kItemWarn : 0);
  }
  page_.items = &items_;
  if (page_.focus >= items_.count()) page_.focus = 0;
  page_.dialog = dialog_open_ ? &dialog_ : NULL;
}

void Screens::fill_faults(const UiState& s) {
  using namespace nbt::ui;
  page_ = Page();
  page_.title = tr(T_VIEW_FAULTS);
  page_.hint = tr(T_HINT_FAULTS);
  items_.clear();
  size_t nl = 0;
  const bool diag = s.diag_enabled && s.diag.state != kDiagNoChannel && s.diag.state != kDiagOff;
  if (!diag && !s.demo) {
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_FAULTS_UNAVAILABLE));
  } else if (s.diag.fault_state == kFaultsReading) {
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_FAULTS_READING));
    page_.progress = s.diag.fault_progress;
  } else if (s.diag.fault_state == kFaultsDone) {
    if (!s.dtc_count) {
      snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_FAULTS_NONE));
    } else {
      char a[8], b[8];
      snprintf(a, sizeof(a), "%d", s.dtc_count);
      snprintf(b, sizeof(b), "%d", s.diag.units_answered);
      textf(lines_[nl++], sizeof(lines_[0]), tr(T_FAULTS_COUNT), a, b);
    }
  } else if (s.diag.fault_state == kFaultsRefused) {
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_FAULTS_LOCKED));
  } else {
    snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_FAULTS_NOT_READ));
  }
  /* Units the profile knows of whose address is not public: not read. */
  if (s.caps) {
    const Profile& pr = profile_get(s.caps->profile);
    char names[96] = "";
    size_t len = 0;
    for (int u2 = 0; u2 < s.caps->unit_count; ++u2) {
      if (pr.units[u2].address || s.caps->unit_presence[u2] != kPresFitted || pr.units[u2].system < 0) continue;
      const int n = snprintf(names + len, sizeof(names) - len, "%s%s", len ? ", " : "", pr.units[u2].name);
      if (n < 0 || static_cast<size_t>(n) >= sizeof(names) - len) break;
      len += static_cast<size_t>(n);
    }
    if (len) textf(lines_[nl++], sizeof(lines_[0]), tr(T_FAULTS_NOT_ASKED), names);
  }
  snprintf(lines_[nl++], sizeof(lines_[0]), "%s", tr(T_FAULTS_NEVER_CLEAR));
  for (size_t i = 0; i < nl; ++i) page_.lines[i] = lines_[i];
  page_.line_count = nl;
  items_.add(tr(T_FAULTS_READ), kItemAction);
  for (int i = 0; i < s.dtc_count && i < 36; ++i) {
    const Dtc& d = s.dtcs[i];
    char code[8], t[64], detail[96];
    if (d.kind == kDtcUnit) dtc_unit_text(d.code, code);
    else dtc_obd_text(static_cast<uint16_t>(d.code), code);
    const char* unit = ecu_name(d.ecu);
    snprintf(t, sizeof(t), "%s %02X · %s", unit ? unit : "ECU", d.ecu, code);
    const int sev = dtc_severity(d);
    const TextId state = d.kind == kDtcObdStored ? T_FAULT_STORED
                         : d.kind == kDtcObdPending ? T_FAULT_PENDING
                         : sev == 3 ? T_FAULT_ACTIVE
                         : sev == 2 ? T_FAULT_STORED
                         : sev == 1 ? T_FAULT_PENDING
                                    : T_FAULT_HISTORY;
    snprintf(detail, sizeof(detail), "%s · %s", system_text(dtc_system(d)),
             d.kind == kDtcUnit ? tr(T_FAULT_UNIT)
                                : tr(dtc_obd_class(static_cast<uint16_t>(d.code)).generic ? T_FAULT_GENERIC : T_FAULT_MAKER));
    items_.add(t, kItemEntry, tr(state), (sev >= 2 ? kItemWarn : 0) | kItemNav);
    items_.set_detail(items_.count() - 1, detail);
  }
  page_.items = &items_;
  page_.detail_x = 200;
  page_.focus = page_focus_[kViewFaults];
  if (page_.focus >= items_.count()) page_.focus = 0;
  page_.dialog = dialog_open_ ? &dialog_ : NULL;
}

void Screens::fill_report(const UiState& s) {
  using namespace nbt::ui;
  page_ = Page();
  page_.title = tr(T_VIEW_REPORT);
  page_.hint = tr(T_REPORT_SCAN);
  items_.clear();
  if (s.report_text && strcmp(qr_text_, s.report_text)) {
    snprintf(qr_text_, sizeof(qr_text_), "%s", s.report_text);
    if (!qr_.encode(qr_text_)) qr_.clear();
  }
  if (!qr_.empty()) page_.qr = &qr_;
  /* The summary's first lines next to the code. */
  size_t nl = 0;
  const char* p = qr_text_;
  while (*p && nl < 5) {
    const char* e = strchr(p, '\n');
    const size_t len = e ? static_cast<size_t>(e - p) : strlen(p);
    snprintf(lines_[nl], sizeof(lines_[0]), "%.*s", static_cast<int>(len < 120 ? len : 120), p);
    ++nl;
    p += len + (e ? 1 : 0);
  }
  for (size_t i = 0; i < nl; ++i) page_.lines[i] = lines_[i];
  page_.line_count = nl;
  items_.add(tr(T_REPORT_SAVE), kItemAction,
             s.report_saved > 0 ? tr(T_YES) : s.report_saved < 0 ? tr(T_NO) : NULL,
             s.report_saved > 0 ? kItemOk : s.report_saved < 0 ? kItemWarn : 0);
  page_.items = &items_;
  page_.status = s.report_saved > 0 ? tr(T_REPORT_SAVED) : s.report_saved < 0 ? tr(T_REPORT_FAILED) : NULL;
}

void Screens::fill_sources(const UiState& s) {
  using namespace nbt::ui;
  page_ = Page();
  page_.title = tr(T_VIEW_SOURCES);
  page_.hint = tr(T_HINT_LIST);
  items_.clear();
  char v[128], n[16];
  if (drive_ == kDriveParked)
    items_.add(tr(T_DEV_MODE), kItemAction, tr(s.developer_mode == kDevOn ? T_ON : T_OFF));
  if (s.demo) items_.add(tr(T_SRC_DEMO), kItemEntry, tr(T_DEMO_BANNER), kItemWarn);
  if (s.replay) items_.add(tr(T_SRC_REPLAY), kItemEntry, tr(T_REPLAY_BANNER), kItemWarn);
  /* The vehicle as understood: profile, then what is fitted and how known. */
  if (s.caps) {
    items_.add(tr(T_SRC_PROFILE), kItemEntry, profile_text(s.caps->profile));
    int confirmed = 0;
    for (int k = 0; k < kSysCount; ++k)
      if (s.caps->evidence[k] >= kEvWorkshopTool && s.caps->presence[k] == kPresFitted) ++confirmed;
    char a[12], b[12];
    snprintf(a, sizeof(a), "%d", confirmed);
    snprintf(b, sizeof(b), "%d", kSysCount);
    textf(v, sizeof(v), tr(T_SRC_CONFIRMED_N), a, b);
    items_.add(tr(T_SRC_CONFIRMED), kItemEntry, v);
    const SystemHealth& scr = s.health->sys[kSysScr];
    snprintf(v, sizeof(v), "%s · %s · %s", presence_text(scr.presence), evidence_text(scr.evidence), status_text(scr.status));
    items_.add(tr(T_SYS_SCR), kItemEntry, v, scr.status == kStOk ? kItemOk : 0);
  }
  if (!s.cds_granted) {
    snprintf(v, sizeof(v), "%s", tr(T_SRC_NOT_GRANTED));
  } else {
    snprintf(n, sizeof(n), "%d", s.cds_values);
    char a[48];
    textf(a, sizeof(a), tr(T_SRC_VALUES), n);
    snprintf(v, sizeof(v), "%s%s", s.cds_values ? a : tr(T_SRC_WAITING), s.cds_values && !s.cds_alive ? " · " : "");
    if (s.cds_values && !s.cds_alive) snprintf(v + strlen(v), sizeof(v) - strlen(v), "%s", tr(T_SRC_SILENT));
  }
  items_.add(tr(T_SRC_CARDATA_TITLE), kItemEntry, v, s.cds_granted && s.cds_alive ? kItemOk : 0);
  TextId ds = T_DIAG_OFF;
  if (s.diag_enabled) {
    switch (s.diag.state) {
      case kDiagNoChannel: ds = T_DIAG_NO_CHANNEL; break;
      case kDiagSearching: ds = T_DIAG_SEARCHING; break;
      case kDiagRunning: ds = T_DIAG_RUNNING; break;
      case kDiagNoRoute: ds = T_DIAG_NO_ROUTE; break;
      case kDiagBusy: ds = T_DIAG_BUSY; break;
      case kDiagNoAnswer: ds = T_DIAG_NO_ANSWER; break;
      default: ds = T_DIAG_OFF; break;
    }
  }
  if (s.diag.state == kDiagRunning && s.diag.via) {
    snprintf(v, sizeof(v), "%s %s", tr(ds), tr(s.diag.via == 2 ? T_DIAG_VIA_MOST : T_DIAG_VIA_GATEWAY));
  } else {
    snprintf(v, sizeof(v), "%s", tr(ds));
  }
  items_.add(tr(T_SRC_DIAG_TITLE), kItemEntry, v, s.diag.state == kDiagRunning ? kItemOk : 0);
  if (s.diag.state == kDiagRunning) {
    snprintf(n, sizeof(n), "%d", s.diag.pids);
    textf(v, sizeof(v), tr(T_DIAG_STANDARD), n);
    char r[32], rr[16];
    snprintf(rr, sizeof(rr), "%.1f", static_cast<double>(s.diag.rate_hz));
    textf(r, sizeof(r), tr(T_DIAG_RATE), rr);
    items_.add(v, kItemEntry, r);
    snprintf(n, sizeof(n), "%d", s.diag.definitions);
    textf(v, sizeof(v), tr(T_DIAG_DEFS), n);
    char idx[16] = "";
    if (s.diag.dde_known || s.diag.dde_index[0] || s.diag.dde_index[1] || s.diag.dde_index[2])
      snprintf(idx, sizeof(idx), "F150 %02X%02X%02X", s.diag.dde_index[0], s.diag.dde_index[1], s.diag.dde_index[2]);
    items_.add(v, kItemEntry, idx);
  }
  for (int i = 0; s.defs && i < s.defs->error_count; ++i) items_.add(s.defs->errors[i], kItemEntry, NULL, kItemWarn | kItemSmall);
  items_.add(tr(T_PHONE_PAGE), kItemEntry, tr(s.companion ? T_PHONE_ON : T_PHONE_OFF), s.companion ? kItemOk : 0);
  items_.add(tr(T_HISTORY_LOG), kItemEntry, tr(s.history_on ? T_ON : T_OFF));
  snprintf(v, sizeof(v), "%s · %s", s.version, s.platform);
  items_.add(tr(T_VERSION), kItemEntry, v);
  snprintf(lines_[0], sizeof(lines_[0]), "%s", tr(T_READ_ONLY));
  snprintf(lines_[1], sizeof(lines_[1]), "%s", tr(T_NOT_BMW));
  page_.lines[0] = lines_[0];
  page_.lines[1] = lines_[1];
  page_.line_count = 2;
  page_.items = &items_;
  page_.detail_x = 230;
  page_.dialog = dialog_open_ ? &dialog_ : NULL;
  page_.focus = page_focus_[kViewSources];
  if (page_.focus >= items_.count()) page_.focus = 0;
}

}  // namespace hs
