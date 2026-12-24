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
};
const TextId kSysText[kSysCount] = {T_SYS_ENGINE, T_SYS_COOLING,    T_SYS_LUBRICATION, T_SYS_AIR,
                                    T_SYS_FUEL,   T_SYS_ELECTRICAL, T_SYS_EXHAUST,     T_SYS_DRIVETRAIN,
                                    T_SYS_CHASSIS, T_SYS_CLIMATE,   T_SYS_VEHICLE};
const TextId kSysExplain[kSysCount] = {T_EXP_ENGINE,     T_EXP_COOLING, T_EXP_LUBRICATION, T_EXP_AIR,
                                       T_EXP_FUEL,       T_EXP_ELECTRICAL, T_EXP_EXHAUST, T_EXP_DRIVETRAIN,
                                       T_EXP_CHASSIS,    T_EXP_CLIMATE, T_EXP_VEHICLE};
const TextId kViewText[kViewCount] = {T_VIEW_OVERVIEW, T_VIEW_ESSENTIAL, T_VIEW_ADVANCED, T_VIEW_SYSTEMS,
                                      T_VIEW_TRENDS,   T_VIEW_EXPERT,    T_VIEW_TRIP,     T_VIEW_FAULTS,
                                      T_VIEW_REPORT,   T_VIEW_SOURCES};

/* The schematic: components, the system each belongs to, where it sits
 * (column, row, rows spanned) and its values. Not a drawing of a real car. */
struct NodeDef {
  TextId name;
  int8_t sys;
  int8_t col, row, span;
  bool use_system;  // also the system's own findings (context rules, heuristics)
  int8_t sigs[6];
};
const int kNodes = 13;
const NodeDef kNodeDefs[kNodes] = {
    {T_NODE_INTAKE, kSysAirBoost, 0, 0, 1, false, {kIntakeAir, kMaf, kBaro, kAmbient, -1, -1}},
    {T_NODE_TURBO, kSysAirBoost, 1, 0, 1, true, {kBoost, kBoostTarget, kMap, kEgrCmd, -1, -1}},
    {T_NODE_ENGINE, kSysEngine, 2, 0, 3, false, {kRpm, kLoad, kTorque, kPedal, kEngineRuntime, -1}},
    {T_NODE_EXHAUST, kSysExhaust, 3, 0, 1, false, {kEgt, -1, -1, -1, -1, -1}},
    {T_NODE_DPF, kSysExhaust, 4, 0, 1, true, {kDpfSinceRegen, kDpfAvgRegen, kDpfDeltaP, kDpfInTemp, kDpfOutTemp, kDpfSoot}},
    {T_NODE_FUEL, kSysFuel, 1, 1, 1, false, {kFuelLevelPct, kFuelLitres, kRange, kRailPressure, kFuelRate, kAvgConsumption}},
    {T_NODE_COOLING, kSysCooling, 3, 1, 1, true, {kCoolant, -1, -1, -1, -1, -1}},
    {T_NODE_SCR, kSysExhaust, 4, 1, 1, false, {kAdblueLevel, -1, -1, -1, -1, -1}},
    {T_NODE_ELECTRICAL, kSysElectrical, 1, 2, 1, true, {kModuleVoltage, kBatteryCharge, kBatterySoh, kBatteryCurrent, -1, -1}},
    {T_NODE_OIL, kSysLubrication, 3, 2, 1, false, {kOilTemp, -1, -1, -1, -1, -1}},
    {T_NODE_GEARBOX, kSysDrivetrain, 2, 3, 1, false, {kGearboxOil, kGear, kSpeed, -1, -1, -1}},
    {T_NODE_CHASSIS, kSysChassis, 3, 3, 1, true, {kTpmsStatus, kParkBrake, -1, -1, -1, -1}},
    {T_NODE_OBD, kSysVehicle, 0, 2, 1, true, {kMil, kObdDtcCount, kDistMil, kDistSinceClear, kOdometer, -1}},
};
/* Which node a system's card on Overview opens. */
const int8_t kSysNode[kSysCount] = {2, 6, 9, 1, 5, 8, 4, 10, 11, 0, 12};
struct Edge {
  int8_t a, b;
  bool vertical;
};
const int kEdges = 11;
const Edge kEdgeDefs[kEdges] = {{0, 1, false}, {1, 2, false}, {2, 3, false}, {3, 4, false},
                                {5, 2, false}, {2, 6, false}, {4, 7, true},  {8, 2, false},
                                {2, 9, false}, {2, 10, true}, {10, 11, false}};

const int32_t kColX0 = 6, kColStep = 84, kNodeW = 76;
const int32_t kRowY0 = 38, kRowStep = 46, kNodeH = 36;

