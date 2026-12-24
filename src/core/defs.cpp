// SPDX-License-Identifier: MPL-2.0
#include "core/defs.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core/signals.hpp"

namespace hs {

namespace {

/* Identifiers and scalings as published in NBTFoundry/nf-gauges src/defs.cpp
 * (MPL-2.0), reported there by owners of BMW diesels (its issue 5) and an
 * 8HP gearbox. Facts, re-entered here; unverified on the F11 this project
 * was started for (docs/compatibility.md). */
struct BuiltIn {
  int16_t signal;
  uint8_t ecu;
  uint16_t did;
  uint8_t size;
  float div, add, min, max;
  bool minus_baro;
};
const BuiltIn kBuiltIn[] = {
    {kBoostTarget, 0x12, 0x42C8, 2, 109.225f, 0.0f, 30.0f, 500.0f, true},  // boost target, kPa abs
    {kDpfInTemp, 0x12, 0x44EF, 2, 31.9683f, -50.0f, -49.0f, 1200.0f, false}, // exhaust before the DPF
    {kDpfSinceRegen, 0x12, 0x44BF, 4, 1000.0f, 0.0f, 0.0f, 99999.0f, false}, // m -> km since regeneration
    {kDpfAvgRegen, 0x12, 0x44C7, 2, 1.0f, 0.0f, 1.0f, 9999.0f, false},     // km between regenerations
    {kGearboxOil, 0x18, 0xDA12, 2, 1.0f, -48.0f, -47.0f, 200.0f, false},    // 8HP oil temperature
};

/* nf-gauges ids that mean one of ours. */
struct Alias {
  const char* from;
  int16_t to;
  bool minus_baro;
};
const Alias kAliases[] = {
    {"boost_target_abs", kBoostTarget, true}, {"battery_soc", kBatteryCharge, false},
    {"fuel_level", kFuelLitres, false},       {"range", kRange, false},
    {"gearbox_temp", kGearboxOil, false},     {"dpf_in_temp", kDpfInTemp, false},
};

void add_error(DefinitionSet* set, const char* name, int line, const char* what) {
  if (set->error_count >= DefinitionSet::kMaxErrors) return;
  snprintf(set->errors[set->error_count++], sizeof(set->errors[0]), "%s:%d: %s", name, line, what);
}

/* Splits `line` (modified) at commas into at most `max` fields. */
int split(char* line, char** fields, int max) {
  int n = 0;
  char* p = line;
  while (n < max) {
    fields[n++] = p;
    char* c = strchr(p, ',');
    if (!c) break;
    *c = 0;
    p = c + 1;
  }
  for (int i = 0; i < n; ++i) {
    while (*fields[i] == ' ') ++fields[i];
    char* e = fields[i] + strlen(fields[i]);
    while (e > fields[i] && (e[-1] == ' ' || e[-1] == '\r')) *--e = 0;
  }
  return n;
}

bool parse_hex(const char* s, unsigned long max, unsigned long* out) {
  if (!*s) return false;
  char* end = NULL;
  const unsigned long v = strtoul(s, &end, 16);
  if (*end || v > max) return false;
  *out = v;
  return true;
}

bool parse_float(const char* s, float fallback, float* out) {
  if (!*s) {
    *out = fallback;
    return true;
  }
  char* end = NULL;
  const double v = strtod(s, &end);
  if (*end) return false;
  *out = static_cast<float>(v);
  return true;
}

void copy(char* dst, size_t cap, const char* src) {
  size_t i = 0;
  for (; src[i] && i + 1 < cap; ++i) dst[i] = (src[i] >= 0x20 && src[i] < 0x7F) ? src[i] : '?';
  dst[i] = 0;
}

}  // namespace

void defs_clear(DefinitionSet* set) { memset(set, 0, sizeof(*set)); }

void defs_add_built_in(DefinitionSet* set) {
  for (size_t i = 0; i < sizeof(kBuiltIn) / sizeof(kBuiltIn[0]) && set->count < DefinitionSet::kMax; ++i) {
    const BuiltIn& b = kBuiltIn[i];
    Definition& d = set->defs[set->count++];
    memset(&d, 0, sizeof(d));
    d.signal = b.signal;
    d.ecu = b.ecu;
    d.did = b.did;
    d.pos = 1;
    d.size = b.size;
    d.mul = 1.0f;
    d.div = b.div;
    d.add = b.add;
    d.min = b.min;
    d.max = b.max;
    d.minus_baro = b.minus_baro;
    d.built_in = true;
    d.parked_only = b.ecu != 0x12;  // the engine computer's while driving; others parked
  }
}

int defs_parse(DefinitionSet* set, const char* name, const char* text, size_t size) {
  int added = 0, number = 0;
  size_t i = 0;
  while (i < size) {
    char line[256];
    size_t n = 0;
    while (i < size && text[i] != '\n') {
      if (n + 1 < sizeof(line)) line[n++] = text[i];
      ++i;
    }
    ++i;
    ++number;
    line[n] = 0;
    char* l = line;
    while (*l == ' ' || *l == '\t') ++l;
    if (!*l || *l == '#' || *l == '\r' || !strncmp(l, "id,", 3)) continue;  // blank, comment, header
    char* f[13];
    const int count = split(l, f, 13);
    if (count < 12) {
      add_error(set, name, number, "12 or 13 columns expected");
      continue;
    }
    if (set->count >= DefinitionSet::kMax) {
      add_error(set, name, number, "too many definitions");
      break;
    }
    Definition d;
    memset(&d, 0, sizeof(d));
    int sig = signal_by_key(f[0]);
    for (size_t a = 0; sig < 0 && a < sizeof(kAliases) / sizeof(kAliases[0]); ++a) {
      if (!strcmp(kAliases[a].from, f[0])) {
        sig = kAliases[a].to;
        d.minus_baro = kAliases[a].minus_baro;
      }
    }
    if (sig >= 0 && signal_is_custom(sig)) sig = -1;
    if (sig < 0) {
      if (set->custom_used >= kCustomCount) {
        add_error(set, name, number, "more than 8 new values");
        continue;
      }
      sig = kCustom0 + set->custom_used++;
      copy(d.label, sizeof(d.label), *f[1] ? f[1] : f[0]);
      copy(d.unit, sizeof(d.unit), f[2]);
    }
    d.signal = static_cast<int16_t>(sig);
    unsigned long ecu = 0, did = 0;
    char* end = NULL;
    const long pos = strtol(f[5], &end, 10);
    if (!parse_hex(f[3], 0xFF, &ecu) || !parse_hex(f[4], 0xFFFF, &did) || *end || pos < 1 || pos > 255) {
      add_error(set, name, number, "ecu, did or pos");
      continue;
    }
    d.ecu = static_cast<uint8_t>(ecu);
    d.did = static_cast<uint16_t>(did);
    d.pos = static_cast<uint8_t>(pos);
    const char* t = f[6];
    d.is_signed = t[0] == 's';
    if ((t[0] != 'u' && t[0] != 's') || (strcmp(t + 1, "8") && strcmp(t + 1, "16") && strcmp(t + 1, "32"))) {
      add_error(set, name, number, "type is u8 s8 u16 s16 u32 s32");
      continue;
    }
    d.size = static_cast<uint8_t>(atoi(t + 1) / 8);
    if (!parse_float(f[7], 1, &d.mul) || !parse_float(f[8], 1, &d.div) || !parse_float(f[9], 0, &d.add) ||
        !parse_float(f[10], 0, &d.min) || !parse_float(f[11], 0, &d.max) || d.div == 0) {
      add_error(set, name, number, "mul, div, add, min or max");
      continue;
    }
    d.fast = count > 12 && !strcmp(f[12], "fast");
    d.parked_only = !d.fast && d.ecu != 0x12;
    /* A file's line replaces a built-in one for the same value. */
    for (int k = 0; k < set->count; ++k) {
      if (set->defs[k].built_in && set->defs[k].signal == d.signal) {
        set->defs[k] = set->defs[--set->count];
        break;
      }
    }
    set->defs[set->count++] = d;
    ++added;
  }
  return added;
}

bool defs_value(const Definition& d, const uint8_t* rec, size_t size, float* out) {
  const size_t first = static_cast<size_t>(d.pos) - 1;
  if (first + d.size > size) return false;
  uint32_t raw = 0;
  for (size_t i = 0; i < d.size; ++i) raw = raw << 8 | rec[first + i];
  double v;
  if (d.is_signed) {
    if (d.size == 1) v = static_cast<int8_t>(raw);
    else if (d.size == 2) v = static_cast<int16_t>(raw);
    else v = static_cast<int32_t>(raw);
  } else {
    v = raw;
  }
  v = v * d.mul / d.div + d.add;
  if ((d.min != 0 || d.max != 0) && (v < d.min || v > d.max)) return false;
  *out = static_cast<float>(v);
  return true;
}

}  // namespace hs
