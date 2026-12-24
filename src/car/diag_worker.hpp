// SPDX-License-Identifier: MPL-2.0
/* The engine computer and other control units through NBT Manager's
 * diagnostics (capability `diag`, bridge 1.26 for a module), on a thread of
 * its own because each request blocks.
 *
 * Read only, by construction: the only requests built here are 22 (read an
 * identifier), 01 (OBD current data), 03/07 (OBD codes) and 19 02 (fault
 * memory); the signed package grants nothing more (`read`, `codes`), so even
 * a bug could not clear, code or actuate anything.
 *
 * Bus etiquette (docs/architecture.md): a few requests a second at most and
 * fewer while the car moves; fault memory only while parked; backing off
 * when another tester holds the gateway, when nothing answers, or when the
 * manager says busy. Safety and the car's own functions come before the
 * refresh rate. */
#ifndef HS_CAR_DIAG_WORKER_HPP
#define HS_CAR_DIAG_WORKER_HPP

#include <pthread.h>
#include <stdint.h>

#include "core/defs.hpp"
#include "core/dtc.hpp"
#include "core/obd.hpp"
#include "nbt/app/diag.hpp"

namespace hs {

class Store;

enum DiagState {
  kDiagOff,        // not asked for (settings) or not started
  kDiagNoChannel,  // NBT Manager did not grant diagnostics (or too old)
  kDiagSearching,  // asking the engine computer what it has
  kDiagRunning,    // reading
  kDiagNoRoute,    // no gateway or tunnel reached the engine computer: retrying slowly
  kDiagBusy,       // another tester holds the gateway: waiting
  kDiagNoAnswer,   // the engine computer did not answer: retrying slowly (ignition off?)
};

enum FaultState { kFaultsNotRead, kFaultsReading, kFaultsDone, kFaultsRefused };

static const int kMaxFaults = 48;

struct DiagStatus {
  int state;            // DiagState
  int via;              // nbt::app::Diag::Via of the last answer
  bool standard_uds;    // the standard values through 22 F4xx (else mode 01)
  int pids;             // supported pids among ours
  int definitions;      // definitions in use (built-in and files)
  bool dde_known;       // a diesel computer recognised by its index
  uint8_t dde_index[3];
  uint32_t requests, errors;
  float rate_hz;        // answers a second, recently
  int fault_state;      // FaultState
  int fault_progress;   // percent of the units asked
  int fault_count;
  int units_answered;
  uint32_t answered_mask;  // bit i: kFaultUnits[i] answered its fault memory read
  bool engine_index_read;  // 22 F150 answered
};

class DiagWorker {
 public:
  /* The control units asked for fault memory; must equal the package's
   * `bridge-diag` list (release/package.args; tests/test_package.py checks). */
  static const uint8_t kFaultUnits[];
  static const int kFaultUnitCount;

  DiagWorker();
  ~DiagWorker();
  /* `max_rate`: requests a second at most (parked; half of it while moving).
   * False when diagnostics are not granted. */
  bool start(Store* store, const DefinitionSet& defs, int max_rate);
  void stop();
  /* The car's state as the screens know it; the worker adapts to it. */
  void set_drive(bool parked, bool moving);
  /* Reads the fault memory once (only parked: otherwise refused). */
  bool request_faults();
  DiagStatus status() const;
  /* A copy of the last fault memory read; returns the count. */
  int faults(Dtc* out, int cap) const;

 private:
  DiagWorker(const DiagWorker&);
  DiagWorker& operator=(const DiagWorker&);
  static void* main(void* self);
  void run();
  bool discover();
  bool read_pid(uint8_t pid);
  void read_definition(int index);
  void read_faults();
  bool pause(uint32_t ms);  // false when stopping
  void note(nbt::app::Diag::Status st);
  bool throttle();

  nbt::app::Diag diag_;
  Store* store_;
  DefinitionSet defs_;
  bool def_dead_[DefinitionSet::kMax];
  PidSet supported_;
  ObdContext ctx_;
  pthread_t thread_;
  bool started_;
  mutable pthread_mutex_t mu_;
  volatile bool stop_;
  bool parked_, moving_;
  bool faults_wanted_;
  int max_rate_;
  uint64_t last_request_ms_;
  int consecutive_timeouts_;
  int last_status_;  // nbt::app::Diag::Status of the last request
  DiagStatus status_;
  Dtc faults_[kMaxFaults];
  uint32_t window_answers_;
  uint64_t window_start_ms_;
};

}  // namespace hs

#endif
