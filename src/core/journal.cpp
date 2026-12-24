// SPDX-License-Identifier: MPL-2.0
#include "core/journal.hpp"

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
                                            "Chassis",     "Climate",   "Vehicle"};
const char* const kQualityWord[] = {"unavailable", "not supported", "live", "estimated", "stale", "simulated"};
const char* const kSourceWord[kSrcCount] = {"-",       "derived", "iDrive CDS", "OBD 01",
                                            "UDS F4xx", "UDS DDE", "definition", "demo"};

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

Journal::Journal() : history_(false), file_(NULL), bytes_(0), session_(0), next_ms_(0) { dir_[0] = 0; }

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
  if (file_) fclose(file_);
  file_ = NULL;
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

bool Journal::load_service(Service* s) const {
  s->oil_done_km = -1;
  s->oil_done_wall = 0;
  if (!enabled()) return false;
  char p[256];
  path(p, sizeof(p), "service.txt");
  FILE* f = fopen(p, "r");
  if (!f) return false;
  float km = -1;
  long long w = 0;
  const bool ok = fscanf(f, "oil %f %lld", &km, &w) == 2;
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
  fprintf(f, "oil %.0f %lld\n", static_cast<double>(s.oil_done_km), static_cast<long long>(s.oil_done_wall));
  const bool ok = fclose(f) == 0;
  return ok && rename(tmp, p) == 0;
}

size_t summary_text(const Snapshot& s, const HealthReport& h, int dtc_count, bool dtc_read, char* out,
                    size_t cap) {
  size_t len = 0;
  out[0] = 0;
  add(out, cap, &len, "Health Studio: %s\n", kLevelWord[h.overall]);
  for (int k = 0; k < kSysCount; ++k) {
    if (h.sys[k].level >= kLvlInfo) add(out, cap, &len, "%s %s\n", kSystemWord[k], kLevelWord[h.sys[k].level]);
  }
  static const int kKey[] = {kCoolant, kOilTemp, kModuleVoltage, kBatteryCharge, kDpfSinceRegen};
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
                           bool dtc_read, const Trip& trip, char* text, size_t cap, int64_t wall_now) {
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
  fprintf(f, "Overall: **%s**. Values: %d live, %d stale, %d unavailable, %d not supported.\n\n",
          kLevelWord[h.overall], s.live, s.stale, s.unavailable, s.unsupported);
  fprintf(f, "## Systems\n\n| System | Status | Live values |\n| --- | --- | --- |\n");
  for (int k = 0; k < kSysCount; ++k)
    fprintf(f, "| %s | %s | %d of %d |\n", kSystemWord[k], kLevelWord[h.sys[k].level], h.sys[k].live, h.sys[k].total);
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
  if (trip.active) {
    fprintf(f, "\n## Current trip\n\n%.1f km%s, %u min.\n", trip.distance_km, trip.distance_estimated ? " (estimated)" : "",
            static_cast<unsigned>((trip.last_ms - trip.start_ms) / 60000u));
  }
  fprintf(f, "\nHealth Studio is not a BMW product. Thresholds are generic guidance (docs/data-catalog.md).\n");
  const bool ok = fclose(f) == 0;
  return ok && rename(tmp, p) == 0;
}

}  // namespace hs
