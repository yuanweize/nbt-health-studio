// SPDX-License-Identifier: MPL-2.0
#include "ui/phone.hpp"

#include <stdio.h>
#include <string.h>

#include "nbt/ui/text.hpp"
#include "text.hpp"

namespace hs {

using namespace healthstudio;

namespace {

enum Tab { kTabOverview, kTabLive, kTabFaults, kTabTrip, kTabs };

/* The companion takes 1-120 bytes without tabs or control characters. */
void clean(char* s) {
  for (; *s; ++s)
    if (static_cast<unsigned char>(*s) < 0x20) *s = ' ';
}

}  // namespace

Command PhonePage::update(const UiState& s) {
  if (!companion_.available()) return kCmdNone;
  Command cmd = kCmdNone;
  const char* tabs[kTabs] = {tr(T_VIEW_OVERVIEW), tr(T_Q_LIVE), tr(T_VIEW_FAULTS), tr(T_VIEW_TRIP)};
  for (nbt::app::Companion::Event e; companion_.next(&e);) {
    unsigned first = 0;
    if (nbt::app::Companion::window(e, &first)) {
      first_ = first;
    } else if (!strcmp(e.id, "tab")) {
      for (int i = 0; i < kTabs; ++i)
        if (!strcmp(e.value, tabs[i])) tab_ = i, first_ = 0;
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
  snprintf(line, sizeof(line), "%s%s", tr(T_APP_NAME), s.demo ? " · DEMO" : "");
  companion_.title(line);
  companion_.choice("tab", tr(T_VIEW_OVERVIEW), tabs[tab_], tabs, kTabs);
  if (s.demo) companion_.text(tr(T_DEMO_BANNER));
  const HealthReport& h = *s.health;
  switch (tab_) {
    case kTabOverview: {
      snprintf(line, sizeof(line), "%s", verdict_text(h.overall));
      companion_.text(line);
      char a[12], b[12];
      snprintf(a, sizeof(a), "%d", s.snap->live);
      snprintf(b, sizeof(b), "%d", s.snap->stale);
      nbt::ui::textf(line, sizeof(line), tr(T_COUNTS), a, b);
      companion_.text(line);
      for (int k = 0; k < kSysCount; ++k) {
        const SystemHealth& sh = h.sys[k];
        char reason[120];
        reason_text(sh, s.defs, reason, sizeof(reason));
        snprintf(line, sizeof(line), "%s: %s. %s", system_text(k), level_text(sh.level),
                 sh.level >= kLvlInfo ? reason : "");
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
        const Reading& r = s.snap->r[i];
        if (signal_is_custom(i) && !r.time_ms) continue;
        char v[24];
        signal_value_text(i, r, s.defs, s.units, v, sizeof(v));
        if (has_value(r))
          snprintf(texts[total], sizeof(texts[0]), "%s: %s %s (%s)", signal_name(i, s.defs), v,
                   signal_unit(i, s.defs, s.units), quality_text(r.quality));
        else
          snprintf(texts[total], sizeof(texts[0]), "%s: %s", signal_name(i, s.defs), quality_text(r.quality));
        clean(texts[total]);
        rows[total].key = signal_def(i).key;
        rows[total].text = texts[total];
        ++total;
      }
      if (first_ >= total) first_ = 0;
      companion_.list("values", tr(T_Q_LIVE), total, first_, rows + first_, total - first_);
      break;
    }
    case kTabFaults: {
      if (s.diag.fault_state == kFaultsReading) companion_.progress(tr(T_FAULTS_READING), s.diag.fault_progress);
      if (s.health->drive == kDriveParked) companion_.button("read", tr(T_FAULTS_READ));
      else companion_.text(tr(T_FAULTS_LOCKED));
      if (s.diag.fault_state == kFaultsDone && !s.dtc_count) companion_.text(tr(T_FAULTS_NONE));
      if (s.diag.fault_state == kFaultsNotRead) companion_.text(tr(T_FAULTS_NOT_READ));
      for (int i = 0; i < s.dtc_count && i < 12; ++i) {
        const Dtc& d = s.dtcs[i];
        char code[8];
        if (d.kind == kDtcUnit) dtc_unit_text(d.code, code);
        else dtc_obd_text(static_cast<uint16_t>(d.code), code);
        const char* unit = ecu_name(d.ecu);
        snprintf(line, sizeof(line), "%s %02X: %s%s", unit ? unit : "ECU", d.ecu, code,
                 d.kind == kDtcUnit ? "" : d.kind == kDtcObdStored ? " (stored)" : " (pending)");
        companion_.text(line);
        if (i < 6) {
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
    default: {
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
      const float odo = has_value(s.snap->r[kOdometer]) ? s.snap->r[kOdometer].value : -1;
      const int used = service_used_percent(s.service, odo, s.oil_interval_km);
      if (used >= 0) companion_.progress(tr(T_SERVICE_OIL), static_cast<unsigned>(used > 100 ? 100 : used));
      else companion_.text(tr(T_SERVICE_UNSET));
      for (int i = 0; i < s.trip_count && i < 8; ++i) {
        char when[32], a[16];
        format_wall(s.trips[i].wall_start, when, sizeof(when));
        format_value(a, sizeof(a), units_convert(kQDistance, s.trips[i].distance_km, s.units), 1);
        snprintf(line, sizeof(line), "%s: %s %s, %u min", when, a, units_label(kQDistance, s.units),
                 static_cast<unsigned>(s.trips[i].duration_s / 60u));
        companion_.text(line);
      }
      break;
    }
  }
  companion_.text(tr(T_NOT_BMW));
  companion_.publish();
  return cmd;
}

}  // namespace hs
