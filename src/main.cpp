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
#include "core/analysis.hpp"
#include "core/demo.hpp"
#include "core/health.hpp"
#include "core/history.hpp"
#include "core/journal.hpp"
#include "core/profile.hpp"
#include "core/regen.hpp"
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
  int profile;        // ProfileId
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
    else if (!strcmp(src, "demo-std")) c.scenario = kDemoStandard;
  }
  c.units.imperial = is(s, "units", "imperial", "metric");
  const char* p = s.get("pressure", "bar");
  c.units.pressure = !strcmp(p, "kpa") ? kPressKpa : !strcmp(p, "psi") ? kPressPsi : kPressBar;
  const char* sv = s.get("start_view", "overview");
  c.start_view = !strcmp(sv, "essential") ? kViewEssential : !strcmp(sv, "advanced") ? kViewAdvanced : kViewOverview;
  const char* adv = s.get("advanced", "engine");
  c.advanced = !strcmp(adv, "diesel")       ? kAdvDiesel
               : !strcmp(adv, "thermal")    ? kAdvThermal
               : !strcmp(adv, "electrical") ? kAdvElectrical
               : !strcmp(adv, "scr")        ? kAdvScr
                                            : kAdvEngine;
  const char* d = s.get("display", "auto");
  c.display = !strcmp(d, "day") ? 1 : !strcmp(d, "night") ? 2 : 0;
  c.bus_rate = is(s, "bus_rate", "normal", "gentle") ? 4 : 2;
  c.oil_interval = static_cast<float>(atoi(s.get("oil_interval", "15000")));
  if (c.oil_interval < 1000) c.oil_interval = 15000;
  c.history = !is(s, "history", "off", "on");
  c.experimental = !is(s, "experimental", "off", "on");
  c.profile = profile_by_id(s.get("profile", "auto"));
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

/* The signals this session can get from definition files (or the demo):
 * health tells "not monitored" from "no data yet" with it. */
void defined_mask(const DefinitionSet& defs, bool demo_defs, uint8_t* out) {
  memset(out, 0, kSignalCount);
  for (int i = 0; i < defs.count; ++i)
    if (defs.defs[i].signal >= 0 && defs.defs[i].signal < kSignalCount) out[defs.defs[i].signal] = 1;
  if (demo_defs) memset(out, 1, kSignalCount);
}

/* Discovery from the diagnostics: which of the profile's units answered. */
void discovery_from(const DiagStatus& d, int profile, Discovery* out) {
  out->engine_index_read = d.engine_index_read;
  out->diesel_index = d.dde_known;
  out->units_answered = 0;
  const Profile& p = profile_get(profile);
  for (int i = 0; i < DiagWorker::kFaultUnitCount; ++i) {
    if (!(d.answered_mask & (1u << i))) continue;
    for (int u = 0; u < p.unit_count && u < 16; ++u)
      if (p.units[u].address == DiagWorker::kFaultUnits[i]) out->units_answered |= 1u << u;
  }
}

#if !defined(__QNX__) && !defined(__QNXNTO__)
/* Desktop only: a recorded session as the data source (NBT_HS_REPLAY=<file>),
 * for bug reports and demonstrations without a car. One row per 5 s, looped. */
HistoryReader* open_replay() {
  const char* path = getenv("NBT_HS_REPLAY");
  if (!path || !*path) return NULL;
  FILE* f = fopen(path, "rb");
  if (!f) return NULL;
  static char buf[4 * 1024 * 1024];
  const size_t n = fread(buf, 1, sizeof(buf), f);
  fclose(f);
  HistoryReader* r = new HistoryReader;
  if (!r->parse(buf, n)) {
    delete r;
    return NULL;
  }
  nbt::app::log_info("replay: %s, %u rows, %d values", path, static_cast<unsigned>(r->rows()), r->mapped());
  return r;
}
#endif

