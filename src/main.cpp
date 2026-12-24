// SPDX-License-Identifier: MPL-2.0
/* Health Studio for NBT Manager: vehicle health, live data, engineering
 * detail and history on the iDrive screen, read only.
 *
 * The order of main() is the SDK template's: the bridge, the window, what the
 * application needs (also in a health check), ready within 5 s, then the
 * loop. Sources (iDrive car data, the engine computer through NBT Manager, or
 * the simulated drive) write into one Store; the screens, the phone page, the
 * trip meter and the journal read snapshots of it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "car/cds_reader.hpp"
#include "car/diag_worker.hpp"
#include "core/demo.hpp"
#include "core/health.hpp"
#include "core/journal.hpp"
#include "core/store.hpp"
#include "core/trip.hpp"
#include "nbt/app/clock.hpp"
#include "nbt/app/files.hpp"
#include "nbt/app/lifecycle.hpp"
#include "nbt/app/log.hpp"
#include "nbt/ui/surface.hpp"
#include "nbt/ui/text.hpp"
#include "nbt/ui/window.hpp"
#include "text.hpp"
#include "ui/phone.hpp"
#include "ui/screens.hpp"

extern "C" {
extern const nbt_ui_font_set healthstudio_fonts;
extern const char healthstudio_version[];
}

namespace {

using namespace hs;

enum SourceMode { kModeAuto, kModeCarData, kModeDemo };

struct Config {
  int mode;           // SourceMode
  int scenario;       // DemoScenario when mode == kModeDemo
  Units units;
  int start_view;
  int advanced;
  int display;        // 0 auto, 1 day, 2 night
  int bus_rate;
  float oil_interval;
  bool history;
  bool experimental;
};

bool is(const nbt::app::Settings& s, const char* key, const char* value, const char* fallback) {
  return !strcmp(s.get(key, fallback), value);
}

Config read_config(const nbt::app::Lifecycle& lc) {
  const nbt::app::Settings& s = lc.settings();
  Config c;
  const char* src = s.get("source", "auto");
  c.mode = kModeAuto;
  c.scenario = kDemoFull;
  if (!strcmp(src, "cardata")) {
    c.mode = kModeCarData;
  } else if (!strncmp(src, "demo", 4)) {
    c.mode = kModeDemo;
    if (!strcmp(src, "demo-cardata")) c.scenario = kDemoCarData;
    else if (!strcmp(src, "demo-stale")) c.scenario = kDemoStale;
    else if (!strcmp(src, "demo-warning")) c.scenario = kDemoWarning;
    else if (!strcmp(src, "demo-nodata")) c.scenario = kDemoNoData;
    else if (!strcmp(src, "demo-parked")) c.scenario = kDemoParked;
  }
  c.units.imperial = is(s, "units", "imperial", "metric");
  const char* p = s.get("pressure", "bar");
  c.units.pressure = !strcmp(p, "kpa") ? kPressKpa : !strcmp(p, "psi") ? kPressPsi : kPressBar;
  const char* sv = s.get("start_view", "overview");
  c.start_view = !strcmp(sv, "essential") ? kViewEssential : !strcmp(sv, "advanced") ? kViewAdvanced : kViewOverview;
  const char* adv = s.get("advanced", "engine");
  c.advanced = !strcmp(adv, "diesel") ? kAdvDiesel : !strcmp(adv, "thermal") ? kAdvThermal : kAdvEngine;
  const char* d = s.get("display", "auto");
  c.display = !strcmp(d, "day") ? 1 : !strcmp(d, "night") ? 2 : 0;
  c.bus_rate = is(s, "bus_rate", "normal", "gentle") ? 4 : 2;
  c.oil_interval = static_cast<float>(atoi(s.get("oil_interval", "15000")));
  if (c.oil_interval < 1000) c.oil_interval = 15000;
  c.history = !is(s, "history", "off", "on");
  c.experimental = !is(s, "experimental", "off", "on");
  return c;
}

int64_t wall_now() {
  struct timeval tv;
  if (gettimeofday(&tv, NULL) != 0) return 0;
  return tv.tv_sec > 1500000000 ? static_cast<int64_t>(tv.tv_sec) : 0;  // a clock never set says 1970
}

/* Definition files the owner sent (capability `files`). */
void load_definitions(const nbt::app::Lifecycle& lc, bool experimental, DefinitionSet* defs) {
  defs_clear(defs);
  if (experimental) defs_add_built_in(defs);
  const char* dir = lc.files_dir();
  if (!dir || !*dir) return;
  static const char* const kExt[] = {"csv", NULL};
  nbt::app::FileList* files = new nbt::app::FileList;  // about 104 KiB: not on the stack
  if (files->load(dir, kExt)) {
    for (size_t i = 0; i < files->count(); ++i) {
      size_t size = 0;
      char* text = static_cast<char*>(files->read(i, 64 * 1024, &size));
      if (!text) continue;
      const int added = defs_parse(defs, files->at(i).name, text, size);
      nbt::app::log_info("definitions: %s: %d added", files->at(i).name, added);
      free(text);
    }
  }
  delete files;
  for (int i = 0; i < defs->error_count; ++i) nbt::app::log_info("definitions: %s", defs->errors[i]);
}

