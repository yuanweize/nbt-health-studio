// SPDX-License-Identifier: MPL-2.0
#include "car/diag_worker.hpp"

#include <string.h>
#include <unistd.h>

#include "core/signals.hpp"
#include "core/store.hpp"
#include "nbt/app/clock.hpp"
#include "nbt/app/log.hpp"

namespace hs {

namespace {

const uint8_t kEngine = 0x12;
const uint8_t kNrcOutOfRange = 0x31;
const uint8_t kNrcNotSupported = 0x11;
const uint8_t kNrcSubNotSupported = 0x12;

/* Diesel computers by their diagnostic index (22 F150), as listed in
 * nf-gauges src/defs.cpp (MPL-2.0); the built-in DDE identifiers are asked
 * only from these. */
const uint32_t kDdeIndex[] = {0x0F10A0, 0x0F1740, 0x0F17B0, 0x0F17B4, 0x0F17B8, 0x0F17BC, 0x0F18A0,
                              0x0F1920, 0x0F1EF0, 0x0F1F70, 0x0F1F80, 0x0F1F90, 0x0F1FA0, 0x0F1FE8,
                              0x0F1FF0, 0x0F1FF4, 0x0F1FF8, 0x0F2670, 0x0F2674, 0x0F2678, 0x0F267C};

}  // namespace

const uint8_t DiagWorker::kFaultUnits[] = {0x12, 0x18, 0x19, 0x29, 0x40, 0x60, 0x78};
const int DiagWorker::kFaultUnitCount = sizeof(kFaultUnits) / sizeof(kFaultUnits[0]);

DiagWorker::DiagWorker()
    : store_(NULL), started_(false), stop_(false), parked_(false), moving_(false), faults_wanted_(false),
      max_rate_(4), last_request_ms_(0), consecutive_timeouts_(0), last_status_(0), window_answers_(0), window_start_ms_(0) {
  pthread_mutex_init(&mu_, NULL);
  memset(&status_, 0, sizeof(status_));
  memset(def_dead_, 0, sizeof(def_dead_));
  memset(faults_, 0, sizeof(faults_));
  defs_clear(&defs_);
  supported_.clear();
  ctx_.baro_kpa = 0;
  ctx_.reference_torque = 0;
}

DiagWorker::~DiagWorker() {
  stop();
  pthread_mutex_destroy(&mu_);
}

bool DiagWorker::start(Store* store, const DefinitionSet& defs, int max_rate) {
  if (started_) return true;
  store_ = store;
  defs_ = defs;
  max_rate_ = max_rate < 1 ? 1 : max_rate > 8 ? 8 : max_rate;
  if (!diag_.init()) {
    status_.state = kDiagNoChannel;
    return false;
  }
  stop_ = false;
  status_.state = kDiagSearching;
  pthread_attr_t attr;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, 64 * 1024);
  started_ = pthread_create(&thread_, &attr, &DiagWorker::main, this) == 0;
  pthread_attr_destroy(&attr);
  if (!started_) status_.state = kDiagOff;
  return started_;
}

void DiagWorker::stop() {
  if (!started_) return;
  stop_ = true;
  diag_.cancel();
  pthread_join(thread_, NULL);
  started_ = false;
}

void DiagWorker::set_drive(bool parked, bool moving) {
  pthread_mutex_lock(&mu_);
  parked_ = parked;
  moving_ = moving;
  pthread_mutex_unlock(&mu_);
}

bool DiagWorker::request_faults() {
  pthread_mutex_lock(&mu_);
  const bool ok = started_ && parked_ && status_.fault_state != kFaultsReading;
  if (ok) {
    faults_wanted_ = true;
    status_.fault_state = kFaultsReading;
    status_.fault_progress = 0;
  }
  pthread_mutex_unlock(&mu_);
  return ok;
}

DiagStatus DiagWorker::status() const {
  pthread_mutex_lock(&mu_);
  DiagStatus s = status_;
  pthread_mutex_unlock(&mu_);
  return s;
}

int DiagWorker::faults(Dtc* out, int cap) const {
  pthread_mutex_lock(&mu_);
  int n = status_.fault_count < cap ? status_.fault_count : cap;
  memcpy(out, faults_, sizeof(Dtc) * static_cast<size_t>(n));
  pthread_mutex_unlock(&mu_);
  return n;
}

void* DiagWorker::main(void* self) {
  static_cast<DiagWorker*>(self)->run();
  return NULL;
}

bool DiagWorker::pause(uint32_t ms) {
  for (uint32_t waited = 0; waited < ms && !stop_; waited += 100) usleep(100 * 1000);
  return !stop_;
}

