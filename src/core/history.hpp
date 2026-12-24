// SPDX-License-Identifier: MPL-2.0
/* Reading history files back: a session's summary (the History page on the
 * car, the report) and a replay of a recorded session as a data source on
 * the desktop (bug reports and demonstrations without a car).
 *
 * The format is the journal's (journal.hpp): a comment line, a header with
 * `utc` and each value's key, then one row every 5 s with empty fields for
 * values that were not live. Columns are matched by key, so files written by
 * an older or newer version replay as far as their keys are known. */
#ifndef HS_CORE_HISTORY_HPP
#define HS_CORE_HISTORY_HPP

#include <stddef.h>
#include <stdint.h>

#include "core/signals.hpp"

namespace hs {

class Store;

struct SessionSummary {
  int session;          // the file's number
  int64_t wall_start, wall_end;
  uint32_t rows;
  float odo_start, odo_end;   // < 0 unknown
  float max_coolant, max_oil, max_egt, max_speed, max_dpf_in;  // -999 none
  float min_voltage;    // 999 none
  float min_soc;        // battery charge, 999 none
  bool regen_hot;       // the filter inlet (or exhaust) at 500 degC or more
};

void session_summary_init(SessionSummary* s, int session);
/* Adds one row's values (NaN: not live). */
void session_summary_add(SessionSummary* s, int64_t wall, const float* values);

class HistoryReader {
 public:
  HistoryReader();
  ~HistoryReader();
  /* Takes a copy of a history file's text (at most 4 MiB). False when it
   * has no header with known keys. */
  bool parse(const char* text, size_t size);
  /* The next row: its time and every signal's value (NaN: empty). */
  bool next(int64_t* wall, float* values);
  void rewind() { pos_ = body_; }
  int mapped() const { return mapped_; }
  uint32_t rows() const { return rows_; }

 private:
  HistoryReader(const HistoryReader&);
  HistoryReader& operator=(const HistoryReader&);
  char* text_;
  size_t size_, body_, pos_;
  int16_t column_[kSignalCount + 8];  // column (after utc) -> signal, -1 unknown
  int columns_, mapped_;
  uint32_t rows_;
};

/* Writes a replayed row into `store` as kSrcReplay, stamped `now_ms`. */
int replay_apply(const float* values, Store* store, uint64_t now_ms);

}  // namespace hs

#endif
