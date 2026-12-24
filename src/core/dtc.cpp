// SPDX-License-Identifier: MPL-2.0
#include "core/dtc.hpp"

#include <stdio.h>

namespace hs {

void dtc_obd_text(uint16_t code, char* out) {
  static const char kArea[4] = {'P', 'C', 'B', 'U'};
  snprintf(out, 6, "%c%01X%03X", kArea[(code >> 14) & 3], (code >> 12) & 3, code & 0x0FFF);
}

void dtc_unit_text(uint32_t code, char* out) { snprintf(out, 7, "%06X", code & 0xFFFFFFu); }

ObdCodeClass dtc_obd_class(uint16_t code) {
  ObdCodeClass c;
  c.area = (code >> 14) & 3;
  const int first = (code >> 12) & 3;
  const int second = (code >> 8) & 0xF;
  if (c.area == 0) {
    /* P0 and P2 generic; P1 manufacturer; P3: P30-P33 manufacturer, P34-P39 generic. */
    c.generic = first == 0 || first == 2 || (first == 3 && second >= 4);
  } else {
    c.generic = first == 0 || first == 3;  // C0/B0/U0 and C3/B3/U3 reserved generic
  }
  c.subsystem = second;
  return c;
}

int dtc_severity(const Dtc& d) {
  if (d.kind == kDtcObdStored) return 2;
  if (d.kind == kDtcObdPending) return 1;
  if (d.status & kDtcTestFailed) return 3;
  if (d.status & kDtcConfirmed) return 2;
  if (d.status & kDtcPending) return 1;
  return 0;
}

int dtc_parse_obd(const uint8_t* r, size_t n, uint8_t kind, uint8_t ecu, Dtc* out, int cap) {
  if (n < 1 || (r[0] != 0x43 && r[0] != 0x47)) return -1;
  size_t i = 1;
  /* CAN replies carry a count byte first: the rest is then an even length. */
  if ((n - 1) % 2 == 1) ++i;
  int found = 0;
  for (; i + 1 < n && found < cap; i += 2) {
    const uint16_t code = static_cast<uint16_t>(r[i] << 8 | r[i + 1]);
    if (!code) continue;
    Dtc& d = out[found++];
    d.kind = kind;
    d.ecu = ecu;
    d.code = code;
    d.status = 0;
  }
  return found;
}

int dtc_parse_uds(const uint8_t* rec, size_t n, uint8_t ecu, Dtc* out, int cap) {
  int found = 0;
  for (size_t i = 0; i + 3 < n && found < cap; i += 4) {
    Dtc& d = out[found++];
    d.kind = kDtcUnit;
    d.ecu = ecu;
    d.code = static_cast<uint32_t>(rec[i]) << 16 | static_cast<uint32_t>(rec[i + 1]) << 8 | rec[i + 2];
    d.status = rec[i + 3];
  }
  return found;
}

const char* ecu_name(uint8_t ecu) {
  switch (ecu) {
    case 0x10: return "ZGW";
    case 0x12: return "DME/DDE";
    case 0x13: return "DME2";
    case 0x18: return "EGS";
    case 0x19: return "VTG";
    case 0x29: return "DSC";
    case 0x40: return "CAS/FEM";
    case 0x60: return "KOMBI";
    case 0x63: return "HU";
    case 0x72: return "FRM";
    case 0x78: return "IHKA";
    default: return NULL;
  }
}

}  // namespace hs