/* Advanced's three sets. */
const int8_t kAdvSets[kAdvSetCount][8] = {
    {kRpm, kLoad, kBoost, kBoostTarget, kTorque, kCoolant, kOilTemp, kIntakeAir},
    {kRailPressure, kEgt, kDpfDeltaP, kDpfInTemp, kDpfSinceRegen, kEgrCmd, kMaf, kFuelRate},
    {kCoolant, kOilTemp, kIntakeAir, kAmbient, kEgt, kGearboxOil, kModuleVoltage, kBatteryCharge},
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

}  // namespace

// ---------------------------------------------------------------- texts

const char* signal_name(int sig, const DefinitionSet* defs) {
  if (sig >= 0 && sig < kCustom0) return tr(kSigText[sig]);
  for (int i = 0; defs && i < defs->count; ++i) {
    if (defs->defs[i].signal == sig && defs->defs[i].label[0]) return defs->defs[i].label;
  }
  return signal_def(sig).key;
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
  static const TextId k[] = {T_Q_NONE, T_Q_UNSUPPORTED, T_Q_LIVE, T_Q_ESTIMATED, T_Q_STALE, T_Q_SIM};
  return tr(k[q >= 0 && q <= kQualSimulated ? q : 0]);
}

const char* source_text(int s) {
  static const TextId k[kSrcCount] = {T_SRC_NONE, T_SRC_DERIVED, T_SRC_CDS,        T_SRC_OBD,
                                      T_SRC_UDS,  T_SRC_BUILTIN, T_SRC_DEFINITION, T_SRC_DEMO};
  return tr(k[s >= 0 && s < kSrcCount ? s : 0]);
}

const char* system_text(int sys) { return tr(kSysText[sys >= 0 && sys < kSysCount ? sys : 0]); }

void reason_text(const SystemHealth& sh, const DefinitionSet* defs, char* out, size_t cap) {
  static const TextId k[kRsnCount] = {T_RSN_NO_DATA,      T_RSN_STALE,          T_RSN_NOT_REPORTED,
                                      T_RSN_NORMAL,       T_RSN_ABOVE,          T_RSN_BELOW,
                                      T_RSN_CRITICAL,     T_RSN_VOLT_LOW_RUN,   T_RSN_VOLT_HIGH_RUN,
                                      T_RSN_VOLT_LOW_REST, T_RSN_COLD_LONG,     T_RSN_BOOST_SHORT,
                                      T_RSN_REGEN_OVERDUE, T_RSN_MIL,           T_RSN_OBD_CODES,
                                      T_RSN_TPMS,         T_RSN_UNIT_CODES};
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

// ---------------------------------------------------------------- Screens

Screens::Screens()
    : screen_(NULL), w_(0), h_(0), view_(kViewOverview), focus_(false), adv_set_(0), drive_(kDriveUnknown),
      toast_until_(0), now_(0), ov_sel_(0), sys_sel_(2), tr_sel_(kCoolant), ex_sel_(0), ex_first_(0),
      dialog_open_(false) {
  memset(&look_, 0, sizeof(look_));
  toast_[0] = 0;
  qr_text_[0] = 0;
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
  build_systems();
  build_trends();
  build_expert();
  build_locked();
  show_layer(view_);
  return true;
}

void Screens::build_frame() {
  const Look& l = look_;
  title_ = text(screen_, l.item, l.fg, u(14), u(5), u(250));
  for (int v = 0; v < kViewCount; ++v) dots_[v] = rect(screen_, u(222 + v * 12), u(12), u(6), u(6), l.faint, u(3));
  chip_demo_ = rect(screen_, u(348), u(6), u(54), u(17), l.sim, u(4));
  chip_demo_text_ = text(chip_demo_, l.line, 0x000000, 0, u(1), u(54), LV_TEXT_ALIGN_CENTER, tr(T_DEMO));
  status_ = text(screen_, l.line, l.muted, u(408), u(7), u(220), LV_TEXT_ALIGN_RIGHT);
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
  ov_dot_ = rect(p, u(14), u(10), u(12), u(12), l.unknown, u(6));
  ov_verdict_ = text(p, l.title, l.fg, u(34), u(0), u(360));
  ov_counts_ = text(p, l.line, l.muted, u(400), u(8), u(226), LV_TEXT_ALIGN_RIGHT);
  for (int k = 0; k < kSysCount; ++k) {
    const int col = k % 4, row = k / 4;
    const int32_t x = 10 + col * 156, y = 38 + row * 50;
    ov_card_[k] = rect(p, u(x), u(y), u(150), u(44), l.panel, u(4));
    ov_stripe_[k] = rect(ov_card_[k], 0, 0, u(4), u(44), l.unknown, 0);
    ov_name_[k] = text(ov_card_[k], l.item, l.fg, u(12), u(4), u(132), LV_TEXT_ALIGN_LEFT, system_text(k));
    ov_state_[k] = text(ov_card_[k], l.line, l.muted, u(12), u(25), u(132));
  }
}

void Screens::make_tile(Tile* t, lv_obj_t* parent, int32_t x, int32_t y, int32_t w, int32_t h, bool spark,
                        bool big) {
  const Look& l = look_;
  memset(t, 0, sizeof(*t));
  t->sig = -1;
  t->box = rect(parent, u(x), u(y), u(w), u(h), l.panel, u(5));
  t->name = text(t->box, l.line, l.muted, u(8), u(5), u(w - 70));
  t->quality = text(t->box, l.line, l.muted, u(w - 76), u(5), u(68), LV_TEXT_ALIGN_RIGHT);
  t->dot = rect(t->box, u(w - 16), u(9), u(7), u(7), l.ok, u(4));
  t->w = w;
  const lv_font_t* vf = big ? l.huge : l.big;
  const int32_t vy = big ? 20 : 20;
  t->value = text(t->box, vf, l.fg, u(6), u(vy), u(w - 58), LV_TEXT_ALIGN_RIGHT, "-");
  t->unit = text(t->box, l.item, l.muted, u(w - 48), u(big ? 46 : 28), u(44));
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
    t->extra = text(t->box, l.line, l.muted, u(8), u(h - 17), u(w - 16));
  } else {
    t->bar_track = rect(t->box, u(8), u(h - 10), u(w - 16), u(4), l.track, u(2));
    t->bar_fill = rect(t->box, u(8), u(h - 10), 0, u(4), l.ok, u(2));
  }
}

