// SPDX-License-Identifier: MPL-2.0
/* Values beyond the standard ones: UDS `22 <did>` records, decoded as a
 * definition says. Two kinds:
 *  - built-in: the few manufacturer identifiers documented in NBTFoundry's
 *    nf-gauges (MPL-2.0) as answered by several BMW diesel computers (DDE 7.x
 *    incl. D73N57A0/E0) and 8HP gearboxes. Experimental: asked once, left out
 *    for good when the unit says no.
 *  - definition files the owner sends from the phone (capability `files`,
 *    extension csv), in nf-gauges' format so one file serves both apps:
 *      id,label,unit,ecu,did,pos,type,mul,div,add,min,max[,rate]
 *    value = raw * mul / div + add; type u8 s8 u16 s16 u32 s32, big-endian.
 * No identifier is ever written: only `22` reads go out. */
#ifndef HS_CORE_DEFS_HPP
#define HS_CORE_DEFS_HPP

#include <stddef.h>
#include <stdint.h>

namespace hs {

struct Definition {
  int16_t signal;     // a Signal (custom ones for new ids)
  uint8_t ecu;
  uint16_t did;
  uint8_t pos;        // 1-based byte in the record
  uint8_t size;       // 1, 2 or 4
  bool is_signed;
  bool fast;
  bool minus_baro;    // given absolute in kPa: the outside air's taken off
  bool built_in;
  bool parked_only;   // asked only while parked (heavier, or not needed while driving)
  float mul, div, add;
  float min, max;     // outside: no reading (both 0: any)
  char label[24];     // custom signals: what the owner named it
  char unit[12];
};

struct DefinitionSet {
  enum { kMax = 32, kMaxErrors = 4 };
  Definition defs[kMax];
  int count;
  int custom_used;
  char errors[kMaxErrors][96];
  int error_count;
};

void defs_clear(DefinitionSet* set);
/* The built-in experimental identifiers, for a diesel engine computer and a
 * gearbox at the usual F-series addresses. */
void defs_add_built_in(DefinitionSet* set);
/* Adds one CSV file's lines; returns the definitions added. Lines that do not
 * parse are counted as errors with their line number. */
int defs_parse(DefinitionSet* set, const char* name, const char* text, size_t size);
/* The record's value, false when too short or outside min..max. */
bool defs_value(const Definition& d, const uint8_t* record, size_t size, float* out);

}  // namespace hs

#endif