/* Spaces requests: at most max_rate a second parked, half that moving. */
bool DiagWorker::throttle() {
  pthread_mutex_lock(&mu_);
  const int rate = moving_ || !parked_ ? (max_rate_ + 1) / 2 : max_rate_;
  pthread_mutex_unlock(&mu_);
  const uint64_t gap = 1000u / static_cast<unsigned>(rate);
  const uint64_t now = nbt::app::monotonic_ms();
  if (last_request_ms_ && now < last_request_ms_ + gap) {
    if (!pause(static_cast<uint32_t>(last_request_ms_ + gap - now))) return false;
  }
  last_request_ms_ = nbt::app::monotonic_ms();
  return !stop_;
}

void DiagWorker::note(nbt::app::Diag::Status st) {
  pthread_mutex_lock(&mu_);
  ++status_.requests;
  if (st != nbt::app::Diag::kOk) ++status_.errors;
  status_.via = diag_.last_via();
  if (st == nbt::app::Diag::kOk) {
    const uint64_t now = nbt::app::monotonic_ms();
    if (!window_start_ms_) window_start_ms_ = now;
    ++window_answers_;
    if (now - window_start_ms_ >= 5000) {
      status_.rate_hz = window_answers_ * 1000.0f / static_cast<float>(now - window_start_ms_);
      window_answers_ = 0;
      window_start_ms_ = now;
    }
  }
  pthread_mutex_unlock(&mu_);
  consecutive_timeouts_ = st == nbt::app::Diag::kTimeout ? consecutive_timeouts_ + 1 : 0;
  last_status_ = st;
}

bool DiagWorker::discover() {
  typedef nbt::app::Diag D;
  supported_.clear();
  uint8_t data[64];
  size_t n = 0;
  uint8_t nrc = 0;

  /* The engine computer's diagnostic index: which DDE it is. */
  if (!throttle()) return false;
  D::Status st = diag_.read(kEngine, 0xF150, data, sizeof(data), &n, &nrc);
  note(st);
  if (st == D::kNoRoute || st == D::kBusy || st == D::kNoChannel) {
    pthread_mutex_lock(&mu_);
    status_.state = st == D::kNoRoute ? kDiagNoRoute : st == D::kBusy ? kDiagBusy : kDiagNoChannel;
    pthread_mutex_unlock(&mu_);
    return false;
  }
  bool dde = false;
  if (st == D::kOk && n >= 3) {
    const uint32_t idx = static_cast<uint32_t>(data[0]) << 16 | static_cast<uint32_t>(data[1]) << 8 | data[2];
    for (size_t i = 0; i < sizeof(kDdeIndex) / sizeof(kDdeIndex[0]); ++i) dde = dde || kDdeIndex[i] == idx;
    pthread_mutex_lock(&mu_);
    memcpy(status_.dde_index, data, 3);
    status_.dde_known = dde;
    status_.engine_index_read = true;
    pthread_mutex_unlock(&mu_);
    nbt::app::log_info("diag: engine computer index %02x%02x%02x%s", data[0], data[1], data[2],
                       dde ? " (a known diesel computer)" : "");
  }

  /* The support bitmaps: 22 F400, F420 ... first; OBD mode 01 if not. */
  bool uds = true;
  for (uint8_t base = 0;; base = static_cast<uint8_t>(base + 0x20)) {
    if (!throttle()) return false;
    n = 0;
    nrc = 0;
    bool more = false;
    if (uds) {
      st = diag_.read(kEngine, static_cast<uint16_t>(0xF400 | base), data, sizeof(data), &n, &nrc);
      note(st);
      if (st == D::kOk && n >= 4) {
        more = obd_parse_support(base, data, n, &supported_);
      } else if (base == 0) {
        uds = false;  // try mode 01 from the start
        base = static_cast<uint8_t>(0 - 0x20);
        continue;
      }
    } else {
      const uint8_t req[2] = {0x01, base};
      uint8_t answer[64];
      st = diag_.request(kEngine, req, sizeof(req), answer, sizeof(answer), &n);
      note(st);
      if (st == D::kOk && n >= 6 && answer[0] == 0x41 && answer[1] == base)
        more = obd_parse_support(base, answer + 2, n - 2, &supported_);
    }
    if (st == D::kTimeout && base == 0) {
      pthread_mutex_lock(&mu_);
      status_.state = kDiagNoAnswer;
      pthread_mutex_unlock(&mu_);
      return false;
    }
    if (!more || base >= 0xE0) break;
  }

  /* What we wanted and the car does not have. */
  size_t count = 0;
  const PidInfo* wanted = obd_wanted(&count);
  int ours = 0;
  for (size_t i = 0; i < count; ++i) {
    if (supported_.has(wanted[i].pid)) {
      ++ours;
      continue;
    }
    int sigs[4];
    const int k = obd_signals(wanted[i].pid, sigs);
    for (int j = 0; j < k; ++j) store_->unsupported(sigs[j], uds ? kSrcUdsStandard : kSrcObdMode01);
  }
  /* Built-in DDE identifiers only on a recognised diesel computer. */
  int defs = 0;
  for (int i = 0; i < defs_.count; ++i) {
    def_dead_[i] = defs_.defs[i].built_in && defs_.defs[i].ecu == kEngine && !dde;
    if (!def_dead_[i]) ++defs;
  }
  pthread_mutex_lock(&mu_);
  status_.standard_uds = uds;
  status_.pids = ours;
  status_.definitions = defs;
  status_.state = ours || defs ? kDiagRunning : kDiagNoAnswer;
  pthread_mutex_unlock(&mu_);
  nbt::app::log_info("diag: %d of our values through %s, %d definitions", ours, uds ? "22 F4xx" : "OBD mode 01",
                     defs);
  if (supported_.has(0x63)) read_pid(0x63);  // the reference torque, once
  if (supported_.has(0x33)) read_pid(0x33);  // the outside air pressure, early
  return ours || defs;
}

