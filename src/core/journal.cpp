// SPDX-License-Identifier: MPL-2.0
#include "core/journal.hpp"

#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "core/signals.hpp"

namespace hs {

namespace {

const char* const kLevelWord[] = {"UNKNOWN", "NOT REPORTED", "OK", "NOTE", "WARNING", "CRITICAL"};
const char* const kSystemWord[kSysCount] = {"Engine",      "Cooling",   "Lubrication", "Air/boost",
                                            "Fuel",        "Electrical", "Exhaust/DPF", "Drivetrain",
                                            "Chassis",     "Climate",   "Vehicle",     "SCR/AdBlue"};
const char* const kStatusWord[kStCount] = {"not fitted",     "not reported", "fitted, not monitored", "no data",
                                          "stale",          "partly checked", "OK",                  "note",
                                          "attention",      "critical"};
const char* const kEvidenceWord[kEvCount] = {"none", "model line", "owner", "workshop tool", "read by Health Studio"};
const char* const kRegenEvidenceWord[] = {"temperature (estimated)", "DDE counter", "DDE flag"};
const char* const kRegenOutcomeWord[] = {"ongoing", "completed", "unconfirmed", "interrupted"};
const char* const kQualityWord[] = {"unavailable", "not supported", "live", "estimated", "stale", "simulated", "replayed"};
const char* const kSourceWord[kSrcCount] = {"-",       "derived", "iDrive CDS", "OBD 01",
                                            "UDS F4xx", "UDS DDE", "definition", "demo", "replay"};

/* Appends printf-style to buf at *len (bounded). */
void add(char* buf, size_t cap, size_t* len, const char* fmt, ...) {
  if (*len + 1 >= cap) return;
  va_list ap;
  va_start(ap, fmt);
  const int n = vsnprintf(buf + *len, cap - *len, fmt, ap);
  va_end(ap);
  if (n > 0) *len += static_cast<size_t>(n) < cap - *len ? static_cast<size_t>(n) : cap - *len - 1;
}

}  // namespace

void format_wall(int64_t wall, char* out, size_t cap) {
  if (wall <= 0) {
    snprintf(out, cap, "-");
    return;
  }
  const time_t t = static_cast<time_t>(wall);
  struct tm tm;
  if (!gmtime_r(&t, &tm)) {
    snprintf(out, cap, "-");
    return;
  }
  snprintf(out, cap, "%04d-%02d-%02d %02d:%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour,
           tm.tm_min);
}

const char* status_word(int status) { return kStatusWord[status >= 0 && status < kStCount ? status : 3]; }
const char* evidence_word(int ev) { return kEvidenceWord[ev >= 0 && ev < kEvCount ? ev : 0]; }

Journal::Journal() : history_(false), file_(NULL), bytes_(0), session_(0), next_ms_(0) {
  dir_[0] = 0;
  session_summary_init(&summary_, 0);
}

Journal::~Journal() { close(); }

void Journal::path(char* out, size_t cap, const char* name) const { snprintf(out, cap, "%s/%s", dir_, name); }

void Journal::open(const char* dir, bool history) {
  close();
  dir_[0] = 0;
  if (!dir || !*dir || strlen(dir) >= sizeof(dir_) - 40) return;
  snprintf(dir_, sizeof(dir_), "%s", dir);
  history_ = history;
  char p[256];
  path(p, sizeof(p), "history");
  mkdir(p, 0700);
}

void Journal::close() {
  finish_session();
  if (file_) fclose(file_);
  file_ = NULL;
}

void Journal::finish_session() {
  if (!enabled() || !summary_.rows) return;
  char p[256];
  path(p, sizeof(p), "history/sessions.csv");
  struct stat st;
  const bool fresh_file = stat(p, &st) != 0;
  FILE* f = fopen(p, "a");
  if (f) {
    if (fresh_file)
      fprintf(f, "session,utc_start,utc_end,rows,odo_start,odo_end,max_coolant,max_oil,max_egt,max_speed,max_dpf_in,"
                 "min_voltage,min_soc,regen_hot\n");
    const SessionSummary& m = summary_;
    fprintf(f, "%d,%lld,%lld,%u,%.0f,%.0f,%.0f,%.0f,%.0f,%.0f,%.0f,%.2f,%.0f,%d\n", m.session,
            static_cast<long long>(m.wall_start), static_cast<long long>(m.wall_end), static_cast<unsigned>(m.rows),
            static_cast<double>(m.odo_start), static_cast<double>(m.odo_end), static_cast<double>(m.max_coolant),
            static_cast<double>(m.max_oil), static_cast<double>(m.max_egt), static_cast<double>(m.max_speed),
            static_cast<double>(m.max_dpf_in), static_cast<double>(m.min_voltage), static_cast<double>(m.min_soc),
            m.regen_hot ? 1 : 0);
    fclose(f);
  }
  session_summary_init(&summary_, 0);
}

bool Journal::start_session() {
  char p[256], idx[256];
  path(idx, sizeof(idx), "history/index");
  int last = 0;
  FILE* f = fopen(idx, "r");
  if (f) {
    if (fscanf(f, "%d", &last) != 1) last = 0;
    fclose(f);
  }
  session_ = last + 1;
  f = fopen(idx, "w");
  if (f) {
    fprintf(f, "%d\n", session_);
    fclose(f);
  }
  if (session_ > kSessions) {  // keep the last kSessions
    snprintf(p, sizeof(p), "%s/history/session-%04d.csv", dir_, session_ - kSessions);
    unlink(p);
  }
  snprintf(p, sizeof(p), "%s/history/session-%04d.csv", dir_, session_);
  file_ = fopen(p, "w");
  if (!file_) return false;
  bytes_ = fprintf(file_, "# Health Studio history: UTC time, then each value (empty: not live). Local only.\nutc");
  for (int i = 0; i < kSignalCount; ++i) bytes_ += fprintf(file_, ",%s", signal_def(i).key);
  bytes_ += fprintf(file_, "\n");
  fflush(file_);
  return true;
}

void Journal::log(const Snapshot& s, int64_t wall_now) {
  if (!enabled() || !history_) return;
  if (s.now_ms < next_ms_) return;
  next_ms_ = s.now_ms + kLogEveryMs;
  if (!s.live) return;
  if (!file_ || bytes_ > kSessionBytes) {
    close();
    if (!start_session()) return;
    session_summary_init(&summary_, session_);
  }
  {
    float v[kSignalCount];
    for (int i = 0; i < kSignalCount; ++i) v[i] = fresh(s.r[i]) ? s.r[i].value : NAN;
    session_summary_add(&summary_, wall_now, v);
  }
  char line[2048];
  size_t len = 0;
  add(line, sizeof(line), &len, "%lld", static_cast<long long>(wall_now));
  for (int i = 0; i < kSignalCount; ++i) {
    const Reading& r = s.r[i];
    if (fresh(r)) add(line, sizeof(line), &len, ",%.*f", signal_def(i).decimals, static_cast<double>(r.value));
    else add(line, sizeof(line), &len, ",");
  }
  add(line, sizeof(line), &len, "\n");
  if (fwrite(line, 1, len, file_) != len) {
    close();  // the disk is full: stop until the next session
    history_ = false;
    return;
  }
  fflush(file_);
  bytes_ += static_cast<long>(len);
}

void Journal::add_trip(const Trip& t) {
  if (!enabled()) return;
  char p[256];
  path(p, sizeof(p), "trips.csv");
  struct stat st;
  const bool fresh_file = stat(p, &st) != 0;
  FILE* f = fopen(p, "a");
  if (!f) return;
  if (fresh_file) fprintf(f, "utc_start,duration_s,distance_km,estimated,fuel_l,max_coolant,max_oil,min_voltage,regen\n");
  const uint32_t dur = static_cast<uint32_t>((t.last_ms - t.start_ms) / 1000u);
  fprintf(f, "%lld,%u,%.1f,%d,%.2f,%.0f,%.0f,%.2f,%d\n", static_cast<long long>(t.wall_start), static_cast<unsigned>(dur),
          t.distance_km, t.distance_estimated ? 1 : 0, t.fuel_l, static_cast<double>(t.max_coolant),
          static_cast<double>(t.max_oil), static_cast<double>(t.min_voltage < 999 ? t.min_voltage : 0),
          t.regen_seen ? 1 : 0);
  fclose(f);
}

int Journal::recent_trips(TripRow* out, int cap) const {
  if (!enabled() || cap <= 0) return 0;
  char p[256];
  path(p, sizeof(p), "trips.csv");
  FILE* f = fopen(p, "r");
  if (!f) return 0;
  /* Keeps the last `cap` rows in a ring, then reverses. */
  TripRow ring[16];
  if (cap > 16) cap = 16;
  int count = 0;
  char line[256];
  while (fgets(line, sizeof(line), f)) {
    TripRow r;
    long long w = 0;
    unsigned dur = 0;
    int est = 0, regen = 0;
    if (sscanf(line, "%lld,%u,%f,%d,%f,%f,%f,%f,%d", &w, &dur, &r.distance_km, &est, &r.fuel_l,
               &r.max_coolant, &r.max_oil, &r.min_voltage, &regen) != 9)
      continue;
    r.wall_start = w;
    r.duration_s = dur;
    r.estimated = est != 0;
    r.regen = regen != 0;
    ring[count % cap] = r;
    ++count;
  }
  fclose(f);
  const int n = count < cap ? count : cap;
  for (int i = 0; i < n; ++i) out[i] = ring[(count - 1 - i) % cap];
  return n;
}

void Journal::add_regen(const RegenEvent& e) {
  if (!enabled()) return;
  char p[256];
  path(p, sizeof(p), "regen.csv");
  struct stat st;
  const bool fresh_file = stat(p, &st) != 0;
  FILE* f = fopen(p, "a");
  if (!f) return;
  if (fresh_file) fprintf(f, "utc_start,duration_s,distance_km,max_temp,since_before_km,evidence,outcome\n");
  fprintf(f, "%lld,%u,%.1f,%.0f,%.0f,%d,%d\n", static_cast<long long>(e.wall_start), static_cast<unsigned>(e.duration_s),
          static_cast<double>(e.distance_km), static_cast<double>(e.max_temp), static_cast<double>(e.since_before_km),
          e.evidence, e.outcome);
  fclose(f);
}

int Journal::recent_regens(RegenEvent* out, int cap) const {
  if (!enabled() || cap <= 0) return 0;
  char p[256];
  path(p, sizeof(p), "regen.csv");
  FILE* f = fopen(p, "r");
  if (!f) return 0;
  RegenEvent ring[16];
  if (cap > 16) cap = 16;
  int count = 0;
  char line[256];
  while (fgets(line, sizeof(line), f)) {
    RegenEvent e;
    memset(&e, 0, sizeof(e));
    long long w = 0;
    unsigned dur = 0;
    int ev = 0, oc = 0;
    if (sscanf(line, "%lld,%u,%f,%f,%f,%d,%d", &w, &dur, &e.distance_km, &e.max_temp, &e.since_before_km, &ev, &oc) != 7)
      continue;
    e.wall_start = w;
    e.duration_s = dur;
    e.evidence = static_cast<uint8_t>(ev);
    e.outcome = static_cast<uint8_t>(oc);
    ring[count % cap] = e;
    ++count;
  }
  fclose(f);
  const int n = count < cap ? count : cap;
  for (int i = 0; i < n; ++i) out[i] = ring[(count - 1 - i) % cap];
  return n;
}

int Journal::recent_sessions(SessionSummary* out, int cap) const {
  if (!enabled() || cap <= 0) return 0;
  int n = 0;
  if (summary_.rows) out[n++] = summary_;
  char p[256];
  path(p, sizeof(p), "history/sessions.csv");
  FILE* f = fopen(p, "r");
  if (!f) return n;
  SessionSummary ring[20];
  const int room = cap - n < 20 ? cap - n : 20;
  int count = 0;
  char line[320];
  while (room > 0 && fgets(line, sizeof(line), f)) {
    SessionSummary m;
    session_summary_init(&m, 0);
    long long a = 0, b = 0;
    unsigned rows = 0;
    int hot = 0;
    if (sscanf(line, "%d,%lld,%lld,%u,%f,%f,%f,%f,%f,%f,%f,%f,%f,%d", &m.session, &a, &b, &rows, &m.odo_start, &m.odo_end,
               &m.max_coolant, &m.max_oil, &m.max_egt, &m.max_speed, &m.max_dpf_in, &m.min_voltage, &m.min_soc,
               &hot) != 14)
      continue;
    m.wall_start = a;
    m.wall_end = b;
    m.rows = rows;
    m.regen_hot = hot != 0;
    ring[count % room] = m;
    ++count;
  }
  fclose(f);
  const int k = count < room ? count : room;
  for (int i = 0; i < k; ++i) out[n++] = ring[(count - 1 - i) % room];
  return n;
}

int Journal::load_developer_mode() const {
  if (!enabled()) return kDevUnchosen;
  char p[256], line[16] = {};
  path(p, sizeof(p), "developer-mode.txt");
  FILE* f = fopen(p, "r");
  if (!f) return kDevUnchosen;
  const bool ok = fgets(line, sizeof(line), f) && fgetc(f) == EOF;
  fclose(f);
  return ok && !strcmp(line, "on\n") ? kDevOn : ok && !strcmp(line, "off\n") ? kDevOff : kDevUnchosen;
}

bool Journal::save_developer_mode(int mode) {
  if (!enabled() || (mode != kDevOn && mode != kDevOff)) return false;
  char p[256], tmp[256];
  path(p, sizeof(p), "developer-mode.txt");
  path(tmp, sizeof(tmp), "developer-mode.txt.new");
  FILE* f = fopen(tmp, "w");
  if (!f) return false;
  const bool wrote = fputs(mode == kDevOn ? "on\n" : "off\n", f) >= 0;
  const bool closed = fclose(f) == 0;
  return wrote && closed && rename(tmp, p) == 0;
}

bool Journal::load_service(Service* s) const {
  s->oil_done_km = -1;
  s->oil_done_wall = 0;
  s->brake_done_wall = 0;
  if (!enabled()) return false;
  char p[256];
  path(p, sizeof(p), "service.txt");
  FILE* f = fopen(p, "r");
  if (!f) return false;
  float km = -1;
  long long w = 0;
  const bool ok = fscanf(f, "oil %f %lld", &km, &w) == 2;
  long long b = 0;
  /* Added in 0.3.0; older files have the oil line only. */
  if (ok && fscanf(f, " brake %lld", &b) == 1 && wall_valid(b)) s->brake_done_wall = b;
  fclose(f);
  if (ok && km >= 0) {
    s->oil_done_km = km;
    s->oil_done_wall = w;
  }
  return ok;
}

bool Journal::save_service(const Service& s) {
  if (!enabled()) return false;
  char p[256], tmp[256];
  path(p, sizeof(p), "service.txt");
  path(tmp, sizeof(tmp), "service.txt.new");
  FILE* f = fopen(tmp, "w");
  if (!f) return false;
  fprintf(f, "oil %.0f %lld\nbrake %lld\n", static_cast<double>(s.oil_done_km), static_cast<long long>(s.oil_done_wall),
          static_cast<long long>(s.brake_done_wall));
  const bool ok = fclose(f) == 0;
  return ok && rename(tmp, p) == 0;
}

size_t summary_text(const Snapshot& s, const HealthReport& h, int dtc_count, bool dtc_read, char* out,
                    size_t cap) {
  size_t len = 0;
  out[0] = 0;
  /* The coverage first: "no findings" is only as good as what was checked. */
  add(out, cap, &len, "Health Studio: %s\nchecked %d of %d systems, %d partly, %d not checked\n",
      h.findings ? kLevelWord[h.overall] : "no findings", h.checked, h.considered, h.partial, h.unchecked);
  for (int k = 0; k < kSysCount; ++k) {
    const SystemHealth& sh = h.sys[k];
    if (sh.level >= kLvlInfo || sh.status == kStNotMonitored)
      add(out, cap, &len, "%s %s\n", kSystemWord[k], kStatusWord[sh.status < kStCount ? sh.status : 3]);
  }
  static const int kKey[] = {kCoolant, kOilTemp, kModuleVoltage, kBatteryCharge, kDpfSinceRegen, kAdblueLevel};
  for (size_t i = 0; i < sizeof(kKey) / sizeof(kKey[0]); ++i) {
    const Reading& r = s.r[kKey[i]];
    if (fresh(r)) add(out, cap, &len, "%s=%.*f\n", signal_def(kKey[i]).key, signal_def(kKey[i]).decimals,
                      static_cast<double>(r.value));
  }
  if (dtc_read) add(out, cap, &len, "faults=%d\n", dtc_count);
  add(out, cap, &len, "live=%d stale=%d", s.live, s.stale);
  return len;
}

bool Journal::write_report(const Snapshot& s, const HealthReport& h, const Dtc* dtcs, int dtc_count,
                           bool dtc_read, const Trip& trip, char* text, size_t cap, int64_t wall_now,
                           const ReportContext* ctx) {
  summary_text(s, h, dtc_count, dtc_read, text, cap);
  if (!enabled()) return false;
  char p[256], tmp[256];
  path(p, sizeof(p), "report.md");
  path(tmp, sizeof(tmp), "report.md.new");
  FILE* f = fopen(tmp, "w");
  if (!f) return false;
  char when[32];
  format_wall(wall_now, when, sizeof(when));
  fprintf(f, "# Health Studio report\n\nCreated %s UTC on the head unit. Read only; not a diagnosis.\n\n", when);
  fprintf(f, "Overall: **%s**. Checked %d of %d systems; %d partly checked, %d not checked. "
             "Values: %d live, %d stale, %d unavailable, %d not supported.\n\n",
          h.findings ? kLevelWord[h.overall] : "no findings", h.checked, h.considered, h.partial, h.unchecked, s.live,
          s.stale, s.unavailable, s.unsupported);
  fprintf(f, "\"No findings\" covers only what was checked: a system marked partly checked, no data, stale or "
             "not monitored has not been checked in full.\n\n");
  if (ctx && ctx->caps) {
    const Profile& pr = profile_get(ctx->caps->profile);
    fprintf(f, "## Vehicle profile\n\n`%s` (%s, %s, %s, %s). %s\n\n", pr.id, pr.chassis, pr.engine, pr.fuel,
            pr.head_unit, pr.evidence_note);
    if (ctx->caps->unit_count) {
      fprintf(f, "| Control unit | Address | Fitted | Evidence |\n| --- | --- | --- | --- |\n");
      for (int u = 0; u < ctx->caps->unit_count; ++u) {
        const ProfileUnit& pu = pr.units[u];
        char addr[8];
        if (pu.address) snprintf(addr, sizeof(addr), "%02X", pu.address);
        else snprintf(addr, sizeof(addr), "unknown");
        const uint8_t pres = ctx->caps->unit_presence[u];
        fprintf(f, "| %s | %s | %s | %s |\n", pu.name, addr,
                pres == kPresFitted ? "yes" : pres == kPresAbsent ? "no" : "unknown",
                kEvidenceWord[ctx->caps->unit_evidence[u] < kEvCount ? ctx->caps->unit_evidence[u] : 0]);
      }
      fprintf(f, "\n");
    }
  }
  fprintf(f, "## Systems\n\n| System | Status | Key values live | Fitted (evidence) |\n| --- | --- | --- | --- |\n");
  for (int k = 0; k < kSysCount; ++k) {
    const SystemHealth& sh = h.sys[k];
    fprintf(f, "| %s | %s | %d of %d | %s (%s) |\n", kSystemWord[k], kStatusWord[sh.status < kStCount ? sh.status : 3],
            sh.key_live, sh.key_total,
            sh.presence == kPresFitted ? "yes" : sh.presence == kPresAbsent ? "no" : "unknown",
            kEvidenceWord[sh.evidence < kEvCount ? sh.evidence : 0]);
  }
  if (ctx && ctx->charge && ctx->charge->state) {
    static const char* const kCharge[] = {"unknown", "charging", "holding (energy management)", "discharging", "resting"};
    fprintf(f, "\nBattery: %s, %s.\n", kCharge[ctx->charge->state < 5 ? ctx->charge->state : 0],
            ctx->charge->measured ? "from the battery sensor's current" : "estimated from the voltage");
  }
  fprintf(f, "\n## Values\n\n| Value | Reading | Source | Quality | Session min / mean / max |\n| --- | --- | --- | --- | --- |\n");
  for (int i = 0; i < kSignalCount; ++i) {
    const Reading& r = s.r[i];
    if (signal_is_custom(i) && !r.time_ms) continue;
    const SignalDef& d = signal_def(i);
    if (has_value(r))
      fprintf(f, "| %s | %.*f | %s | %s | %.*f / %.*f / %.*f |\n", d.key, d.decimals, static_cast<double>(r.value),
              kSourceWord[r.source < kSrcCount ? r.source : 0], kQualityWord[r.quality], d.decimals,
              static_cast<double>(r.min), d.decimals, static_cast<double>(r.mean), d.decimals,
              static_cast<double>(r.max));
    else
      fprintf(f, "| %s | - | %s | %s | - |\n", d.key, kSourceWord[r.source < kSrcCount ? r.source : 0],
              kQualityWord[r.quality]);
  }
  fprintf(f, "\n## Fault memory\n\n");
  if (!dtc_read) {
    fprintf(f, "Not read in this session.\n");
  } else if (!dtc_count) {
    fprintf(f, "No entries in the control units that answered.\n");
  } else {
    fprintf(f, "| Unit | Code | Kind | Status byte |\n| --- | --- | --- | --- |\n");
    for (int i = 0; i < dtc_count; ++i) {
      char code[8];
      if (dtcs[i].kind == kDtcUnit) dtc_unit_text(dtcs[i].code, code);
      else dtc_obd_text(static_cast<uint16_t>(dtcs[i].code), code);
      const char* unit = ecu_name(dtcs[i].ecu);
      fprintf(f, "| %02X %s | %s | %s | %02X |\n", dtcs[i].ecu, unit ? unit : "", code,
              dtcs[i].kind == kDtcObdStored ? "OBD stored" : dtcs[i].kind == kDtcObdPending ? "OBD pending" : "unit",
              dtcs[i].status);
    }
  }
  if (ctx && ctx->regen_count > 0) {
    fprintf(f, "\n## Particulate filter regenerations\n\n| Start (UTC) | Duration | Distance | Max. temperature | "
               "Counter before | Evidence | Outcome |\n| --- | --- | --- | --- | --- | --- | --- |\n");
    for (int i = 0; i < ctx->regen_count; ++i) {
      const RegenEvent& e = ctx->regens[i];
      char w[32];
      format_wall(e.wall_start, w, sizeof(w));
      fprintf(f, "| %s | %u min | %.1f km | %.0f °C | %.0f km | %s | %s |\n", w, static_cast<unsigned>(e.duration_s / 60u),
              static_cast<double>(e.distance_km), static_cast<double>(e.max_temp), static_cast<double>(e.since_before_km),
              kRegenEvidenceWord[e.evidence < 3 ? e.evidence : 0], kRegenOutcomeWord[e.outcome < 4 ? e.outcome : 0]);
    }
  }
  if (ctx && ctx->session_count > 0) {
    fprintf(f, "\n## Sessions\n\n| # | Start (UTC) | Minutes | Distance | Max. coolant | Max. oil | Min. voltage | Hot filter |\n"
               "| --- | --- | --- | --- | --- | --- | --- | --- |\n");
    for (int i = 0; i < ctx->session_count; ++i) {
      const SessionSummary& m = ctx->sessions[i];
      char w[32];
      format_wall(m.wall_start, w, sizeof(w));
      fprintf(f, "| %d | %s | %lld | %.0f km | %.0f | %.0f | %.2f | %s |\n", m.session, w,
              static_cast<long long>((m.wall_end - m.wall_start) / 60), static_cast<double>(m.odo_end >= 0 && m.odo_start >= 0 ? m.odo_end - m.odo_start : 0),
              static_cast<double>(m.max_coolant), static_cast<double>(m.max_oil),
              static_cast<double>(m.min_voltage < 999 ? m.min_voltage : 0), m.regen_hot ? "yes" : "no");
    }
  }
  if (trip.active) {
    fprintf(f, "\n## Current trip\n\n%.1f km%s, %u min.\n", trip.distance_km, trip.distance_estimated ? " (estimated)" : "",
            static_cast<unsigned>((trip.last_ms - trip.start_ms) / 60000u));
  }
  fprintf(f, "\nHealth Studio is not a BMW product. Thresholds are generic guidance (docs/data-catalog.md).\n");
  const bool ok = fclose(f) == 0;
  return ok && rename(tmp, p) == 0;
}

}  // namespace hs
