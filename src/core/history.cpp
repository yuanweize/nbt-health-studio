// SPDX-License-Identifier: MPL-2.0
#include "core/history.hpp"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "core/store.hpp"

namespace hs {

void session_summary_init(SessionSummary* s, int session) {
  memset(s, 0, sizeof(*s));
  s->session = session;
  s->odo_start = s->odo_end = -1;
  s->max_coolant = s->max_oil = s->max_egt = s->max_speed = s->max_dpf_in = -999;
  s->min_voltage = s->min_soc = 999;
}

void session_summary_add(SessionSummary* s, int64_t wall, const float* v) {
  if (!s->rows || (wall > 0 && (s->wall_start <= 0 || wall < s->wall_start))) s->wall_start = wall;
  if (wall > s->wall_end) s->wall_end = wall;
  ++s->rows;
  if (v[kOdometer] == v[kOdometer]) {
    if (s->odo_start < 0) s->odo_start = v[kOdometer];
    s->odo_end = v[kOdometer];
  }
  struct Max {
    float* at;
    int sig;
  };
  const Max maxes[] = {{&s->max_coolant, kCoolant}, {&s->max_oil, kOilTemp},     {&s->max_egt, kEgt},
                       {&s->max_speed, kSpeed},     {&s->max_dpf_in, kDpfInTemp}};
  for (size_t i = 0; i < sizeof(maxes) / sizeof(maxes[0]); ++i) {
    const float x = v[maxes[i].sig];
    if (x == x && x > *maxes[i].at) *maxes[i].at = x;
  }
  const float volt = v[kModuleVoltage] == v[kModuleVoltage] ? v[kModuleVoltage] : v[kBatteryVoltage];
  if (volt == volt && volt < s->min_voltage) s->min_voltage = volt;
  if (v[kBatteryCharge] == v[kBatteryCharge] && v[kBatteryCharge] < s->min_soc) s->min_soc = v[kBatteryCharge];
  const float hot = v[kDpfInTemp] == v[kDpfInTemp] ? v[kDpfInTemp] : v[kEgt];
  if (hot == hot && hot >= 500.0f) s->regen_hot = true;
}

HistoryReader::HistoryReader() : text_(NULL), size_(0), body_(0), pos_(0), columns_(0), mapped_(0), rows_(0) {
  for (size_t i = 0; i < sizeof(column_) / sizeof(column_[0]); ++i) column_[i] = -1;
}

HistoryReader::~HistoryReader() { free(text_); }

bool HistoryReader::parse(const char* text, size_t size) {
  free(text_);
  text_ = NULL;
  columns_ = mapped_ = 0;
  rows_ = 0;
  if (!text || !size || size > 4u * 1024u * 1024u) return false;
  text_ = static_cast<char*>(malloc(size + 1));
  if (!text_) return false;
  memcpy(text_, text, size);
  text_[size] = 0;
  size_ = size;
  /* The header: the first line that starts with "utc". */
  size_t p = 0;
  while (p < size_) {
    const char* line = text_ + p;
    const char* end = strchr(line, '\n');
    const size_t len = end ? static_cast<size_t>(end - line) : strlen(line);
    if (len >= 3 && !strncmp(line, "utc", 3)) {
      char key[32];
      size_t k = 0;
      int col = -1;  // -1: utc itself
      for (size_t i = 3; i <= len; ++i) {
        const char c = i < len ? line[i] : ',';
        if (c == ',' || c == '\r') {
          if (col >= 0 && col < static_cast<int>(sizeof(column_) / sizeof(column_[0]))) {
            key[k] = 0;
            const int sig = signal_by_key(key);
            column_[col] = static_cast<int16_t>(sig);
            if (sig >= 0) ++mapped_;
            columns_ = col + 1;
          }
          ++col;
          k = 0;
        } else if (k + 1 < sizeof(key)) {
          key[k++] = c;
        }
      }
      body_ = pos_ = p + len + (end ? 1 : 0);
      break;
    }
    p += len + (end ? 1 : 0);
  }
  if (!mapped_) return false;
  float v[kSignalCount];
  int64_t w;
  while (next(&w, v)) ++rows_;
  rewind();
  return true;
}

bool HistoryReader::next(int64_t* wall, float* values) {
  while (text_ && pos_ < size_) {
    char* line = text_ + pos_;
    char* end = strchr(line, '\n');
    const size_t len = end ? static_cast<size_t>(end - line) : strlen(line);
    pos_ += len + (end ? 1 : 0);
    if (!len || line[0] == '#' || line[0] < '0' || line[0] > '9') continue;
    for (int i = 0; i < kSignalCount; ++i) values[i] = NAN;
    *wall = strtoll(line, NULL, 10);
    const char* q = static_cast<const char*>(memchr(line, ',', len));
    int col = 0;
    while (q && q < line + len) {
      ++q;  // past the comma
      const char* next = static_cast<const char*>(memchr(q, ',', static_cast<size_t>(line + len - q)));
      const char* stop = next ? next : line + len;
      if (stop > q && col < columns_ && column_[col] >= 0) {
        char num[32];
        size_t n = static_cast<size_t>(stop - q) < sizeof(num) - 1 ? static_cast<size_t>(stop - q) : sizeof(num) - 1;
        memcpy(num, q, n);
        num[n] = 0;
        char* e = NULL;
        const float x = strtof(num, &e);
        if (e != num) values[column_[col]] = x;
      }
      ++col;
      q = next;
    }
    return true;
  }
  return false;
}

int replay_apply(const float* values, Store* store, uint64_t now_ms) {
  int n = 0;
  for (int i = 0; i < kSignalCount; ++i) {
    if (values[i] == values[i]) {
      store->set(i, values[i], kSrcReplay, now_ms);
      ++n;
    }
  }
  return n;
}

}  // namespace hs
