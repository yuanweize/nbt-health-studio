// SPDX-License-Identifier: MPL-2.0
/* iDrive's car data (CDS) as NBT Manager hands it over: one small JSON text
 * per property, e.g. {"temperature":{"engine":90,"oil":96}}. The names below
 * are the package's `bridge-cds` list (at most 16 names and 255 bytes,
 * release/package.args);
 * each maps onto signals. Formats come from NBT Manager's
 * docs/car-data-properties.tsv (NBT EVO firmware); on the original NBT which
 * of them answer is unverified, so every one is optional. The VIN and
 * position are never asked for. */
#ifndef HS_CORE_CDS_HPP
#define HS_CORE_CDS_HPP

#include <stddef.h>
#include <stdint.h>

namespace hs {

class Store;

enum CdsName {
  kCdsRpm,
  kCdsTemperature,
  kCdsTorque,
  kCdsEngineStatus,
  kCdsEngineInfo,
  kCdsSpeed,
  kCdsGear,
  kCdsOdometer,
  kCdsParkingBrake,
  kCdsBattery,
  kCdsFuel,
  kCdsExterior,
  kCdsTpms,
  kCdsCount
};

/* The property's dotted name ("engine.temperature"). */
const char* cds_name(int name);

/* The number after "key": in `json` (the first such key), into *out. */
bool json_number(const char* json, const char* key, double* out);

/* What engine.info told about the car (capability discovery). */
struct CdsVehicleInfo {
  int fuel_type;    // -1 unknown; the raw code, meaning unverified
  int cylinders;    // -1 unknown
  int gears;        // -1 unknown
};

/* Decodes one property's text into the store; returns the signals set. */
int cds_decode(int name, const char* json, Store* store, uint64_t now_ms, CdsVehicleInfo* info);

}  // namespace hs

#endif
