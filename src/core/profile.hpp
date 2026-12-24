// SPDX-License-Identifier: MPL-2.0
/* Vehicle profiles and capability discovery (ADR 0008).
 *
 * A profile says what a car is expected to have, and on what evidence: a
 * model line's usual build, the owner's word, a workshop tool's control-unit
 * list, or this application's own reads. It never says that a value can be
 * read: sources discover that at run time. Discovery can add evidence that
 * something is fitted (a unit answered, a value came), never that something
 * is absent: silence is not proof. Only a profile (or its owner) can say
 * "not fitted".
 *
 * Profiles are data, not code paths: no screen or rule tests a model name.
 * Plain C++11, no SDK. */
#ifndef HS_CORE_PROFILE_HPP
#define HS_CORE_PROFILE_HPP

#include <stdint.h>

#include "core/signals.hpp"
#include "core/store.hpp"

namespace hs {

enum Presence { kPresUnknown, kPresAbsent, kPresFitted };

/* How a presence is known, weakest first. */
enum Evidence {
  kEvNone,
  kEvModelLine,    // the model line's usual build: may differ on a given car
  kEvOwner,        // the owner said so
  kEvWorkshopTool, // seen in a workshop tool's control-unit list for this car
  kEvDiscovered,   // this application read it on this car
  kEvCount
};

/* A control unit a profile knows of. Addresses are the usual F-series ones
 * where public sources give them; 0 when none does (the unit is then never
 * asked: the package's policy lists addresses, and an unverified one is not
 * guessed). */
struct ProfileUnit {
  const char* name;    // the workshop tools' short name ("DDE", "SCR")
  uint8_t address;     // diagnostic address, 0: not known
  uint8_t presence;    // Presence
  uint8_t evidence;    // Evidence
  int8_t system;       // the System it serves, -1 for none
};

struct Profile {
  const char* id;          // stable ASCII id (settings, reports)
  const char* chassis;     // "F10/F11", "-" for any
  const char* engine;      // "N57", "-"
  const char* fuel;        // "diesel", "-"
  const char* head_unit;   // "HU_NBT", "-"
  uint8_t system_presence[kSysCount];
  uint8_t system_evidence[kSysCount];
  const ProfileUnit* units;
  int unit_count;
  const char* evidence_note;  // where the profile's facts come from (ASCII, English: reports)
};

enum ProfileId { kProfileGeneric, kProfileF1xN57, kProfileF11N57Scr, kProfileCount };

const Profile& profile_get(int id);
/* The profile named `id` ("generic", "f1x-n57", "f11-n57-scr"); "auto" and
 * anything unknown give the generic one (discovery fills in). */
int profile_by_id(const char* id);

/* What this application found out about the car while running. */
struct Discovery {
  bool diesel_index;        // the engine computer's 22 F150 index is a known diesel computer
  bool engine_index_read;   // 22 F150 answered at all
  int cds_fuel_type;        // iDrive engine.info, -1 unknown (meaning unverified: not used to decide)
  int cds_cylinders;        // -1 unknown
  int cds_gears;            // -1 unknown
  uint32_t units_answered;  // bit i: profile unit i answered a fault memory read
};
void discovery_init(Discovery* d);

/* The car as Health Studio understands it now: the profile, overlaid with
 * what discovery proved. */
struct Capabilities {
  int profile;  // ProfileId
  uint8_t presence[kSysCount];
  uint8_t evidence[kSysCount];
  uint8_t unit_presence[16];
  uint8_t unit_evidence[16];
  int unit_count;
};

/* Overlays discovery and the values seen (`snap`: any fresh value of a
 * system proves the system is there) on profile `id`. */
void capabilities_make(int id, const Discovery& d, const Snapshot& snap, Capabilities* out);

}  // namespace hs

#endif