void Screens::build_essential() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewEssential] = make_layer(screen_);
  const int32_t cx = 112, cy = 98, d = 176;
  es_arc_bg_ = lv_arc_create(p);
  es_arc_ = es_arc_bg_;
  lv_obj_remove_style_all(es_arc_);
  lv_obj_set_clickable(es_arc_, false);
  lv_obj_set_pos(es_arc_, u(cx - d / 2), u(cy - d / 2));
  lv_obj_set_size(es_arc_, u(d), u(d));
  lv_arc_set_rotation(es_arc_, 135);
  lv_arc_set_bg_angles(es_arc_, 0, 270);
  lv_arc_set_angles(es_arc_, 0, 0);
  lv_obj_set_style_arc_width(es_arc_, u(10), LV_PART_MAIN);
  lv_obj_set_style_arc_color(es_arc_, lv_color_hex(l.track), LV_PART_MAIN);
  lv_obj_set_style_arc_opa(es_arc_, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_arc_rounded(es_arc_, true, LV_PART_MAIN);
  lv_obj_set_style_arc_width(es_arc_, u(10), LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(es_arc_, lv_color_hex(l.data), LV_PART_INDICATOR);
  lv_obj_set_style_arc_opa(es_arc_, LV_OPA_COVER, LV_PART_INDICATOR);
  lv_obj_set_style_arc_rounded(es_arc_, true, LV_PART_INDICATOR);
  es_rpm_ = text(p, l.huge, l.fg, u(cx - 80), u(cy - 34), u(160), LV_TEXT_ALIGN_CENTER, "-");
  es_rpm_unit_ = text(p, l.line, l.muted, u(cx - 80), u(cy + 16), u(160), LV_TEXT_ALIGN_CENTER, "rpm");
  es_rpm_q_ = text(p, l.line, l.muted, u(cx - 80), u(cy - 54), u(160), LV_TEXT_ALIGN_CENTER);
  es_sub_ = text(p, l.item, l.fg, u(cx - 100), u(cy + 54), u(200), LV_TEXT_ALIGN_CENTER);
  const int32_t x0 = 236, y0 = 4, tw = 194, th = 90;
  for (int i = 0; i < 4; ++i) make_tile(&es_tile_[i], p, x0 + (i % 2) * (tw + 6), y0 + (i / 2) * (th + 6), tw, th, false, true);
}

void Screens::build_advanced() {
  lv_obj_t* p = layer_[kViewAdvanced] = make_layer(screen_);
  for (int i = 0; i < 8; ++i) make_tile(&adv_tile_[i], p, 10 + (i % 4) * 156, 4 + (i / 4) * 94, 150, 88, true, false);
}

void Screens::build_systems() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewSystems] = make_layer(screen_);
  /* Connections first, under the boxes. */
  for (int e = 0; e < kEdges; ++e) {
    const NodeDef& a = kNodeDefs[kEdgeDefs[e].a];
    const NodeDef& b = kNodeDefs[kEdgeDefs[e].b];
    int32_t x1, y1, x2, y2;
    if (kEdgeDefs[e].vertical) {
      x1 = x2 = kColX0 + a.col * kColStep + kNodeW / 2;
      y1 = kRowY0 - 30 + a.row * kRowStep + (kNodeH + (a.span - 1) * kRowStep);
      y2 = kRowY0 - 30 + b.row * kRowStep;
    } else {
      const NodeDef& lft = a.col < b.col ? a : b;
      const NodeDef& rgt = a.col < b.col ? b : a;
      const NodeDef& thin = a.span == 1 ? a : b;
      x1 = kColX0 + lft.col * kColStep + kNodeW;
      x2 = kColX0 + rgt.col * kColStep;
      y1 = y2 = kRowY0 - 30 + thin.row * kRowStep + kNodeH / 2;
    }
    lv_obj_t* line = sys_lines_[e] = lv_line_create(p);
    lv_obj_remove_style_all(line);
    lv_obj_set_pos(line, 0, 0);
    lv_obj_set_size(line, u(430), u(190));
    sys_pts_[e][0].x = u(x1);
    sys_pts_[e][0].y = u(y1);
    sys_pts_[e][1].x = u(x2);
    sys_pts_[e][1].y = u(y2);
    lv_line_set_points(line, sys_pts_[e], 2);
    lv_obj_set_style_line_width(line, u(2), 0);
    lv_obj_set_style_line_color(line, lv_color_hex(l.rule), 0);
  }
  for (int n = 0; n < kNodes; ++n) {
    const NodeDef& d = kNodeDefs[n];
    const int32_t x = kColX0 + d.col * kColStep, y = kRowY0 - 30 + d.row * kRowStep;
    const int32_t h = kNodeH + (d.span - 1) * kRowStep;
    Node& nd = node_[n];
    nd.box = rect(p, u(x), u(y), u(kNodeW), u(h), l.panel, u(4));
    set_border(nd.box, l.unknown, u(1));
    nd.name = text(nd.box, l.line, l.fg, u(5), u(2), u(kNodeW - 10), LV_TEXT_ALIGN_LEFT, tr(d.name));
    nd.value = text(nd.box, l.line, l.muted, u(5), u(d.span > 1 ? h / 2 - 7 : 18), u(kNodeW - 10));
  }
  /* The detail panel. */
  lv_obj_t* panel = rect(p, u(436), u(4), u(196), u(186), l.panel, u(5));
  sys_title_ = text(panel, l.item, l.fg, u(10), u(4), u(176));
  sys_state_ = text(panel, l.line, l.muted, u(10), u(26), u(176));
  sys_reason_ = para(panel, l.line, l.muted, u(10), u(42), u(176), 2);
  for (int i = 0; i < 6; ++i) {
    sys_row_name_[i] = text(panel, l.line, l.muted, u(10), u(76 + i * 16), u(116));
    sys_row_value_[i] = text(panel, l.line, l.fg, u(124), u(76 + i * 16), u(64), LV_TEXT_ALIGN_RIGHT);
  }
  sys_note_ = para(p, l.line, l.faint, u(8), u(150), u(160), 2);
  set_text(sys_note_, tr(T_SCHEMATIC));
}

