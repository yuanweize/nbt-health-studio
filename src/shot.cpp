// SPDX-License-Identifier: MPL-2.0
/* Desktop tool, without a window: every view drawn by the application's own
 * code from the simulated drive, written as PPM pictures (make shots turns
 * them into PNG files under docs/screens). The theme and language come from NBT_THEME
 * and NBT_LANGUAGE, as NBT Manager passes them.
 *   healthstudio-shot <dir> [width height]
 * Every picture is of simulated data, and says DEMO. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core/demo.hpp"
#include "core/health.hpp"
#include "core/journal.hpp"
#include "core/store.hpp"
#include "core/trip.hpp"
#include "nbt/ui/frame.hpp"
#include "nbt/ui/motion.hpp"
#include "nbt/ui/renderer.hpp"
#include "nbt/ui/surface.hpp"
#include "nbt/ui/text.hpp"
#include "nbt/ui/theme.hpp"
#include "ui/screens.hpp"

extern "C" {
extern const nbt_ui_font_set healthstudio_fonts;
}

using namespace hs;

namespace {

struct Scene {
  const char* name;
  int scenario;
  uint32_t t_ms;
  int view;
  bool faults_read;
  int focus_moves;  // knob turns in the view's selection (0: browse)
  int advanced;
};

const Scene kScenes[] = {
    {"overview", kDemoParked, 900000, kViewOverview, false, 0, 0},
    {"essential-motorway", kDemoFull, kDemoMotorwayMs, kViewEssential, false, 0, 0},
    {"advanced-engine", kDemoFull, kDemoMotorwayMs, kViewAdvanced, false, 0, kAdvEngine},
    {"advanced-diesel-regen", kDemoFull, kDemoRegenMs, kViewAdvanced, false, 0, kAdvDiesel},
    {"systems", kDemoParked, 900000, kViewSystems, false, 2, 0},
    {"trends", kDemoParked, 900000, kViewTrends, false, 0, 0},
    {"expert", kDemoParked, 900000, kViewExpert, false, 3, 0},
    {"trip-service", kDemoParked, 900000, kViewTrip, false, 0, 0},
    {"faults", kDemoWarning, 25000, kViewFaults, true, 0, 0},
    {"report-qr", kDemoParked, 900000, kViewReport, false, 0, 0},
    {"sources", kDemoParked, 900000, kViewSources, false, 0, 0},
    {"overview-warning", kDemoWarning, 25000, kViewOverview, true, 0, 0},
    {"overview-nodata", kDemoNoData, 20000, kViewOverview, false, 0, 0},
    {"essential-stale", kDemoStale, 60000, kViewEssential, false, 0, 0},
    {"locked-while-moving", kDemoFull, kDemoMotorwayMs, kViewExpert, false, 0, 0},
};

bool write_ppm(const nbt::ui::Frame& f, const char* path) {
  FILE* out = fopen(path, "wb");
  if (!out) return false;
  fprintf(out, "P6\n%zu %zu\n255\n", f.width, f.height);
  for (size_t y = 0; y < f.height; ++y) {
    const unsigned char* row = f.pixels + y * f.stride;
    for (size_t x = 0; x < f.width; ++x) {
      const unsigned char px[3] = {row[x * 4 + 2], row[x * 4 + 1], row[x * 4 + 0]};  // XRGB8888, little-endian
      fwrite(px, 1, 3, out);
    }
  }
  return fclose(out) == 0;
}

void lvgl_line(const char* line) { fprintf(stderr, "lvgl: %s\n", line); }

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: %s <dir> [width height]\n", argv[0]);
    return 2;
  }
  const int width = argc > 3 ? atoi(argv[2]) : 1280, height = argc > 3 ? atoi(argv[3]) : 480;
  const char* theme = getenv("NBT_THEME");
  const char* language = getenv("NBT_LANGUAGE");
  nbt::ui::set_theme(nbt::ui::theme_from_code(theme && *theme ? theme : "bmw"));
  nbt::ui::set_language(nbt::ui::language_from_code(language && *language ? language : "en"));
  nbt::ui::use_fonts(&healthstudio_fonts);
  nbt::ui::set_motion(false);
  nbt::ui::set_log(&lvgl_line);
  nbt::ui::lvgl_init();

  nbt::ui::Frame frame;
  memset(&frame, 0, sizeof(frame));
  frame.pixels = static_cast<unsigned char*>(calloc(static_cast<size_t>(width) * 4, static_cast<size_t>(height)));
  frame.width = static_cast<size_t>(width);
  frame.height = static_cast<size_t>(height);
  frame.stride = static_cast<size_t>(width) * 4;
  nbt::ui::Surface* surface = new nbt::ui::Surface;
  nbt::ui::PageRenderer* renderer = new nbt::ui::PageRenderer;
  Screens* screens = new Screens;
  bool rebound = false;
  if (!frame.pixels || !surface->bind(frame, false, &rebound) || !screens->init(surface->screen(), width, height, 0, false)) {
    fprintf(stderr, "no display\n");
    return 1;
  }
  int written = 0;
  for (size_t k = 0; k < sizeof(kScenes) / sizeof(kScenes[0]); ++k) {
    const Scene& sc = kScenes[k];
    Store* store = new Store;
    HealthMemory memory;
    health_init(&memory);
    HealthReport health;
    Snapshot* snap = new Snapshot;
    TripMeter trip;
    const uint64_t base = 1000;
    for (uint64_t t = 0; t <= sc.t_ms; t += 500) {
      demo_step(store, t, base + t, sc.scenario);
      store->tick(base + t);
      if (t % 1000 == 0) {
        store->snapshot(base + t, snap);
        HealthInput in = {snap, -1};
        health_evaluate(in, &memory, &health);
        trip.update(*snap, 1798113600 + static_cast<int64_t>(t / 1000), NULL);
      }
    }
    const uint64_t now = base + sc.t_ms;
    store->snapshot(now, snap);
    Dtc dtcs[16];
    const int dtc_count = sc.faults_read ? demo_faults(sc.scenario, dtcs, 16) : 0;
    HealthInput in = {snap, sc.faults_read ? dtc_count : -1};
    health_evaluate(in, &memory, &health);
    TripRow trips[3] = {{1798027200, 2460, 31.4f, false, 2.3f, 91, 104, 13.8f, false},
                        {1797940800, 5340, 92.7f, false, 5.6f, 94, 109, 13.7f, true},
                        {1797933600, 720, 4.1f, true, -1, 64, 41, 13.9f, false}};
    char report[256];
    summary_text(*snap, health, dtc_count, sc.faults_read, report, sizeof(report));
    UiState st;
    memset(&st, 0, sizeof(st));
    st.snap = snap;
    st.health = &health;
    st.store = store;
    st.units.imperial = false;
    st.units.pressure = kPressBar;
    st.demo = true;
    st.cds_granted = false;
    st.dtcs = dtcs;
    st.dtc_count = dtc_count;
    st.diag.fault_state = sc.faults_read ? kFaultsDone : kFaultsNotRead;
    st.diag.units_answered = sc.faults_read ? 3 : 0;
    st.trip = &trip.current();
    st.trips = trips;
    st.trip_count = 3;
    st.service.oil_done_km = 178900;
    st.service.oil_done_wall = 1755000000;
    st.oil_interval_km = 15000;
    st.report_text = report;
    st.version = "0.1.0";
    st.platform = "desktop";
    st.history_on = true;
    screens->set_advanced(sc.advanced);
    screens->update(st);  // takes the drive state first
    screens->set_view(sc.view);
    if (sc.focus_moves) {
      nbt::ui::NavEvent e = {nbt::ui::kNavSelect, 0, 0};
      screens->on_nav(e, st);
      e.key = nbt::ui::kNavNext;
      for (int i = 0; i < sc.focus_moves; ++i) screens->on_nav(e, st);
    }
    screens->update(st);
    if (screens->is_page_view()) {
      renderer->invalidate();
      renderer->render(screens->page(), frame, NULL);
    } else {
      lv_obj_invalidate(surface->screen());
      surface->refresh(NULL);
    }
    char path[512];
    snprintf(path, sizeof(path), "%s/%s.ppm", argv[1], sc.name);
    if (write_ppm(frame, path)) {
      ++written;
      printf("%s\n", path);
    } else {
      fprintf(stderr, "%s: not written\n", path);
    }
    delete snap;
    delete store;
  }
  screens->release();
  surface->release();
  delete screens;
  delete renderer;
  delete surface;
  free(frame.pixels);
  return written == static_cast<int>(sizeof(kScenes) / sizeof(kScenes[0])) ? 0 : 1;
}