bool DiagWorker::read_pid(uint8_t pid) {
  typedef nbt::app::Diag D;
  if (!throttle()) return false;
  uint8_t data[64];
  size_t n = 0;
  uint8_t nrc = 0;
  D::Status st;
  const uint64_t now = nbt::app::monotonic_ms();
  if (status_.standard_uds) {
    st = diag_.read(kEngine, static_cast<uint16_t>(0xF400 | pid), data, sizeof(data), &n, &nrc);
    note(st);
    if (st == D::kOk && n) {
      obd_decode(pid, data, n, &ctx_, store_, kSrcUdsStandard, now);
    } else if (st == D::kOk && (nrc == kNrcOutOfRange || nrc == kNrcNotSupported)) {
      supported_.bits[pid >> 3] &= static_cast<uint8_t>(~(0x80 >> (pid & 7)));
      int sigs[4];
      const int k = obd_signals(pid, sigs);
      for (int j = 0; j < k; ++j) store_->unsupported(sigs[j], kSrcUdsStandard);
    }
  } else {
    const uint8_t req[2] = {0x01, pid};
    st = diag_.request(kEngine, req, sizeof(req), data, sizeof(data), &n);
    note(st);
    if (st == D::kOk && n > 2 && data[0] == 0x41 && data[1] == pid)
      obd_decode(pid, data + 2, n - 2, &ctx_, store_, kSrcObdMode01, now);
  }
  return st == D::kOk;
}

void DiagWorker::read_definition(int i) {
  typedef nbt::app::Diag D;
  const Definition& d = defs_.defs[i];
  if (!throttle()) return;
  uint8_t data[128];
  size_t n = 0;
  uint8_t nrc = 0;
  const D::Status st = diag_.read(d.ecu, d.did, data, sizeof(data), &n, &nrc);
  note(st);
  const uint64_t now = nbt::app::monotonic_ms();
  if (st == D::kOk && n) {
    float v = 0;
    if (defs_value(d, data, n, &v)) {
      if (d.minus_baro) v -= ctx_.baro_kpa > 0 ? ctx_.baro_kpa : 101.3f;
      store_->set(d.signal, v, d.built_in ? kSrcUdsBuiltIn : kSrcDefinition, now);
    }
  } else if (st == D::kOk && (nrc == kNrcOutOfRange || nrc == kNrcNotSupported || nrc == kNrcSubNotSupported)) {
    def_dead_[i] = true;  // this car has no such identifier: never asked again
    store_->unsupported(d.signal, d.built_in ? kSrcUdsBuiltIn : kSrcDefinition);
    nbt::app::log_info("diag: %02x %04x not on this car (nrc %02x): left out", d.ecu, d.did, nrc);
  } else if (st == D::kNoRoute || st == D::kTimeout) {
    if (d.ecu != kEngine) def_dead_[i] = true;  // that unit is not reachable now
  }
}

