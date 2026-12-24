// SPDX-License-Identifier: MPL-2.0
/* Fault codes, read only. Two kinds:
 *  - OBD emission codes (mode 03 stored, 07 pending) from the engine computer:
 *    the standard five characters (P0401), whose structure is public (SAE
 *    J2012): letter = area, first digit = generic or manufacturer, second
 *    digit = subsystem.
 *  - A control unit's own fault memory (UDS 19 02): a 3-byte code and the
 *    ISO 14229 status byte. BMW's texts for these codes are not public and
 *    are not included: the code and its status are shown, with a search.
 * Nothing here clears a code: Health Studio's package does not ask for the
 * `clear` class at all. */
#ifndef HS_CORE_DTC_HPP
#define HS_CORE_DTC_HPP

#include <stddef.h>
#include <stdint.h>

namespace hs {

enum DtcKind { kDtcObdStored, kDtcObdPending, kDtcUnit };

struct Dtc {
  uint8_t kind;    // DtcKind
  uint8_t ecu;     // diagnostic address
  uint32_t code;   // OBD: 16 bits; unit: 24 bits
  uint8_t status;  // ISO 14229 status (unit codes); 0 for OBD
};

/* "P0401" from two bytes. `out` holds 6. */
void dtc_obd_text(uint16_t code, char* out);
/* "4807A1" from a unit's 3-byte code. `out` holds 7. */
void dtc_unit_text(uint32_t code, char* out);

/* The OBD code's area and subsystem for the explanation:
 * area: 0 powertrain, 1 chassis, 2 body, 3 network;
 * generic: SAE-defined (P0, P2, P34-P39, U0...); else manufacturer specific;
 * subsystem: the third character (0-9, A-F), or -1. */
struct ObdCodeClass {
  int area;
  bool generic;
  int subsystem;
};
ObdCodeClass dtc_obd_class(uint16_t code);

/* ISO 14229 status bits. */
enum DtcStatusBit {
  kDtcTestFailed = 0x01,
  kDtcFailedThisCycle = 0x02,
  kDtcPending = 0x04,
  kDtcConfirmed = 0x08,
  kDtcNotCompletedSinceClear = 0x10,
  kDtcFailedSinceClear = 0x20,
  kDtcNotCompletedThisCycle = 0x40,
  kDtcWarningIndicator = 0x80,
};
/* Active now (test failed), else stored (confirmed), else pending, else
 * history only: 3, 2, 1, 0. */
int dtc_severity(const Dtc& d);

/* A mode 03/07 reply ("43"/"47", optionally a count byte, then pairs; 0000
 * pairs are padding). Appends to `out` (up to `cap`); returns the codes found
 * or -1 for a reply that is not one. */
int dtc_parse_obd(const uint8_t* reply, size_t size, uint8_t kind, uint8_t ecu, Dtc* out, int cap);
/* The data of a 19 02 reply after "59 02 <availability mask>": 4 bytes per
 * code. Appends; returns the codes found. */
int dtc_parse_uds(const uint8_t* records, size_t size, uint8_t ecu, Dtc* out, int cap);

/* A control unit's usual name at `ecu` on BMW F-series cars ("DME/DDE"),
 * or NULL. Addresses differ between generations: only shown as a hint. */
const char* ecu_name(uint8_t ecu);

}  // namespace hs

#endif
