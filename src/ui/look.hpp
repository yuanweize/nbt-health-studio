// SPDX-License-Identifier: MPL-2.0
/* Health Studio's look on top of NBT Manager's theme (the SDK's UI kit): the
 * theme's palette, status colours shared by every screen, a night variant and
 * a few LVGL helpers that set a property only when it changed (a label set to
 * the same text redraws nothing). Sizes are in density-1 units; u() turns
 * them into pixels (2 on the car's 1280x480 panel). */
#ifndef HS_UI_LOOK_HPP
#define HS_UI_LOOK_HPP

#include <stdint.h>

#include "lvgl.h"
#include "nbt/ui/draw.hpp"
#include "nbt/ui/fonts.hpp"
#include "nbt/ui/theme.hpp"

namespace hs {

struct Look {
  uint32_t bg, panel, panel_hi, fg, muted, faint, rule, accent, track;
  uint32_t ok, info, warn, crit, unknown, absent;
  uint32_t data;  // lines and arcs of values (not the theme's accent: on BMW it is red)
  uint32_t sim;   // simulated values
  const lv_font_t *title, *item, *line, *big, *huge;
  bool night;
};

/* The theme shown, at the density of a `w` x `h` frame; `night` dims the
 * foreground for driving in the dark. */
void look_make(Look* look, int w, int h, bool night);
inline int32_t u(int32_t units) { return nbt::ui::draw::px(units); }

/* A Level's colour (health.hpp). */
uint32_t level_color(const Look& l, int level);
/* A Quality's colour (store.hpp). */
uint32_t quality_color(const Look& l, int quality);

/* A plain rectangle without LVGL's theme styles. */
lv_obj_t* rect(lv_obj_t* parent, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color, int32_t radius = 0,
               lv_opa_t opa = LV_OPA_COVER);
/* One line of text, `align` LV_TEXT_ALIGN_LEFT/RIGHT/CENTER in `w`, cut with dots. */
lv_obj_t* text(lv_obj_t* parent, const lv_font_t* font, uint32_t color, int32_t x, int32_t y, int32_t w,
               lv_text_align_t align = LV_TEXT_ALIGN_LEFT, const char* initial = "");
/* Wrapped text, at most `lines` lines. */
lv_obj_t* para(lv_obj_t* parent, const lv_font_t* font, uint32_t color, int32_t x, int32_t y, int32_t w, int lines);

void set_text(lv_obj_t* label, const char* text);
void set_text_color(lv_obj_t* label, uint32_t color);
void set_bg(lv_obj_t* obj, uint32_t color);
void set_border(lv_obj_t* obj, uint32_t color, int32_t width);
void set_visible(lv_obj_t* obj, bool visible);
void set_width(lv_obj_t* obj, int32_t w);

}  // namespace hs

#endif
