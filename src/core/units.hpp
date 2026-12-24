// SPDX-License-Identifier: MPL-2.0
/* Display units: values are stored metric (signals.hpp) and converted only
 * for showing. Unit labels are ASCII or Latin-1 (the fonts' range). */
#ifndef HS_CORE_UNITS_HPP
#define HS_CORE_UNITS_HPP

#include <stddef.h>

namespace hs {

enum PressureUnit { kPressBar, kPressKpa, kPressPsi };

struct Units {
  bool imperial;      // degF, mph, miles, US gal
  int pressure;       // PressureUnit for boost and the DPF
};

/* `value` of `quantity` in the display unit, and that unit's label. */
float units_convert(int quantity, float value, const Units& u);
const char* units_label(int quantity, const Units& u);
/* Decimals to show for `quantity` in the display unit (`base`: the catalog's). */
int units_decimals(int quantity, int base, const Units& u);
/* "92", "1.24", "-" style text of a value already converted. */
void format_value(char* out, size_t cap, float value, int decimals);

}  // namespace hs

#endif