/* The status line in NBT Manager: 24 printable ASCII characters. */
void status_line(const Snapshot& s, const HealthReport& h, bool demo, char* out, size_t cap) {
  static const char* const kWord[] = {"NO DATA", "NO DATA", "OK", "NOTE", "CHECK", "ALERT"};
  char v[24] = "";
  int n = 0;
  if (fresh(s.r[kCoolant])) n = snprintf(v, sizeof(v), " %dC", static_cast<int>(s.r[kCoolant].value + 0.5f));
  if (n < 0) n = 0;
  if (fresh(s.r[kModuleVoltage]) && static_cast<size_t>(n) < sizeof(v))
    snprintf(v + n, sizeof(v) - static_cast<size_t>(n), " %.1fV", static_cast<double>(s.r[kModuleVoltage].value));
  snprintf(out, cap, "%s%s%s", demo ? "DEMO " : "", kWord[h.overall <= kLvlCrit ? h.overall : 0], v);
  if (cap > 24) out[24] = 0;
}

void read_faults(const Config& cfg, const HealthReport& health, DiagWorker* diag, Dtc* dtcs, int* dtc_count,
                 bool* demo_read) {
  if (health.drive != kDriveParked) return;  // never while moving, or with the speed unknown
  if (cfg.mode == kModeDemo) {
    *dtc_count = demo_faults(cfg.scenario, dtcs, kMaxFaults);
    *demo_read = true;
  } else {
    diag->request_faults();
  }
}

}  // namespace

