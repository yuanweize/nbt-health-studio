// SPDX-License-Identifier: MPL-2.0
/* The car's screens. Live views (Overview, Essential, Advanced, Systems,
 * Trends, Expert) are LVGL objects of our own on a Surface, made once and
 * changed in place; list views (Trip & service, Fault memory, Share report,
 * Data sources) are the UI kit's Pages in NBT Manager's look.
 *
 * Driving safety: while the car moves, or its speed is unknown, only
 * Overview, Essential, Advanced and Trip & service can be reached; the
 * others say "Available when parked" (Data sources also when the speed is
 * unknown, so a car without data can say why). The views turn with the
 * controller; a push opens a view's selection, BACK closes it. */
#ifndef HS_UI_SCREENS_HPP
#define HS_UI_SCREENS_HPP

#include <stdint.h>

#include "car/diag_worker.hpp"
#include "core/defs.hpp"
#include "core/dtc.hpp"
#include "core/health.hpp"
#include "core/journal.hpp"
#include "core/store.hpp"
#include "core/trip.hpp"
#include "core/units.hpp"
#include "lvgl.h"
#include "nbt/ui/nav.hpp"
#include "nbt/ui/page.hpp"
#include "nbt/ui/qr.hpp"
#include "ui/look.hpp"

namespace hs {

enum View {
  kViewOverview,
  kViewEssential,
  kViewAdvanced,
  kViewSystems,
  kViewTrends,
  kViewExpert,
  kViewTrip,
  kViewFaults,
  kViewReport,
  kViewSources,
  kViewCount
};

enum AdvancedSet { kAdvEngine, kAdvDiesel, kAdvThermal, kAdvSetCount };

/* Everything a frame shows, gathered by main.cpp. */
struct UiState {
  const Snapshot* snap;
  const HealthReport* health;
  const Store* store;  // history
  const DefinitionSet* defs;
  Units units;
  bool night;
  bool demo;
  bool cds_granted, cds_alive;
  int cds_values;
  bool diag_enabled;
  DiagStatus diag;
  const Dtc* dtcs;
  int dtc_count;
  bool companion;
  bool history_on;
  const Trip* trip;
  const TripRow* trips;
  int trip_count;
  Service service;
  float oil_interval_km;
  const char* report_text;  // the QR code's
  int report_saved;         // 0 not yet, 1 saved, -1 failed
  const char* version;
  const char* platform;     // "NBT EVO" / "NBT" / "desktop"
};

enum Command { kCmdNone, kCmdQuit, kCmdReadFaults, kCmdMarkService, kCmdSaveReport, kCmdNextAdvanced };

class Screens {
 public:
  Screens();
  /* Builds the live views' objects on `screen` (w x h pixels). */
  bool init(lv_obj_t* screen, int w, int h, int advanced_set, bool night);
  void release();
  /* Rebuild after the look changed (night mode) or the frame was remade. */
  bool rebuild(lv_obj_t* screen, int w, int h, bool night);
  int view() const { return view_; }
  void set_view(int view);
  /* Whether the current view is one of the kit's Pages (main shows page()). */
  bool is_page_view() const { return view_ >= kViewTrip; }
  nbt::ui::Page& page() { return page_; }
  /* A move on a live view, or an Action on a page view; returns a command. */
  Command on_nav(const nbt::ui::NavEvent& e, const UiState& s);
  Command on_action(const nbt::ui::Action& a, const UiState& s);
  /* Refreshes the live view or fills the page. */
  void update(const UiState& s);
  int advanced_set() const { return adv_set_; }
  void set_advanced(int set);
  /* Can `view` be shown in drive state `drive`? */
  static bool allowed(int view, int drive, bool demo);
  /* A notice shown for a few seconds (a view locked as the car moves off). */
  const char* toast() const { return toast_[0] ? toast_ : NULL; }

