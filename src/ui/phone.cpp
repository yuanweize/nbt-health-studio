// SPDX-License-Identifier: MPL-2.0
#include "ui/phone.hpp"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "nbt/ui/text.hpp"
#include "text.hpp"

namespace hs {

using namespace healthstudio;

namespace {

enum Tab { kTabOverview, kTabLive, kTabDiesel, kTabBattery, kTabFaults, kTabTrip, kTabVehicle, kTabDeveloper, kTabs };

/* The companion takes 1-120 bytes without tabs or control characters. */
void clean(char* s) {
  for (; *s; ++s)
    if (static_cast<unsigned char>(*s) < 0x20) *s = ' ';
}

/* An arrow for a value's trend over the last five minutes, or "". */
const char* arrow(const UiState& s, int sig) {
  const SignalDef& d = signal_def(sig);
  if (d.quantity == kQState || d.quantity == kQNone) return "";
  float hist[kHistoryPoints];
  const int n = s.store->history(sig, hist, 120);
  float slope = 0;
  if (!trend_slope(hist, n, kHistoryStepMs, &slope)) return "";
  const int dir = trend_direction(slope, d.hi - d.lo);
  return dir > 0 ? " \xe2\x86\x91" : dir < 0 ? " \xe2\x86\x93" : "";
}

void value_line(const UiState& s, int sig, char* out, size_t cap) {
  const Reading& r = s.snap->r[sig];
  char v[24];
  signal_value_text(sig, r, s.defs, s.units, v, sizeof(v));
  if (has_value(r))
    snprintf(out, cap, "%s: %s %s%s (%s)", signal_name(sig, s.defs), v,
             signal_def(sig).quantity == kQState ? "" : signal_unit(sig, s.defs, s.units), arrow(s, sig),
             quality_text(r.quality));
  else
    snprintf(out, cap, "%s: %s", signal_name(sig, s.defs), quality_text(r.quality));
  clean(out);
}

unsigned percent(float v) { return v < 0 ? 0u : v > 100 ? 100u : static_cast<unsigned>(v + 0.5f); }

}  // namespace

Command PhonePage::update(const UiState& s) {
  if (!companion_.available()) return kCmdNone;
  Command cmd = kCmdNone;
  const char* tabs[kTabs] = {tr(T_VIEW_OVERVIEW), tr(T_Q_LIVE),    tr(T_VIEW_DIESEL), tr(T_VIEW_BATTERY),
                             tr(T_VIEW_FAULTS),   tr(T_VIEW_TRIP), tr(T_SRC_PROFILE), tr(T_DEV_MODE)};
  const char* systems[kSysCount];
  for (int k = 0; k < kSysCount; ++k) systems[k] = system_text(k);
  for (nbt::app::Companion::Event e; companion_.next(&e);) {
    unsigned first = 0;
    if (nbt::app::Companion::window(e, &first)) {
      if (!strcmp(e.id, "values") || !strcmp(e.id, "catalog")) first_ = first;
    } else if (!strcmp(e.id, "tab")) {
      for (int i = 0; i < kTabs; ++i)
        if (!strcmp(e.value, tabs[i])) tab_ = i, first_ = 0;
    } else if (!strcmp(e.id, "dev-on") && s.health->drive == kDriveParked) {
      cmd = kCmdDevOn;
    } else if (!strcmp(e.id, "dev-off") && s.health->drive == kDriveParked) {
      cmd = kCmdDevOff;
    } else if (!strcmp(e.id, "dev-later")) {
      prompt_later_ = true;
    } else if (!strcmp(e.id, "system") && s.developer_mode == kDevOn) {
      for (int k = 0; k < kSysCount; ++k) {
        char key[16]; snprintf(key, sizeof(key), "sys%d", k);
        if (!strcmp(e.value, key)) system_ = k, first_ = 0, selected_ = -1;
      }
    } else if (!strcmp(e.id, "catalog") && s.developer_mode == kDevOn) {
      const int i = signal_by_key(e.value);
      if (i >= 0 && signal_def(i).system == system_) selected_ = i;
    } else if (!strcmp(e.id, "read")) {
      cmd = kCmdReadFaults;
    }
    next_ms_ = 0;  // answer at once
  }
  const uint64_t now = s.snap->now_ms;
  if (now < next_ms_) return cmd;
  next_ms_ = now + 500;

  companion_.begin();
  char line[128];
  snprintf(line, sizeof(line), "%s%s", tr(T_APP_NAME), s.demo ? " · DEMO" : s.replay ? " · REPLAY" : "");
  companion_.title(line);
  if (s.developer_mode == kDevUnchosen && !prompt_later_ && s.health->drive == kDriveParked) {
    companion_.text(tr(T_DEV_PROMPT));
    companion_.button("dev-on", tr(T_DEV_ENABLE));
    companion_.button("dev-off", tr(T_DEV_KEEP_OFF));
    companion_.button("dev-later", tr(T_DEV_LATER));
  }
  companion_.choice("tab", tr(T_VIEW_OVERVIEW), tabs[tab_], tabs, kTabs);
  if (s.demo) companion_.text(tr(T_DEMO_BANNER));
  if (s.replay) companion_.text(tr(T_REPLAY_BANNER));
  const HealthReport& h = *s.health;
  const Snapshot& sn = *s.snap;
  switch (tab_) {
    case kTabOverview: {
      overall_text(h, line, sizeof(line));
      clean(line);
      companion_.text(line);
      if (h.considered) companion_.progress(tr(T_PHONE_CHECKED), percent(h.checked * 100.0f / h.considered));
      for (int k = 0; k < kSysCount; ++k) {
        const SystemHealth& sh = h.sys[k];
        if (sh.status == kStNotFitted) continue;
        char reason[120], n[16] = "";
        if (sh.key_total) snprintf(n, sizeof(n), " %d/%d", sh.key_live, sh.key_total);
        reason_text(sh, s.defs, reason, sizeof(reason));
        const bool say = sh.level >= kLvlInfo || sh.status == kStNotMonitored || sh.status == kStPartial;
        char big[320];
        snprintf(big, sizeof(big), "%s: %s%s%s%s", system_text(k), status_text(sh.status), n, say ? ". " : "",
                 say ? reason : "");
        nbt::ui::utf8_copy(line, 120, big);  // a widget takes 120 bytes: cut at a character
        clean(line);
        companion_.text(line);
      }
      break;
    }
    case kTabLive: {
      static char texts[kSignalCount][120];
      nbt::app::Companion::Row rows[kSignalCount];
      unsigned total = 0;
      for (int i = 0; i < kSignalCount; ++i) {
        const Reading& r = sn.r[i];
        if (signal_is_custom(i) && !r.time_ms) continue;
        value_line(s, i, texts[total], sizeof(texts[0]));
        rows[total].key = signal_def(i).key;
        rows[total].text = texts[total];
        ++total;
      }
      if (first_ >= total) first_ = 0;
      companion_.list("values", tr(T_Q_LIVE), total, first_, rows + first_, total - first_);
      break;
    }
    case kTabDiesel: {
      const Reading& load = sn.r[kDpfLoad];
      const Reading& since = sn.r[kDpfSinceRegen];
      const Reading& avg = sn.r[kDpfAvgRegen];
      if (fresh(load)) companion_.progress(tr(T_DPF_LOAD_ECU), percent(load.value));
      else if (fresh(since) && fresh(avg) && avg.value > 50)
        companion_.progress(tr(T_DPF_OF_INTERVAL), percent(since.value * 100.0f / avg.value));
      const bool active = s.regen && s.regen->active();
      companion_.text(tr(active ? (s.regen->estimated() ? T_REGEN_ACTIVE_EST : T_REGEN_ACTIVE) : T_REGEN_IDLE));
      static const int kDpf[] = {kDpfSinceRegen, kDpfAvgRegen, kDpfInTemp, kDpfOutTemp, kDpfDeltaP, kEgt};
      for (size_t i = 0; i < sizeof(kDpf) / sizeof(kDpf[0]); ++i) {
        value_line(s, kDpf[i], line, sizeof(line));
        companion_.text(line);
      }
      for (int i = 0; i < s.regen_count && i < 4; ++i) {
        char when[32];
        format_wall(s.regens[i].wall_start, when, sizeof(when));
        snprintf(line, sizeof(line), "%s: %s, %u min, %s", when, regen_outcome_text(s.regens[i].outcome),
                 static_cast<unsigned>(s.regens[i].duration_s / 60u), regen_evidence_text(s.regens[i].evidence));
        clean(line);
        companion_.text(line);
      }
      const SystemHealth& scr = h.sys[kSysScr];
      snprintf(line, sizeof(line), "%s: %s (%s, %s)", tr(T_SYS_SCR), status_text(scr.status), presence_text(scr.presence),
               evidence_text(scr.evidence));
      clean(line);
      companion_.text(line);
      if (fresh(sn.r[kAdblueLevel])) companion_.progress(tr(T_SIG_ADBLUE_LEVEL), percent(sn.r[kAdblueLevel].value));
      static const int kScr[] = {kAdblueRange, kAdblueTemp, kAdbluePressure, kAdblueHeater, kNoxUp, kNoxDown};
      for (size_t i = 0; i < sizeof(kScr) / sizeof(kScr[0]); ++i) {
        if (!has_value(sn.r[kScr[i]])) continue;
        value_line(s, kScr[i], line, sizeof(line));
        companion_.text(line);
      }
      break;
    }
    case kTabBattery: {
      if (fresh(sn.r[kBatteryCharge])) companion_.progress(tr(T_BAT_SOC), percent(sn.r[kBatteryCharge].value));
      if (fresh(sn.r[kBatterySoh])) companion_.progress(tr(T_BAT_SOH), percent(sn.r[kBatterySoh].value));
      snprintf(line, sizeof(line), "%s%s%s", charge_text(s.charge.state), s.charge.state ? " · " : "",
               s.charge.state ? tr(s.charge.measured ? T_MEASURED : T_ESTIMATED_V) : "");
      clean(line);
      companion_.text(line);
      static const int kBat[] = {kModuleVoltage, kBatteryVoltage, kBatteryCurrent, kBatteryTemp, kAlternatorLoad};
      for (size_t i = 0; i < sizeof(kBat) / sizeof(kBat[0]); ++i) {
        value_line(s, kBat[i], line, sizeof(line));
        companion_.text(line);
      }
      companion_.text(tr(T_BAT_NOTE));
      break;
    }
    case kTabFaults: {
      if (s.diag.fault_state == kFaultsReading) companion_.progress(tr(T_FAULTS_READING), s.diag.fault_progress);
      if (h.drive == kDriveParked) companion_.button("read", tr(T_FAULTS_READ));
      else companion_.text(tr(T_FAULTS_LOCKED));
      if (s.diag.fault_state == kFaultsDone && !s.dtc_count) companion_.text(tr(T_FAULTS_NONE));
      if (s.diag.fault_state == kFaultsNotRead) companion_.text(tr(T_FAULTS_NOT_READ));
      for (int i = 0; i < s.dtc_count && i < 8; ++i) {
        const Dtc& d = s.dtcs[i];
        char code[8];
        if (d.kind == kDtcUnit) dtc_unit_text(d.code, code);
        else dtc_obd_text(static_cast<uint16_t>(d.code), code);
        const char* unit = ecu_name(d.ecu);
        const int sev = dtc_severity(d);
        const TextId state = d.kind == kDtcObdStored    ? T_FAULT_STORED
                             : d.kind == kDtcObdPending ? T_FAULT_PENDING
                             : sev == 3                 ? T_FAULT_ACTIVE
                             : sev == 2                 ? T_FAULT_STORED
                             : sev == 1                 ? T_FAULT_PENDING
                                                        : T_FAULT_HISTORY;
        snprintf(line, sizeof(line), "%s %02X: %s · %s · %s", unit ? unit : "ECU", d.ecu, code, tr(state),
                 system_text(dtc_system(d)));
        clean(line);
        companion_.text(line);
        char why[400];
        fault_explain(d, why, sizeof(why));
        nbt::ui::utf8_copy(line, 118, why);  // a widget takes 120 bytes: cut at a character
        clean(line);
        companion_.text(line);
        if (i < 4) {
          /* A search the phone opens itself: the code and the unit, nothing
           * about the car or its owner. */
          char q[64], label[64];
          snprintf(q, sizeof(q), "BMW %s %s fault code", unit ? unit : "", code);
          snprintf(label, sizeof(label), "%s: %s", tr(T_FAULT_SEARCH), code);
          companion_.search(label, q);
        }
      }
      companion_.text(tr(T_FAULTS_NEVER_CLEAR));
      break;
    }
    case kTabTrip: {
      const Trip& t = *s.trip;
      if (t.active) {
        char a[16];
        format_value(a, sizeof(a), units_convert(kQDistance, static_cast<float>(t.distance_km), s.units), 1);
        snprintf(line, sizeof(line), "%s: %s %s, %u min", tr(T_TRIP_CURRENT), a, units_label(kQDistance, s.units),
                 static_cast<unsigned>((t.last_ms - t.start_ms) / 60000u));
      } else {
        snprintf(line, sizeof(line), "%s", tr(T_TRIP_NONE));
      }
      companion_.text(line);
      const float odo = has_value(sn.r[kOdometer]) ? sn.r[kOdometer].value : -1;
      const int used = service_used_percent(s.service, odo, s.oil_interval_km);
      if (used >= 0) companion_.progress(tr(T_SERVICE_OIL), static_cast<unsigned>(used > 100 ? 100 : used));
      else companion_.text(tr(T_SERVICE_UNSET));
      {
        const int months = service_brake_months(s.service, s.wall);
        if (months >= 0) {
          char a[24], b[24], body[96];
          format_wall(s.service.brake_done_wall, a, sizeof(a));
          format_wall(s.service.brake_done_wall + static_cast<int64_t>(kBrakeFluidMonths) * 2629746, b, sizeof(b));
          a[7] = b[7] = 0;
          nbt::ui::textf(body, sizeof(body), tr(months >= kBrakeFluidMonths ? T_SERVICE_BRAKE_OVERDUE : T_SERVICE_BRAKE_STATE), a, b);
          snprintf(line, sizeof(line), "%s: %s", tr(T_SERVICE_BRAKE), body);
        } else {
          snprintf(line, sizeof(line), "%s: %s", tr(T_SERVICE_BRAKE), tr(T_SERVICE_BRAKE_UNSET));
        }
        companion_.text(line);
        companion_.text(tr(T_SERVICE_OWNER_NOTE));
      }
      for (int i = 0; i < s.trip_count && i < 6; ++i) {
        char when[32], a[16];
        format_wall(s.trips[i].wall_start, when, sizeof(when));
        format_value(a, sizeof(a), units_convert(kQDistance, s.trips[i].distance_km, s.units), 1);
        snprintf(line, sizeof(line), "%s %s: %s %s, %u min", tr(T_HIST_TRIP), when, a, units_label(kQDistance, s.units),
                 static_cast<unsigned>(s.trips[i].duration_s / 60u));
        clean(line);
        companion_.text(line);
      }
      for (int i = 0; i < s.session_count && i < 6; ++i) {
        const SessionSummary& m = s.sessions[i];
        char when[32];
        format_wall(m.wall_start, when, sizeof(when));
        snprintf(line, sizeof(line), "%s %d %s: %lld min, %.0f / %.0f, %.2f V", tr(T_HIST_SESSION), m.session, when,
                 static_cast<long long>((m.wall_end - m.wall_start) / 60), static_cast<double>(m.max_coolant),
                 static_cast<double>(m.max_oil), static_cast<double>(m.min_voltage < 999 ? m.min_voltage : 0));
        clean(line);
        companion_.text(line);
      }
      break;
    }
    case kTabDeveloper: {
      companion_.text(tr(T_DEV_PASSENGER));
      companion_.text(tr(s.developer_mode == kDevOn ? T_ON : T_OFF));
      if (h.drive == kDriveParked) {
        if (s.developer_mode != kDevOn) companion_.button("dev-on", tr(T_DEV_ENABLE));
        if (s.developer_mode != kDevOff) companion_.button("dev-off", tr(T_DEV_KEEP_OFF));
      }
      if (s.developer_mode != kDevOn) break;
      char keys[kSysCount][16];
      nbt::app::Companion::Row groups[kSysCount];
      for (int k = 0; k < kSysCount; ++k) {
        snprintf(keys[k], sizeof(keys[k]), "sys%d", k);
        groups[k].key = keys[k]; groups[k].text = systems[k];
      }
      companion_.list("system", tr(T_SRC_PROFILE), kSysCount, 0, groups, kSysCount);
      companion_.text(systems[system_]);
      if (selected_ >= 0) {
        value_line(s, selected_, line, sizeof(line));
        companion_.text(line);
        companion_.text(source_text(sn.r[selected_].source));
        companion_.text(signal_def(selected_).key);
      }
      static char texts[kSignalCount][120];
      nbt::app::Companion::Row rows[kSignalCount];
      unsigned total = 0;
      for (int i = 0; i < kSignalCount; ++i) {
        if (signal_def(i).system != system_ || (signal_is_custom(i) && !sn.r[i].time_ms)) continue;
        char value[192];
        value_line(s, i, value, sizeof(value));
        nbt::ui::utf8_copy(texts[total], sizeof(texts[total]) - 1, value);
        rows[total].key = signal_def(i).key;
        rows[total].text = texts[total];
        ++total;
      }
      if (first_ >= total) first_ = 0;
      if (total) companion_.list("catalog", tr(T_VIEW_EXPERT), total, first_, rows + first_, total - first_);
      break;
    }
    default: {
      if (s.caps) {
        snprintf(line, sizeof(line), "%s: %s", tr(T_SRC_PROFILE), profile_text(s.caps->profile));
        clean(line);
        companion_.text(line);
        for (int k = 0; k < kSysCount; ++k) {
          snprintf(line, sizeof(line), "%s: %s (%s)", system_text(k), presence_text(s.caps->presence[k]),
                   evidence_text(s.caps->evidence[k]));
          clean(line);
          companion_.text(line);
        }
        const Profile& pr = profile_get(s.caps->profile);
        for (int u = 0; u < s.caps->unit_count && u < 10; ++u) {
          char addr[8];
          if (pr.units[u].address) snprintf(addr, sizeof(addr), "%02X", pr.units[u].address);
          else snprintf(addr, sizeof(addr), "?");
          snprintf(line, sizeof(line), "%s %s: %s (%s)", pr.units[u].name, addr, presence_text(s.caps->unit_presence[u]),
                   evidence_text(s.caps->unit_evidence[u]));
          clean(line);
          companion_.text(line);
        }
      }
      break;
    }
  }
  companion_.text(tr(T_NOT_BMW));
  companion_.publish();
  return cmd;
}

}  // namespace hs