void Screens::build_trends() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewTrends] = make_layer(screen_);
  rect(p, u(10), u(4), u(416), u(186), l.panel, u(5));
  for (int i = 0; i < 3; ++i) tr_grid_[i] = rect(p, u(52), u(20 + i * 70), u(364), 1, l.rule);
  tr_hi_ = text(p, l.line, l.muted, u(14), u(13), u(36), LV_TEXT_ALIGN_LEFT);
  tr_lo_ = text(p, l.line, l.muted, u(14), u(153), u(36), LV_TEXT_ALIGN_LEFT);
  for (int i = 0; i < 8; ++i) {
    tr_lines_[i] = lv_line_create(p);
    lv_obj_remove_style_all(tr_lines_[i]);
    lv_obj_set_pos(tr_lines_[i], 0, 0);
    lv_obj_set_size(tr_lines_[i], u(430), u(192));
    lv_obj_set_style_line_width(tr_lines_[i], u(2), 0);
    lv_obj_set_style_line_color(tr_lines_[i], lv_color_hex(l.data), 0);
    lv_obj_set_style_line_rounded(tr_lines_[i], true, 0);
  }
  tr_empty_ = text(p, l.item, l.muted, u(52), u(84), u(364), LV_TEXT_ALIGN_CENTER, tr(T_NO_SIGNAL));
  lv_obj_t* panel = rect(p, u(436), u(4), u(196), u(186), l.panel, u(5));
  tr_name_ = text(panel, l.item, l.fg, u(10), u(4), u(176));
  tr_value_ = text(panel, l.big, l.fg, u(10), u(28), u(120), LV_TEXT_ALIGN_LEFT, "-");
  tr_unit_ = text(panel, l.item, l.muted, u(132), u(36), u(56));
  tr_quality_ = text(panel, l.line, l.muted, u(10), u(64), u(176));
  for (int i = 0; i < 3; ++i) tr_stats_[i] = text(panel, l.line, l.fg, u(10), u(88 + i * 18), u(176));
  tr_window_ = text(panel, l.line, l.muted, u(10), u(164), u(176), LV_TEXT_ALIGN_LEFT, tr(T_WINDOW_10MIN));
}

