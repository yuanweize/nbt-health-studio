// SPDX-License-Identifier: MPL-2.0
#include "core/profile.hpp"

#include <string.h>

namespace hs {

namespace {

#define F kPresFitted
#define U kPresUnknown
#define ML kEvModelLine
#define WT kEvWorkshopTool
#define NO kEvNone

/* Systems, in System order: Engine, Cooling, Lubrication, Air & boost, Fuel,
 * Electrical, Exhaust & DPF, Drivetrain, Chassis, Climate, Vehicle, SCR. */

/* Any car: what every combustion car with iDrive has; the rest unknown. */
const ProfileUnit kGenericUnits[] = {
    {"DME/DDE", 0x12, U, NO, kSysEngine},
};

/* The F10/F11 model line with an N57 diesel (2010-2017), as a line: the
 * diesel computer, a turbocharger and a particulate filter come with every
 * N57; SCR (AdBlue) depends on the build (emission standard, market), so it
 * is unknown here and must come from the car. Gearbox and xDrive vary. */
const ProfileUnit kF1xN57Units[] = {
    {"DDE", 0x12, F, ML, kSysEngine},     {"EGS", 0x18, U, NO, kSysDrivetrain}, {"VTG", 0x19, U, NO, kSysDrivetrain},
    {"DSC", 0x29, F, ML, kSysChassis},    {"SCR", 0x00, U, NO, kSysScr},        {"KOMBI", 0x60, F, ML, kSysVehicle},
    {"CAS", 0x40, F, ML, kSysVehicle},    {"IHKA", 0x78, F, ML, kSysClimate},
};

/* One F11 530d xDrive (N57, automatic, ECE, 11/2013, HU_NBT) as a workshop
 * tool listed its control units (ISTA+ 4.39.20 control-unit tree, the
 * owner's session of 2026-02-06; the photograph stays private). The tool
 * shows an SCR control unit on PT-CAN: this build has AdBlue. Addresses are
 * given only where Health Studio's policy already uses them; the SCR unit's
 * is not public and is not guessed. */
const ProfileUnit kF11N57ScrUnits[] = {
    {"DDE", 0x12, F, WT, kSysEngine},       {"EGS", 0x18, F, WT, kSysDrivetrain},  {"VTG", 0x19, F, WT, kSysDrivetrain},
    {"DSC", 0x29, F, WT, kSysChassis},      {"SCR", 0x00, F, WT, kSysScr},         {"EKPS", 0x00, F, WT, kSysFuel},
    {"KOMBI", 0x60, F, WT, kSysVehicle},    {"CAS", 0x40, F, WT, kSysVehicle},     {"IHKA", 0x78, F, WT, kSysClimate},
    {"FRM", 0x00, F, WT, kSysVehicle},      {"JBE", 0x00, F, WT, kSysElectrical},  {"EMF", 0x00, F, WT, kSysChassis},
    {"ICM", 0x00, F, WT, kSysChassis},      {"VDM", 0x00, F, WT, kSysChassis},     {"EHC", 0x00, F, WT, kSysChassis},
    {"HU-H", 0x00, F, WT, -1},
};

#define COUNT(a) static_cast<int>(sizeof(a) / sizeof((a)[0]))

const Profile kProfiles[kProfileCount] = {
    {"generic", "-", "-", "-", "-",
     {F, F, F, U, F, F, U, F, F, F, F, U},
     {ML, ML, ML, NO, ML, ML, NO, ML, ML, ML, ML, NO},
     kGenericUnits, COUNT(kGenericUnits),
     "No assumptions beyond what every combustion car has; the car's answers fill in."},
    {"f1x-n57", "F10/F11", "N57", "diesel", "HU_NBT / NBT EVO",
     {F, F, F, F, F, F, F, U, F, F, F, U},
     {ML, ML, ML, ML, ML, ML, ML, NO, ML, ML, ML, NO},
     kF1xN57Units, COUNT(kF1xN57Units),
     "Model line: every N57 has a turbocharger and a particulate filter; SCR depends on the build."},
    {"f11-n57-scr", "F11", "N57", "diesel", "HU_NBT",
     {F, F, F, F, F, F, F, F, F, F, F, F},
     {ML, ML, ML, ML, ML, ML, ML, WT, ML, ML, ML, WT},
     kF11N57ScrUnits, COUNT(kF11N57ScrUnits),
     "One F11 530d xDrive (N57, automatic, ECE, 11/2013): ISTA+ control-unit tree incl. SCR."},
};

#undef F
#undef U
#undef ML
#undef WT
#undef NO

}  // namespace

const Profile& profile_get(int id) {
  if (id < 0 || id >= kProfileCount) id = kProfileGeneric;
  return kProfiles[id];
}

int profile_by_id(const char* id) {
  for (int i = 0; id && i < kProfileCount; ++i)
    if (!strcmp(kProfiles[i].id, id)) return i;
  return kProfileGeneric;
}

void discovery_init(Discovery* d) {
  memset(d, 0, sizeof(*d));
  d->cds_fuel_type = d->cds_cylinders = d->cds_gears = -1;
}

void capabilities_make(int id, const Discovery& d, const Snapshot& snap, Capabilities* out) {
  const Profile& p = profile_get(id);
  memset(out, 0, sizeof(*out));
  out->profile = id >= 0 && id < kProfileCount ? id : kProfileGeneric;
  for (int k = 0; k < kSysCount; ++k) {
    out->presence[k] = p.system_presence[k];
    out->evidence[k] = p.system_evidence[k];
  }
  /* A fresh value proves its system is fitted (a definition file's custom
   * values prove nothing about a system). The demo and a replay stand for a
   * car and are treated the same way (every screen says which). */
  for (int i = 0; i < kSignalCount; ++i) {
    if (signal_is_custom(i) || !fresh(snap.r[i])) continue;
    const int k = signal_def(i).system;
    out->presence[k] = kPresFitted;
    out->evidence[k] = kEvDiscovered;
  }
  out->unit_count = p.unit_count < 16 ? p.unit_count : 16;
  for (int u = 0; u < out->unit_count; ++u) {
    out->unit_presence[u] = p.units[u].presence;
    out->unit_evidence[u] = p.units[u].evidence;
    if (d.units_answered & (1u << u)) {
      out->unit_presence[u] = kPresFitted;
      out->unit_evidence[u] = kEvDiscovered;
    }
  }
  /* The engine computer answered its index: it is there. */
  if (d.engine_index_read && out->unit_count > 0 && p.units[0].address == 0x12) {
    out->unit_presence[0] = kPresFitted;
    out->unit_evidence[0] = kEvDiscovered;
  }
}

}  // namespace hs
