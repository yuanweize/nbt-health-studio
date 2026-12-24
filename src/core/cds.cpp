// SPDX-License-Identifier: MPL-2.0
#include "core/cds.hpp"

#include <stdlib.h>
#include <string.h>

#include "core/signals.hpp"
#include "core/store.hpp"

namespace hs {

namespace {

const char* const kNames[kCdsCount] = {
    "engine.RPMSpeed",      "engine.temperature", "engine.torque",         "engine.status",
    "engine.info",          "driving.speedActual", "driving.gear",         "driving.odometer",
    "driving.parkingBrake", "sensors.battery",    "sensors.fuel",          "sensors.temperatureExterior",
    "sensors.tirePressureWarning",
};

}  // namespace

const char* cds_name(int name) { return name >= 0 && name < kCdsCount ? kNames[name] : ""; }

bool json_number(const char* json, const char* key, double* out) {
  if (!json || !key) return false;
  const size_t klen = strlen(key);
  for (const char* p = strchr(json, '"'); p; p = strchr(p, '"')) {
    const char* start = p + 1;
    const char* close = strchr(start, '"');  // iDrive's texts hold no escaped quotes
    if (!close) return false;
    p = close + 1;
    if (static_cast<size_t>(close - start) != klen || strncmp(start, key, klen)) continue;
    const char* q = p;
    while (*q == ' ') ++q;
    if (*q != ':') continue;  // a string value equal to the key, not the key
    ++q;
    while (*q == ' ') ++q;
    if (*q == '{' || *q == '"' || *q == '[') return false;
    char* end = NULL;
    const double v = strtod(q, &end);
    if (end == q) return false;
    *out = v;
    return true;
  }
  return false;
}

int cds_decode(int name, const char* json, Store* st, uint64_t now, CdsVehicleInfo* info) {
  double v = 0;
  int k = 0;
  switch (name) {
    case kCdsRpm:
      if (json_number(json, "RPMSpeed", &v)) st->set(kRpm, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsTemperature:
      /* iDrive reports -40 or below (and 0 with the ignition off on some
       * units) when it has no reading: those are left out. */
      if (json_number(json, "engine", &v) && v > -40 && v < 200)
        st->set(kCoolant, static_cast<float>(v), kSrcCarData, now), ++k;
      if (json_number(json, "oil", &v) && v > -40 && v < 200)
        st->set(kOilTemp, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsTorque:
      if (json_number(json, "torque", &v)) st->set(kTorque, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsEngineStatus:
      if (json_number(json, "status", &v)) {
        /* Codes per NBT EVO firmware; only "running or not" is used. */
        st->set(kEngineState, v > 0 ? 1.0f : 0.0f, kSrcCarData, now, true);
        ++k;
      }
      break;
    case kCdsEngineInfo:
      if (info) {
        if (json_number(json, "fuelType", &v)) info->fuel_type = static_cast<int>(v);
        if (json_number(json, "numberOfCylinders", &v)) info->cylinders = static_cast<int>(v);
        if (json_number(json, "numberOfGears", &v)) info->gears = static_cast<int>(v);
      }
      break;
    case kCdsSpeed:
      if (json_number(json, "speedActual", &v)) st->set(kSpeed, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsGear:
      if (json_number(json, "gear", &v)) st->set(kGear, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsOdometer:
      if (json_number(json, "odometer", &v) && v > 0) st->set(kOdometer, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsParkingBrake:
      if (json_number(json, "parkingBrake", &v)) st->set(kParkBrake, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsBattery:
      if (json_number(json, "battery", &v) && v >= 0 && v <= 100)
        st->set(kBatteryCharge, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsFuel:
      if (json_number(json, "tanklevel", &v) && v >= 0 && v < 200)
        st->set(kFuelLitres, static_cast<float>(v), kSrcCarData, now), ++k;
      if (json_number(json, "range", &v) && v >= 0 && v < 3000)
        st->set(kRange, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsExterior:
      if (json_number(json, "temperatureExterior", &v) && v > -60 && v < 70)
        st->set(kAmbient, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    case kCdsTpms:
      if (json_number(json, "status", &v)) st->set(kTpmsStatus, static_cast<float>(v), kSrcCarData, now), ++k;
      break;
    default: break;
  }
  return k;
}

}  // namespace hs