void Screens::build_expert() {
  const Look& l = look_;
  lv_obj_t* p = layer_[kViewExpert] = make_layer(screen_);
  for (int i = 0; i < 9; ++i) {
    ex_row_[i] = rect(p, u(10), u(4 + i * 20), u(410), u(19), i % 2 ? l.bg : l.panel, u(3));
    ex_name_[i] = text(ex_row_[i], l.line, l.fg, u(8), u(2), u(196));
    ex_value_[i] = text(ex_row_[i], l.line, l.fg, u(204), u(2), u(110), LV_TEXT_ALIGN_RIGHT);
    ex_q_[i] = text(ex_row_[i], l.line, l.muted, u(320), u(2), u(84), LV_TEXT_ALIGN_RIGHT);
  }
  lv_obj_t* panel = rect(p, u(428), u(4), u(204), u(186), l.panel, u(5));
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
  for (int v = 0; v < kViewCount; ++v) set_visible(layer_[v], v == view && allowed(v, drive_, false));
  const bool locked = !allowed(view, drive_, false) && view < kViewTrip;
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

void Screens::set_advanced(int set) { adv_set_ = set >= 0 && set < kAdvSetCount ? set : 0; }

bool Screens::focusable() const {
  return view_ == kViewOverview || view_ == kViewSystems || view_ == kViewTrends || view_ == kViewExpert;
}

void Screens::step_view(int delta, const UiState& s) {
  (void)s;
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
      if (focus_ && view_ == kViewOverview) {
        sys_sel_ = kSysNode[ov_sel_];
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
      return a.index == 0 ? kCmdMarkService : kCmdNone;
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
      if (a.index != 0) return kCmdNone;
      if (view_ == kViewFaults) return kCmdReadFaults;
      if (view_ == kViewReport) return kCmdSaveReport;
      if (view_ == kViewTrip && drive_ == kDriveParked && has_value(s.snap->r[kOdometer])) {
        char km[24], q[128];
        snprintf(km, sizeof(km), "%.0f %s", static_cast<double>(units_convert(kQDistance, s.snap->r[kOdometer].value, s.units)),
                 units_label(kQDistance, s.units));
        nbt::ui::textf(q, sizeof(q), tr(T_SERVICE_CONFIRM), km);
        snprintf(lines_[5], sizeof(lines_[5]), "%s", q);
        dialog_ = Dialog();
        dialog_.title = tr(T_SERVICE_OIL);
        dialog_.text = lines_[5];
        dialog_.lines = 2;
        dialog_.items[0] = tr(T_DLG_MARK);
        dialog_.items[1] = tr(T_DLG_CANCEL);
        dialog_.item_count = 2;
        dialog_.focus = 1;
        dialog_open_ = true;
        page_.dialog = &dialog_;
      }
      return kCmdNone;
    default: return kCmdNone;
  }
}

// ---------------------------------------------------------------- updates

void Screens::update(const UiState& s) {
  now_ = s.snap->now_ms;
  const int drive = s.health->drive;
  if (drive != drive_) {
    drive_ = drive;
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
      if (s.demo && !page_.status) page_.status = tr(T_DEMO);  // never mistaken for the car
      return;
    }
  }
  update_frame(s);
  if (!allowed(view_, drive_, s.demo)) return;
  switch (view_) {
    case kViewOverview: update_overview(s); break;
    case kViewEssential: update_essential(s); break;
    case kViewAdvanced: update_advanced(s); break;
    case kViewSystems: update_systems(s); break;
    case kViewTrends: update_trends(s); break;
    case kViewExpert: update_expert(s); break;
    default: break;
  }
}

