// SPDX-License-Identifier: MPL-2.0
#include "core/units.hpp"

#include <math.h>
#include <stdio.h>

#include "core/signals.hpp"

namespace hs {

float units_convert(int q, float v, const Units& u) {
  switch (q) {
    case kQTemp: return u.imperial ? v * 9.0f / 5.0f + 32.0f : v;
    case kQSpeed: return u.imperial ? v * 0.621371f : v;
    case kQDistance: return u.imperial ? v * 0.621371f : v;
    case kQVolume: return u.imperial ? v * 0.264172f : v;
    case kQFuelRate: return u.imperial ? v * 0.264172f : v;
    case kQConsumption: return u.imperial ? (v > 0.01f ? 235.215f / v : 0) : v;  // mpg (US)
    case kQTorque: return u.imperial ? v * 0.737562f : v;
    case kQPressure:
      if (u.pressure == kPressBar) return v / 100.0f;
      if (u.pressure == kPressPsi) return v * 0.145038f;
      return v;
    case kQPressureHi: return v / 100.0f;  // bar, always: rail pressures are read in bar everywhere
    case kQMassFlow: return v;
    default: return v;
  }
}

const char* units_label(int q, const Units& u) {
  switch (q) {
    case kQRpm: return "rpm";
    case kQPercent: return "%";
    case kQTemp: return u.imperial ? "\xc2\xb0" "F" : "\xc2\xb0" "C";
    case kQPressure: return u.pressure == kPressBar ? "bar" : u.pressure == kPressPsi ? "psi" : "kPa";
    case kQPressureHi: return "bar";
    case kQSpeed: return u.imperial ? "mph" : "km/h";
    case kQDistance: return u.imperial ? "mi" : "km";
    case kQVolume: return u.imperial ? "gal" : "L";
    case kQFuelRate: return u.imperial ? "gal/h" : "L/h";
    case kQConsumption: return u.imperial ? "mpg" : "L/100km";
    case kQTorque: return u.imperial ? "lb-ft" : "Nm";
    case kQVoltage: return "V";
    case kQCurrent: return "A";
    case kQMassFlow: return "g/s";
    case kQMass: return "g";
    case kQPpm: return "ppm";
    case kQTime: return "s";
    default: return "";
  }
}

int units_decimals(int q, int base, const Units& u) {
  if (q == kQPressure) return u.pressure == kPressBar ? 2 : u.pressure == kPressPsi ? 1 : 0;
  if (q == kQVolume && u.imperial) return 1;
  return base;
}

void format_value(char* out, size_t cap, float v, int decimals) {
  if (!(v == v) || isinf(v)) {
    snprintf(out, cap, "-");
    return;
  }
  if (decimals < 0) decimals = 0;
  if (decimals > 3) decimals = 3;
  /* Avoid "-0". */
  const float scale = decimals == 0 ? 0.5f : decimals == 1 ? 0.05f : decimals == 2 ? 0.005f : 0.0005f;
  if (v < 0 && v > -scale) v = 0;
  snprintf(out, cap, "%.*f", decimals, static_cast<double>(v));
}

}  // namespace hs