void DiagWorker::read_faults() {
  typedef nbt::app::Diag D;
  Dtc found[kMaxFaults];
  int count = 0, answered = 0;
  uint32_t mask = 0;
  for (int u = 0; u < kFaultUnitCount && !stop_; ++u) {
    pthread_mutex_lock(&mu_);
    const bool still_parked = parked_;
    status_.fault_progress = u * 100 / kFaultUnitCount;
    pthread_mutex_unlock(&mu_);
    if (!still_parked) {
      pthread_mutex_lock(&mu_);
      status_.fault_state = kFaultsRefused;
      pthread_mutex_unlock(&mu_);
      return;
    }
    const uint8_t ecu = kFaultUnits[u];
    if (ecu == kEngine) {
      /* The emission codes, stored (03) and pending (07). */
      static const uint8_t kModes[2] = {0x03, 0x07};
      for (int m = 0; m < 2 && count < kMaxFaults; ++m) {
        if (!throttle()) return;
        uint8_t reply[128];
        size_t n = 0;
        const D::Status st = diag_.request(kEngine, &kModes[m], 1, reply, sizeof(reply), &n);
        note(st);
        if (st == D::kOk) {
          const int k = dtc_parse_obd(reply, n, m == 0 ? kDtcObdStored : kDtcObdPending, kEngine, found + count,
                                      kMaxFaults - count);
          if (k > 0) count += k;
        }
      }
    }
    if (!throttle()) return;
    uint8_t rec[512];
    size_t n = 0;
    uint8_t nrc = 0;
    /* Mask 0D: failed, pending, confirmed (the manager's advice: small answers). */
    const D::Status st = diag_.codes(ecu, 0x0D, rec, sizeof(rec), &n, &nrc);
    note(st);
    if (st == D::kOk) mask |= 1u << u;  // any answer, even a refusal, proves the unit is there
    if (st == D::kOk && !nrc) {
      ++answered;
      count += dtc_parse_uds(rec, n, ecu, found + count, kMaxFaults - count);
    }
  }
  pthread_mutex_lock(&mu_);
  memcpy(faults_, found, sizeof(Dtc) * static_cast<size_t>(count));
  status_.fault_count = count;
  status_.units_answered = answered;
  status_.answered_mask = mask;
  status_.fault_progress = 100;
  status_.fault_state = kFaultsDone;
  pthread_mutex_unlock(&mu_);
  nbt::app::log_info("diag: fault memory: %d entries from %d of %d units", count, answered, kFaultUnitCount);
}

void DiagWorker::run() {
  typedef nbt::app::Diag D;
  size_t wanted_count = 0;
  const PidInfo* wanted = obd_wanted(&wanted_count);
  size_t slow_next = 0;
  int def_next = 0;
  while (!stop_) {
    if (!discover()) {
      const int state = status().state;
      if (state == kDiagNoChannel) return;
      nbt::app::log_info("diag: %s; again in %d s", state == kDiagBusy ? "another tester holds the gateway"
                                                   : state == kDiagNoRoute ? "no route to the engine computer"
                                                                           : "the engine computer does not answer",
                         state == kDiagBusy ? 15 : 30);
      if (!pause(state == kDiagBusy ? 15000 : 30000)) return;
      continue;
    }
    consecutive_timeouts_ = 0;
    while (!stop_) {
      pthread_mutex_lock(&mu_);
      const bool parked = parked_, moving = moving_;
      const bool want_faults = faults_wanted_;
      faults_wanted_ = false;
      pthread_mutex_unlock(&mu_);
      if (want_faults) read_faults();

      /* Fast values each round; one slow one (two parked) in turn. */
      for (size_t i = 0; i < wanted_count && !stop_; ++i) {
        if (wanted[i].fast && supported_.has(wanted[i].pid) && (wanted[i].driving || parked)) read_pid(wanted[i].pid);
      }
      for (int k = 0; k < (parked ? 2 : 1); ++k) {
        for (size_t tries = 0; tries < wanted_count; ++tries) {
          const PidInfo& p = wanted[slow_next];
          slow_next = (slow_next + 1) % wanted_count;
          if (p.fast || !supported_.has(p.pid) || (moving && !p.driving) || (!parked && !moving && !p.driving)) continue;
          read_pid(p.pid);
          break;
        }
      }
      /* One definition in turn; parked-only ones only parked. */
      for (int tries = 0; tries < defs_.count; ++tries) {
        const int i = def_next;
        def_next = (def_next + 1) % (defs_.count ? defs_.count : 1);
        if (def_dead_[i] || (defs_.defs[i].parked_only && !parked)) continue;
        read_definition(i);
        break;
      }
      /* Another tester, no route, or silence: step back, then start over. */
      int backoff = 0, next_state = kDiagRunning;
      if (last_status_ == D::kNoChannel) return;
      if (last_status_ == D::kBusy) backoff = 15000, next_state = kDiagBusy;
      else if (last_status_ == D::kNoRoute) backoff = 30000, next_state = kDiagNoRoute;
      else if (consecutive_timeouts_ >= 6) backoff = 20000, next_state = kDiagNoAnswer;
      if (backoff) {
        pthread_mutex_lock(&mu_);
        status_.state = next_state;
        pthread_mutex_unlock(&mu_);
        nbt::app::log_info("diag: state %d; searching again in %d s", next_state, backoff / 1000);
        if (!pause(static_cast<uint32_t>(backoff))) return;
        break;
      }
    }
  }
}

}  // namespace hs