/* The status line in NBT Manager: 24 printable ASCII characters. */
void status_line(const Snapshot& s, const HealthReport& h, bool demo, char* out, size_t cap) {
  static const char* const kWord[] = {"NO DATA", "NO DATA", "NO FINDING", "NOTE", "CHECK", "ALERT"};
  char v[24] = "";
  int n = 0;
  if (fresh(s.r[kCoolant])) n = snprintf(v, sizeof(v), " %dC", static_cast<int>(s.r[kCoolant].value + 0.5f));
  if (n < 0) n = 0;
  if (fresh(s.r[kModuleVoltage]) && static_cast<size_t>(n) < sizeof(v))
    snprintf(v + n, sizeof(v) - static_cast<size_t>(n), " %.1fV", static_cast<double>(s.r[kModuleVoltage].value));
  char cov[16] = "";
  if (h.considered && !h.findings) snprintf(cov, sizeof(cov), " %d/%d", h.checked, h.considered);
  /* With no finding, how much was checked; with one, the key values. */
  snprintf(out, cap, "%s%s%s", demo ? "DEMO " : "", kWord[h.overall <= kLvlCrit ? h.overall : 0], h.findings ? v : cov);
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
  int developer_mode = journal.load_developer_mode();
  bool developer_prompted = false;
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
  HistoryReader* replay = NULL;
#if !defined(__QNX__) && !defined(__QNXNTO__)
  if (cfg.mode == kModeDemo) replay = open_replay();
#endif
  static uint8_t defined[kSignalCount];
  defined_mask(defs, cfg.mode == kModeDemo && !replay && demo_has_definitions(cfg.scenario), defined);
  Discovery discovery;
  discovery_init(&discovery);
  static Capabilities caps;
  RegenTracker& regen = *new RegenTracker;
  static RegenEvent regens[8];
  int regen_count = journal.recent_regens(regens, 8);
  static SessionSummary sessions[12];
  int session_count = journal.recent_sessions(sessions, 12);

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
  /* Desktop only: start the simulated drive this many seconds in
   * (NBT_HS_DEMO_AT), for demonstrations; the head unit always starts at 0. */
  uint64_t demo_at_ms = 0;
#if !defined(__QNX__) && !defined(__QNXNTO__)
  if (const char* at = getenv("NBT_HS_DEMO_AT")) demo_at_ms = static_cast<uint64_t>(strtoul(at, NULL, 10)) * 1000u;
#endif
  store.snapshot(t0, &snap);
  capabilities_make(cfg.profile, discovery, snap, &caps);
  HealthInput hin = {&snap, -1, &caps, defined};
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
  st.demo = cfg.mode == kModeDemo && !replay;
  st.developer_mode = developer_mode;
  st.replay = replay != NULL;
  st.diag = diag.status();
  st.caps = &caps;
  st.regen = &regen;
  st.regens = regens;
  st.regen_count = regen_count;
  st.sessions = sessions;
  st.session_count = session_count;
  screens.update(st);
  /* The first frame, drawn now: the health check logs its digest. */
  window.show(own);

  nbt::app::log_info("ready, %dx%d, caps %s, source %s, %s", window.width(), window.height(), lifecycle.bridge_caps(),
                     lifecycle.settings().get("source", "auto"), platform);
  if (!lifecycle.send_ready()) return 1;

  /* 4. The loop. */
  bool was_page = false;
  uint64_t next_ui = 0, next_slow = 0, next_sessions = 0;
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
        case kCmdMarkBrake:
          if (health.drive == kDriveParked && wall_valid(wall_now())) {
            service.brake_done_wall = wall_now();
            nbt::app::log_info("brake fluid change marked: %s", journal.save_service(service) ? "saved" : "not saved");
          }
          break;
        case kCmdSaveReport: {
          const ReportContext ctx = {&caps, regens, regen_count, sessions, session_count, &st.charge};
          report_saved = journal.write_report(snap, health, dtcs, dtc_count, st.diag.fault_state == kFaultsDone,
                                              trip_meter.current(), report_text, sizeof(report_text), wall_now(), &ctx)
                             ? 1
                             : -1;
          nbt::app::log_info("report %s", report_saved > 0 ? "saved" : "not saved");
          break;
        }
        case kCmdDevOn:
        case kCmdDevOff:
          if (health.drive == kDriveParked) {
            developer_mode = cmd == kCmdDevOn ? kDevOn : kDevOff;
            nbt::app::log_info("developer mode %s: %s", developer_mode == kDevOn ? "on" : "off",
                               journal.save_developer_mode(developer_mode) ? "saved" : "session only");
          }
          break;
        case kCmdNextAdvanced: screens.set_advanced((screens.advanced_set() + 1) % kAdvSetCount); break;
        default: break;
      }
    }

    /* Sources. */
    if (replay) {
      /* A row every 5 s, held (re-stamped) until the next one. */
      static float row[kSignalCount];
      static uint64_t next_row = 0;
      static bool have_row = false;
      if (now >= next_row) {
        int64_t w = 0;
        if (!replay->next(&w, row)) {
          replay->rewind();
          have_row = replay->next(&w, row);
        } else {
          have_row = true;
        }
        next_row = now + kLogEveryMs;
      }
      if (have_row) replay_apply(row, &store, now);
    } else if (cfg.mode == kModeDemo) {
      demo_step(&store, now - t0 + demo_at_ms, now, cfg.scenario);
    } else {
      cds.poll(&store, now);
    }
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
      if (cfg.mode != kModeDemo) discovery_from(st.diag, cfg.profile, &discovery);
      capabilities_make(cfg.profile, discovery, snap, &caps);
      health_evaluate(hin, &memory, &health);
      st.charge = charge_view(snap, health.engine_known, health.engine_running);
      diag.set_drive(health.drive == kDriveParked, health.drive == kDriveMoving);
      if (now >= next_slow) {
        next_slow = now + 1000;
        Trip ended;
        if (trip_meter.update(snap, wall_now(), &ended)) {
          journal.add_trip(ended);
          trip_count = journal.recent_trips(trips, 8);
        }
        RegenEvent done;
        if (regen.update(snap, wall_now(), &done)) {
          nbt::app::log_info("regeneration: %u s, %s, outcome %d", static_cast<unsigned>(done.duration_s),
                             done.evidence == kRegenEvTemperature ? "estimated" : "confirmed by the DDE", done.outcome);
          journal.add_regen(done);
          regen_count = journal.enabled() ? journal.recent_regens(regens, 8) : regen_count;
          if (!journal.enabled() && regen_count < 8) {
            memmove(regens + 1, regens, sizeof(RegenEvent) * static_cast<size_t>(regen_count));
            regens[0] = done;
            ++regen_count;
          }
        }
        /* The derived flag, unless the DDE gives its own. */
        if (!(fresh(snap.r[kDpfRegen]) && snap.r[kDpfRegen].source != kSrcDerived) &&
            (fresh(snap.r[kDpfInTemp]) || fresh(snap.r[kEgt])))
          store.set(kDpfRegen, regen.active() ? 1.0f : 0.0f, kSrcDerived, now, true);
        journal.log(snap, wall_now());
        if (now >= next_sessions) {
          next_sessions = now + 60000;
          session_count = journal.recent_sessions(sessions, 12);
        }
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
      st.demo = cfg.mode == kModeDemo && !replay;
      st.regen_count = regen_count;
      st.session_count = session_count;
      st.cds_granted = cds.granted();
      st.cds_alive = cds.alive(now);
      st.cds_values = cds.names_with_values();
      st.diag_enabled = diag_enabled;
      st.dtc_count = dtc_count;
      st.companion = phone.available();
      st.developer_mode = developer_mode;
      st.history_on = journal.enabled() && cfg.history;
      st.trip_count = trip_count;
      st.service = service;
      st.wall = wall_now();
      st.oil_interval_km = cfg.oil_interval;
      st.report_saved = report_saved;
      screens.update(st);
      if (user && !st.demo && !st.replay && !developer_prompted && developer_mode == kDevUnchosen &&
          health.drive == kDriveParked) {
        developer_prompted = true;
        screens.prompt_developer();
        screens.update(st);
      }
      const Command phone_cmd = phone.update(st);
      if (phone_cmd == kCmdReadFaults) read_faults(cfg, health, &diag, dtcs, &dtc_count, &demo_faults_read);
      if (phone_cmd == kCmdDevOn || phone_cmd == kCmdDevOff) {
        if (health.drive == kDriveParked) {
          developer_mode = phone_cmd == kCmdDevOn ? kDevOn : kDevOff;
          nbt::app::log_info("developer mode %s: %s", developer_mode == kDevOn ? "on" : "off",
                             journal.save_developer_mode(developer_mode) ? "saved" : "session only");
        }
      }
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
      if (next.profile != cfg.profile) nbt::app::log_info("vehicle profile: %s", profile_get(next.profile).id);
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
  delete replay;
  delete &regen;
  screens.release();
  own.release();
  window.close();
  delete &diag;
  delete &screens;
  delete &store;
  lifecycle.close_fds();
  return 0;
}