int main(int argc, char** argv) {
  /* 1. The bridge. */
  nbt::app::log_init("healthstudio");
  nbt::app::Lifecycle lifecycle;
  const int started = lifecycle.init(argc, argv);
  if (started != 0) return started;
  nbt::app::log_install_crash_handlers();
  nbt::app::log_set_debug(!strcmp(lifecycle.settings().get("debug_log", "off"), "on"));
  Config cfg = read_config(lifecycle);
  const bool user = lifecycle.is_user_mode();

  /* 2. The window (a frame only in a health check). */
  nbt::ui::Window window;
  const nbt::ui::WindowConfig look = {"Health Studio", 0, 0, false, &healthstudio_fonts, 0};
  if (!window.open(lifecycle, look)) return 1;
#if defined(__X86__) || defined(__i386__)
  const char* platform = "NBT (x86)";
#elif defined(__arm__)
  const char* platform = "NBT EVO (ARM)";
#else
  const char* platform = window.video().cpu_only() ? "desktop (CPU frames)" : "desktop (GL)";
#endif

  /* 3. What the application needs, also in a health check. */
  /* Objects with constructors live on the heap: no static constructors and
   * no guarded statics (the module runtime has neither), and none of their
   * size (about 50 KiB of history) on the stack. */
  Store& store = *new Store;
  static DefinitionSet defs;
  load_definitions(lifecycle, cfg.experimental, &defs);
  Journal journal;
  if (user) journal.open(lifecycle.data_dir(), cfg.history);
  Service service;
  journal.load_service(&service);
  CdsReader cds;
  DiagWorker& diag = *new DiagWorker;
  PhonePage phone;
  bool diag_enabled = false;
  if (cfg.mode != kModeDemo) {
    nbt::app::log_info("car data %s", cds.init() ? "granted" : "not granted");
    if (cfg.mode == kModeAuto && user) {
      diag_enabled = true;
      nbt::app::log_info("diagnostics %s", diag.start(&store, defs, cfg.bus_rate) ? "started" : "not granted");
    }
  }
  if (user) nbt::app::log_info("phone page %s", phone.init() ? "on" : "off");

  nbt::ui::Surface own;
  bool rebound = false;
  Screens& screens = *new Screens;
  bool night = cfg.display == 2;
  if (!own.bind(window.frame(), false, &rebound) ||
      !screens.init(own.screen(), window.width(), window.height(), cfg.advanced, night)) {
    nbt::app::log_info("no display for the screens");
    return 1;
  }
  screens.set_view(cfg.start_view);

  HealthMemory memory;
  health_init(&memory);
  TripMeter trip_meter;
  static Snapshot snap;
  static HealthReport health;
  static Dtc dtcs[kMaxFaults];
  static TripRow trips[8];
  int trip_count = journal.recent_trips(trips, 8);
  static char report_text[256];
  int report_saved = 0;
  int dtc_count = 0;
  bool demo_faults_read = false;
  const uint64_t t0 = nbt::app::monotonic_ms();
  store.snapshot(t0, &snap);
  HealthInput hin = {&snap, -1};
  health_evaluate(hin, &memory, &health);
  UiState st;
  memset(&st, 0, sizeof(st));
  st.snap = &snap;
  st.health = &health;
  st.store = &store;
  st.defs = &defs;
  st.trip = &trip_meter.current();
  st.trips = trips;
  st.dtcs = dtcs;
  st.version = healthstudio_version;
  st.platform = platform;
  st.report_text = report_text;
  st.units = cfg.units;
  st.demo = cfg.mode == kModeDemo;
  st.diag = diag.status();
  screens.update(st);
  /* The first frame, drawn now: the health check logs its digest. */
  window.show(own);

  nbt::app::log_info("ready, %dx%d, caps %s, source %s, %s", window.width(), window.height(), lifecycle.bridge_caps(),
                     lifecycle.settings().get("source", "auto"), platform);
  if (!lifecycle.send_ready()) return 1;

  /* 4. The loop. */
  bool was_page = false;
  uint64_t next_ui = 0, next_slow = 0;
  char status[32] = "STARTING";
  while (!lifecycle.stopping()) {
    const uint64_t now = nbt::app::monotonic_ms();
    window.poll(now);
    bool dirty = false;
    for (nbt::ui::NavEvent e; window.next(now, &e);) {
      Command cmd;
      if (screens.is_page_view()) {
        const nbt::ui::Action a = window.handle(screens.page(), e);
        cmd = screens.on_action(a, st);
      } else {
        cmd = screens.on_nav(e, st);
      }
      dirty = true;
      switch (cmd) {
        case kCmdQuit:
          nbt::app::log_info("BACK held: closing");
          lifecycle.request_stop();
          break;
        case kCmdReadFaults: read_faults(cfg, health, &diag, dtcs, &dtc_count, &demo_faults_read); break;
        case kCmdMarkService:
          if (health.drive == kDriveParked && has_value(snap.r[kOdometer])) {
            service.oil_done_km = snap.r[kOdometer].value;
            service.oil_done_wall = wall_now();
            nbt::app::log_info("oil service marked at %.0f km: %s", static_cast<double>(service.oil_done_km),
                               journal.save_service(service) ? "saved" : "not saved");
          }
          break;
        case kCmdSaveReport:
          report_saved = journal.write_report(snap, health, dtcs, dtc_count, st.diag.fault_state == kFaultsDone,
                                              trip_meter.current(), report_text, sizeof(report_text), wall_now())
                             ? 1
                             : -1;
          nbt::app::log_info("report %s", report_saved > 0 ? "saved" : "not saved");
          break;
        case kCmdNextAdvanced: screens.set_advanced((screens.advanced_set() + 1) % kAdvSetCount); break;
        default: break;
      }
    }

    /* Sources. */
    if (cfg.mode == kModeDemo) demo_step(&store, now - t0, now, cfg.scenario);
    else cds.poll(&store, now);
    store.tick(now);

    /* State, four times a second (and at once after input). */
    if (dirty || now >= next_ui) {
      next_ui = now + 250;
      store.snapshot(now, &snap);
      st.diag = diag.status();
      if (cfg.mode == kModeDemo) {
        st.diag.fault_state = demo_faults_read ? kFaultsDone : kFaultsNotRead;
        st.diag.units_answered = demo_faults_read ? 3 : 0;
      } else if (st.diag.fault_state == kFaultsDone) {
        dtc_count = diag.faults(dtcs, kMaxFaults);
      }
      hin.unit_fault_count = st.diag.fault_state == kFaultsDone ? dtc_count : -1;
      health_evaluate(hin, &memory, &health);
      diag.set_drive(health.drive == kDriveParked, health.drive == kDriveMoving);
      if (now >= next_slow) {
        next_slow = now + 1000;
        Trip ended;
        if (trip_meter.update(snap, wall_now(), &ended)) {
          journal.add_trip(ended);
          trip_count = journal.recent_trips(trips, 8);
        }
        journal.log(snap, wall_now());
        if (report_saved <= 0)
          summary_text(snap, health, dtc_count, st.diag.fault_state == kFaultsDone, report_text, sizeof(report_text));
      }
      /* Night: the setting, or iDrive's own day/night state when it gives
       * one (assumed non-zero = night; unverified on the NBT). */
      const bool want_night =
          cfg.display == 2 || (cfg.display == 0 && fresh(snap.r[kDayNight]) && snap.r[kDayNight].value > 0.5f);
      if (want_night != night) {
        night = want_night;
        screens.rebuild(own.screen(), window.width(), window.height(), night);
      }
      st.units = cfg.units;
      st.night = night;
      st.demo = cfg.mode == kModeDemo;
      st.cds_granted = cds.granted();
      st.cds_alive = cds.alive(now);
      st.cds_values = cds.names_with_values();
      st.diag_enabled = diag_enabled;
      st.dtc_count = dtc_count;
      st.companion = phone.available();
      st.history_on = journal.enabled() && cfg.history;
      st.trip_count = trip_count;
      st.service = service;
      st.oil_interval_km = cfg.oil_interval;
      st.report_saved = report_saved;
      screens.update(st);
      if (phone.update(st) == kCmdReadFaults) read_faults(cfg, health, &diag, dtcs, &dtc_count, &demo_faults_read);
      status_line(snap, health, cfg.mode == kModeDemo, status, sizeof(status));
    }

    bool changed = false;
    lifecycle.tick(now, status, &changed);
    if (changed) {
      Config next = read_config(lifecycle);
      nbt::app::log_set_debug(!strcmp(lifecycle.settings().get("debug_log", "off"), "on"));
      if (next.mode != cfg.mode || next.scenario != cfg.scenario)
        nbt::app::log_info("data source changed: applied at the next start");
      next.mode = cfg.mode;  // the sources stay as started
      next.scenario = cfg.scenario;
      cfg = next;
      screens.set_advanced(cfg.advanced);
    }
    (void)lifecycle.consume_show_requested();

    /* Draw: a page of the kit, or our own objects. */
    if (screens.is_page_view()) {
      window.show(screens.page(), now);
      was_page = true;
    } else {
      rebound = false;  // bind() only ever sets it
      if (!own.bind(window.frame(), false, &rebound)) break;
      if (rebound) {
        /* The frame was made anew (a desktop window resized): our objects are
         * gone. Build them again and fill them at once, before this frame. */
        nbt::app::log_debug("frame rebound: rebuilding the screens");
        screens.rebuild(own.screen(), window.width(), window.height(), night);
        screens.update(st);
      }
      if (was_page) {
        lv_obj_invalidate(own.screen());  // the page drew over our pixels
        was_page = false;
      }
      window.show(own);
    }
    window.wait(screens.is_page_view() ? 250 : 100);
  }

  /* 5. A clean end: status 0 when asked to stop. */
  diag.stop();
  journal.close();
  screens.release();
  own.release();
  window.close();
  delete &diag;
  delete &screens;
  delete &store;
  lifecycle.close_fds();
  return 0;
}
