// SPDX-License-Identifier: MPL-2.0
/* What Health Studio keeps, all in the application's private data folder on
 * the head unit (NBT_DATA_DIR) and nowhere else: no account, no cloud, no
 * VIN, no position.
 *   history/session-NNNN.csv  one row every 5 s while values are live; at
 *                             most kSessions files of kSessionBytes each
 *   history/sessions.csv      one summary row per finished session
 *   trips.csv                 one row per finished trip
 *   regen.csv                 one row per particulate filter regeneration seen
 *                             the last kSummaryRows valid rows of each CSV
 *   service.txt               the odometer at the last oil service marked
 *   report.md                 the last report the owner asked for
 * Files are small and written in whole lines; a full disk only stops the
 * logging. */
#ifndef HS_CORE_JOURNAL_HPP
#define HS_CORE_JOURNAL_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "core/analysis.hpp"
#include "core/dtc.hpp"
#include "core/health.hpp"
#include "core/history.hpp"
#include "core/profile.hpp"
#include "core/regen.hpp"
#include "core/store.hpp"
#include "core/trip.hpp"

namespace hs {

static const int kSessions = 20;
static const int kSummaryRows = 256;
static const long kSessionBytes = 1024L * 1024L;
static const uint32_t kLogEveryMs = 5000;

struct TripRow {
  int64_t wall_start;
  uint32_t duration_s;
  float distance_km;
  bool estimated;
  float fuel_l;  // < 0 none
  float max_coolant, max_oil, min_voltage;
  bool regen;
};

/* What the report adds beyond the values (all optional). */
struct ReportContext {
  const Capabilities* caps;
  const RegenEvent* regens;
  int regen_count;
  const SessionSummary* sessions;
  int session_count;
  const ChargeView* charge;
};

enum DeveloperMode { kDevUnchosen, kDevOff, kDevOn };

class Journal {
 public:
  Journal();
  ~Journal();
  /* `dir` the data folder; empty or NULL: nothing is kept (a health check). */
  void open(const char* dir, bool history);
  void close();
  bool enabled() const { return dir_[0] != 0; }
  /* A history row when one is due (fresh values only). */
  void log(const Snapshot& s, int64_t wall_now);
  void add_trip(const Trip& t);
  /* The last trips, newest first; returns how many. */
  int recent_trips(TripRow* out, int cap) const;
  void add_regen(const RegenEvent& e);
  /* The last regenerations, newest first (at most 16). */
  int recent_regens(RegenEvent* out, int cap) const;
  /* The current session (when it has rows), then the finished ones, newest
   * first (at most 20). */
  int recent_sessions(SessionSummary* out, int cap) const;
  int load_developer_mode() const;
  bool save_developer_mode(int mode);
  bool load_service(Service* s) const;
  bool save_service(const Service& s);
  /* Writes report.md; `text` receives a short plain summary (the QR code's
   * and the phone's), at most `cap` bytes. */
  bool write_report(const Snapshot& s, const HealthReport& h, const Dtc* dtcs, int dtc_count,
                    bool dtc_read, const Trip& trip, char* text, size_t cap, int64_t wall_now,
                    const ReportContext* ctx = NULL);
  long history_bytes() const { return bytes_; }
  int session() const { return session_; }

 private:
  Journal(const Journal&);
  Journal& operator=(const Journal&);
  bool start_session();
  void finish_session();
  void path(char* out, size_t cap, const char* name) const;
  char dir_[200];
  bool history_;
  FILE* file_;
  long bytes_;
  int session_;
  uint64_t next_ms_;
  SessionSummary summary_;
};

/* "2026-12-24 14:05" in UTC, or "-" for 0. */
void format_wall(int64_t wall, char* out, size_t cap);
/* The short summary alone (no files). */
size_t summary_text(const Snapshot& s, const HealthReport& h, int dtc_count, bool dtc_read, char* out,
                    size_t cap);
/* "OK", "PARTLY CHECKED", ... for a SysStatus (reports, the QR text). */
const char* status_word(int status);
const char* evidence_word(int evidence);

}  // namespace hs

#endif