 private:
  struct Tile {
    lv_obj_t *box, *name, *value, *unit, *quality, *dot, *bar_track, *bar_fill, *extra;
    int32_t w;
    lv_obj_t* spark[4];
    lv_point_precise_t pts[4][64];
    int sig;
  };
  struct Node {
    lv_obj_t *box, *name, *value;
  };
  void build_frame();
  void build_overview();
  void build_essential();
  void build_advanced();
  void build_systems();
  void build_trends();
  void build_expert();
  void build_locked();
  void make_tile(Tile* t, lv_obj_t* parent, int32_t x, int32_t y, int32_t w, int32_t h, bool spark, bool big);
  void update_frame(const UiState& s);
  void update_tile(Tile* t, int sig, const UiState& s, bool spark);
  void update_overview(const UiState& s);
  void update_essential(const UiState& s);
  void update_advanced(const UiState& s);
  void update_systems(const UiState& s);
  void update_trends(const UiState& s);
  void update_expert(const UiState& s);
  void fill_trip(const UiState& s);
  void fill_faults(const UiState& s);
  void fill_report(const UiState& s);
  void fill_sources(const UiState& s);
  void draw_series(lv_obj_t** lines, lv_point_precise_t (*pts)[64], int max_lines, const float* v, int n,
                   int32_t x, int32_t y, int32_t w, int32_t h, float lo, float hi, uint32_t color);
  void show_layer(int view);
  bool focusable() const;
  void move_selection(int delta, const UiState& s);
  void step_view(int delta, const UiState& s);

  lv_obj_t* screen_;
  int w_, h_;
  Look look_;
  int view_;
  bool focus_;
  int adv_set_;
  int drive_;
  char toast_[96];
  uint64_t toast_until_;
  uint64_t now_;

  // The frame around every view.
  lv_obj_t *title_, *chip_demo_, *chip_demo_text_, *status_, *hint_, *dots_[kViewCount];
  lv_obj_t* layer_[kViewCount];  // the live views' roots (and the locked notice)
  lv_obj_t* locked_;

  // Overview.
  lv_obj_t *ov_dot_, *ov_verdict_, *ov_counts_;
  lv_obj_t *ov_card_[kSysCount], *ov_stripe_[kSysCount], *ov_name_[kSysCount], *ov_state_[kSysCount];
  int ov_sel_;
  // Essential.
  lv_obj_t *es_arc_bg_, *es_arc_, *es_rpm_, *es_rpm_unit_, *es_sub_, *es_rpm_q_;
  Tile es_tile_[4];
  // Advanced.
  Tile adv_tile_[8];
  // Systems.
  Node node_[14];
  lv_obj_t* sys_lines_[16];
  lv_point_precise_t sys_pts_[16][2];
  lv_obj_t *sys_title_, *sys_state_, *sys_reason_, *sys_row_name_[6], *sys_row_value_[6], *sys_note_;
  int sys_sel_;
  // Trends.
  lv_obj_t* tr_lines_[8];
  lv_point_precise_t tr_pts_[8][64];
  lv_obj_t *tr_grid_[3], *tr_hi_, *tr_lo_, *tr_name_, *tr_value_, *tr_unit_, *tr_quality_, *tr_stats_[3], *tr_window_,
      *tr_empty_;
  int tr_sel_;
  // Expert.
  lv_obj_t *ex_row_[9], *ex_name_[9], *ex_value_[9], *ex_q_[9];
  lv_obj_t *ex_d_name_, *ex_d_value_, *ex_d_source_, *ex_d_quality_, *ex_d_stats_, *ex_d_guide_, *ex_d_explain_,
      *ex_d_pos_;
  int ex_sel_, ex_first_;
  // Pages.
  nbt::ui::Page page_;
  nbt::ui::ItemList<40> items_;
  nbt::ui::Dialog dialog_;
  bool dialog_open_;
  nbt::ui::QrCode qr_;
  char qr_text_[256];
  char lines_[nbt::ui::kPageLines][128];
  char status_text_[48], hint_text_[96];
  size_t page_focus_[kViewCount];
};

/* Texts shared with the phone page. */
const char* signal_name(int sig, const DefinitionSet* defs);
const char* signal_unit(int sig, const DefinitionSet* defs, const Units& u);
/* The value in display units as text ("-" when none). */
void signal_value_text(int sig, const Reading& r, const DefinitionSet* defs, const Units& u, char* out, size_t cap);
const char* level_text(int level);
const char* quality_text(int quality);
const char* source_text(int source);
const char* system_text(int sys);
/* The reason of a system's status as a sentence. */
void reason_text(const SystemHealth& sh, const DefinitionSet* defs, char* out, size_t cap);
const char* verdict_text(int level);

}  // namespace hs

#endif