void Screens::update_frame(const UiState& s) {
  const Look& l = look_;
  set_text(title_, tr(kViewText[view_]));
  for (int v = 0; v < kViewCount; ++v)
    set_bg(dots_[v], v == view_ ? l.accent : allowed(v, drive_, s.demo) ? l.muted : l.faint);
  set_visible(chip_demo_, s.demo);
  char st[64];
  const TextId drive = drive_ == kDriveParked ? T_DRIVE_PARKED : drive_ == kDriveMoving ? T_DRIVE_MOVING : T_DRIVE_UNKNOWN;
  char n[12];
  snprintf(n, sizeof(n), "%d", s.snap->live);
  char live[32];
  nbt::ui::textf(live, sizeof(live), tr(T_SRC_VALUES), n);
  snprintf(st, sizeof(st), "%s · %s", tr(drive), live);
  set_text(status_, st);
  if (toast_[0]) {
    set_text(hint_, toast_);
    set_text_color(hint_, l.warn);
  } else {
    set_text(hint_, tr(focus_ ? T_HINT_FOCUS : T_HINT_BROWSE));
    set_text_color(hint_, l.muted);
  }
}

void Screens::update_overview(const UiState& s) {
  const Look& l = look_;
  const HealthReport& h = *s.health;
  set_text(ov_verdict_, verdict_text(h.overall));
  set_bg(ov_dot_, level_color(l, h.overall));
  char a[12], b[12], c[64];
  snprintf(a, sizeof(a), "%d", s.snap->live);
  snprintf(b, sizeof(b), "%d", s.snap->stale);
  nbt::ui::textf(c, sizeof(c), tr(T_COUNTS), a, b);
  set_text(ov_counts_, s.demo ? tr(T_DEMO_BANNER) : c);
  set_text_color(ov_counts_, s.demo ? l.sim : l.muted);
  for (int k = 0; k < kSysCount; ++k) {
    const SystemHealth& sh = h.sys[k];
    set_bg(ov_stripe_[k], level_color(l, sh.level));
    char line[96];
    if (sh.level >= kLvlInfo && sh.signal >= 0) {
      snprintf(line, sizeof(line), "%s", signal_name(sh.signal, s.defs));  // the stripe says how bad
    } else {
      char n1[8], n2[8];
      snprintf(n1, sizeof(n1), "%d", sh.live);
      snprintf(n2, sizeof(n2), "%d", sh.total);
      snprintf(line, sizeof(line), "%s · %s/%s", level_text(sh.level), n1, n2);
    }
    set_text(ov_state_[k], line);
    set_text_color(ov_state_[k], sh.level >= kLvlInfo ? level_color(l, sh.level) : l.muted);
    const bool sel = focus_ && k == ov_sel_;
    set_bg(ov_card_[k], sel ? l.panel_hi : l.panel);
    set_border(ov_card_[k], sel ? l.accent : l.panel, sel ? u(2) : 0);
  }
}

void Screens::update_tile(Tile* t, int sig, const UiState& s, bool spark) {
  const Look& l = look_;
  const Reading& r = s.snap->r[sig];
  if (t->sig != sig) {
    t->sig = sig;
    set_text(t->name, signal_name(sig, s.defs));
  }
  char v[24];
  signal_value_text(sig, r, s.defs, s.units, v, sizeof(v));
  set_text(t->value, v);
  set_text_color(t->value, fresh(r) ? l.fg : l.muted);
  set_text(t->unit, has_value(r) ? signal_unit(sig, s.defs, s.units) : "");
  /* Live and simulated values carry a dot (the DEMO chip says which); any
   * other quality is spelled out. */
  const bool plain = r.quality == kQualLive || r.quality == kQualSimulated;
  set_text(t->quality, plain ? "" : quality_text(r.quality));
  set_text_color(t->quality, quality_color(l, r.quality));
  set_visible(t->dot, plain);
  set_bg(t->dot, quality_color(l, r.quality));
  set_width(t->name, u(plain ? t->w - 30 : t->w - 84));
  const int level = signal_level(sig, r);
  if (t->bar_fill) {
    const SignalDef& d = signal_def(sig);
    float f = 0;
    if (fresh(r) && d.hi > d.lo) f = (r.value - d.lo) / (d.hi - d.lo);
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    const int32_t full = lv_obj_get_style_width(t->bar_track, LV_PART_MAIN);
    set_width(t->bar_fill, static_cast<int32_t>(full * f));
    set_bg(t->bar_fill, level == kLvlUnknown ? l.muted : level_color(l, level));
  }
  if (spark) {
    float hist[kHistoryPoints];
    const int n = s.store->history(sig, hist, 60);
    const SignalDef& d = signal_def(sig);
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
    draw_series(t->spark, t->pts, 4, hist, n, 8, 50, w - 16, 18, lo, hi, level >= kLvlWarn ? level_color(l, level) : l.data);
    char mm[64];
    if (r.samples) {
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
  char v[24];
  signal_value_text(kRpm, rpm, s.defs, s.units, v, sizeof(v));
  set_text(es_rpm_, v);
  set_text_color(es_rpm_, fresh(rpm) ? l.fg : l.muted);
  set_text(es_rpm_q_, fresh(rpm) ? "" : quality_text(rpm.quality));
  const float max = signal_def(kRpm).hi;
  const int angle = fresh(rpm) ? static_cast<int>((rpm.value > max ? max : rpm.value) * 270.0f / max) : 0;
  if (lv_arc_get_angle_end(es_arc_) != angle) lv_arc_set_angles(es_arc_, 0, angle);
  lv_obj_set_style_arc_color(es_arc_, lv_color_hex(fresh(rpm) && rpm.value > 4200 ? l.warn : l.data), LV_PART_INDICATOR);
  char sub[64], g[8], sp[16];
  const Reading& gear = s.snap->r[kGear];
  const Reading& speed = s.snap->r[kSpeed];
  signal_value_text(kGear, gear, s.defs, s.units, g, sizeof(g));
  signal_value_text(kSpeed, speed, s.defs, s.units, sp, sizeof(sp));
  snprintf(sub, sizeof(sub), "%s %s   %s %s", tr(T_SIG_GEAR), g, sp, units_label(kQSpeed, s.units));
  set_text(es_sub_, sub);
  /* The four tiles, each the first of its candidates that has a value. */
  static const int8_t kPick[4][3] = {{kCoolant, -1, -1},
                                     {kOilTemp, -1, -1},
                                     {kModuleVoltage, kBatteryCharge, -1},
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
    set_border(nd.box, sel ? l.accent : level_color(l, level), sel ? u(3) : u(1));
    set_bg(nd.box, sel ? l.panel_hi : l.panel);
    char v[32] = "";
    const int key = d.sigs[0];
    const Reading& r = s.snap->r[key];
    if (has_value(r) && key == kTpmsStatus) {
      snprintf(v, sizeof(v), "%s", level_text(level));  // its codes are not decoded
    } else if (has_value(r)) {
      char num[24];
      signal_value_text(key, r, s.defs, s.units, num, sizeof(num));
      snprintf(v, sizeof(v), "%s %s", num, signal_unit(key, s.defs, s.units));
    } else {
      snprintf(v, sizeof(v), "%s", level_text(level));
    }
    set_text(nd.value, v);
    set_text_color(nd.value, level >= kLvlInfo ? level_color(l, level) : fresh(r) ? l.fg : l.muted);
  }
  for (int e = 0; e < kEdges; ++e) {
    const bool lit = node_level[kEdgeDefs[e].a] >= kLvlOk && node_level[kEdgeDefs[e].b] >= kLvlOk;
    lv_obj_set_style_line_color(sys_lines_[e], lv_color_hex(lit ? l.muted : l.rule), 0);
  }
  /* The panel: the selected component. */
  const NodeDef& d = kNodeDefs[sys_sel_];
  set_text(sys_title_, tr(d.name));
  const SystemHealth& sh = h.sys[d.sys];
  const int level = node_level[sys_sel_];
  char st[96];
  snprintf(st, sizeof(st), "%s · %s", level_text(level), system_text(d.sys));
  set_text(sys_state_, st);
  set_text_color(sys_state_, level_color(l, level));
  char reason[160];
  if (d.use_system || level == sh.level) reason_text(sh, s.defs, reason, sizeof(reason));
  else snprintf(reason, sizeof(reason), "%s", tr(kSysExplain[d.sys]));
  set_text(sys_reason_, reason);
  for (int i = 0; i < 6; ++i) {
    const int sig = d.sigs[i];
    if (sig < 0) {
      set_text(sys_row_name_[i], "");
      set_text(sys_row_value_[i], "");
      continue;
    }
    const Reading& r = s.snap->r[sig];
    set_text(sys_row_name_[i], signal_name(sig, s.defs));
    char num[24], v[40];
    signal_value_text(sig, r, s.defs, s.units, num, sizeof(num));
    if (has_value(r)) snprintf(v, sizeof(v), "%s %s", num, signal_unit(sig, s.defs, s.units));
    else snprintf(v, sizeof(v), "-");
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
  set_visible(tr_empty_, count == 0);
  const int dec = units_decimals(d.quantity, d.decimals, s.units);
  char a[24], b[24], c[24], line[64];
  if (count) {
    float plo = lo, phi = hi;
    const float pad = (phi - plo) * 0.1f + 0.5f;
    plo -= pad;
    phi += pad;
    draw_series(tr_lines_, tr_pts_, 8, hist, n, 52, 20, 364, 140, plo, phi, signal_level(sig, r) >= kLvlWarn ? l.warn : l.data);
    format_value(a, sizeof(a), units_convert(d.quantity, phi, s.units), dec);
    format_value(b, sizeof(b), units_convert(d.quantity, plo, s.units), dec);
    set_text(tr_hi_, a);
    set_text(tr_lo_, b);
    format_value(a, sizeof(a), units_convert(d.quantity, lo, s.units), dec);
    format_value(b, sizeof(b), units_convert(d.quantity, sum / count, s.units), dec);
    format_value(c, sizeof(c), units_convert(d.quantity, hi, s.units), dec);
    snprintf(line, sizeof(line), "%s %s", tr(T_MIN), a);
    set_text(tr_stats_[0], line);
    snprintf(line, sizeof(line), "%s %s", tr(T_MEAN), b);
    set_text(tr_stats_[1], line);
    snprintf(line, sizeof(line), "%s %s", tr(T_MAX), c);
    set_text(tr_stats_[2], line);
  } else {
    for (int i = 0; i < 8; ++i) set_visible(tr_lines_[i], false);
    set_text(tr_hi_, "");
    set_text(tr_lo_, "");
    for (int i = 0; i < 3; ++i) set_text(tr_stats_[i], "");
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
    set_text(ex_name_[row], signal_name(sig, s.defs));
    char num[24], v[40];
    signal_value_text(sig, r, s.defs, s.units, num, sizeof(num));
    if (has_value(r)) snprintf(v, sizeof(v), "%s %s", num, signal_unit(sig, s.defs, s.units));
    else snprintf(v, sizeof(v), "-");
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
  char num[24], v[48], line[128];
  signal_value_text(sig, r, s.defs, s.units, num, sizeof(num));
  snprintf(v, sizeof(v), "%s %s", num, has_value(r) ? signal_unit(sig, s.defs, s.units) : "");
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
  if (r.samples) {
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
  for (int i = 0; i < s.trip_count; ++i) {
    const TripRow& r = s.trips[i];
    char when[32], v[64], a[16];
    format_wall(r.wall_start, when, sizeof(when));
    format_value(a, sizeof(a), units_convert(kQDistance, r.distance_km, s.units), 1);
    snprintf(v, sizeof(v), "%s %s · %u min", a, units_label(kQDistance, s.units), static_cast<unsigned>(r.duration_s / 60u));
    items_.add(when, kItemEntry, v, r.regen ? kItemOk : 0);
  }
  page_.items = &items_;
  if (page_.focus >= items_.count()) page_.focus = 0;
  page_.dialog = dialog_open_ ? &dialog_ : NULL;
}

void Screens::fill_faults(const UiState& s) {
  using namespace nbt::ui;
  page_ = Page();
  page_.title = tr(T_VIEW_FAULTS);
  page_.hint = tr(T_HINT_LIST);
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
    if (d.kind == kDtcUnit) {
      snprintf(detail, sizeof(detail), "%s · status %02X", tr(T_FAULT_UNIT), d.status);
    } else {
      const ObdCodeClass c = dtc_obd_class(static_cast<uint16_t>(d.code));
      snprintf(detail, sizeof(detail), "%s · %s", tr(T_FAULT_OBD), tr(c.generic ? T_FAULT_GENERIC : T_FAULT_MAKER));
    }
    items_.add(t, kItemEntry, tr(state), sev >= 2 ? kItemWarn : 0);
    items_.set_detail(items_.count() - 1, detail);
  }
  page_.items = &items_;
  page_.detail_x = 200;
  page_.focus = page_focus_[kViewFaults];
  if (page_.focus >= items_.count()) page_.focus = 0;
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
  char v[96], n[16];
  if (s.demo) {
    items_.add(tr(T_SRC_DEMO), kItemEntry, tr(T_DEMO_BANNER), kItemWarn);
  }
  if (!s.cds_granted) {
    snprintf(v, sizeof(v), "%s", tr(T_SRC_NOT_GRANTED));
  } else {
    snprintf(n, sizeof(n), "%d", s.cds_values);
    char a[48];
    textf(a, sizeof(a), tr(T_SRC_VALUES), n);
    snprintf(v, sizeof(v), "%s%s", s.cds_values ? a : tr(T_SRC_WAITING),
             s.cds_values && !s.cds_alive ? " · " : "");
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
  page_.focus = page_focus_[kViewSources];
  if (page_.focus >= items_.count()) page_.focus = 0;
}

}  // namespace hs
