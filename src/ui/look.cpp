// SPDX-License-Identifier: MPL-2.0
#include "ui/look.hpp"

#include <string.h>

#include "core/health.hpp"
#include "core/store.hpp"
#include "nbt/ui/text.hpp"

extern "C" {
extern const lv_font_t healthstudio_fonts_numbers_56;
extern const lv_font_t healthstudio_fonts_numbers_96;
}

namespace hs {

namespace {

uint32_t mix(uint32_t a, uint32_t b, int t256) {
  uint32_t out = 0;
  for (int s = 0; s < 24; s += 8) {
    const int ca = (a >> s) & 0xFF, cb = (b >> s) & 0xFF;
    out |= static_cast<uint32_t>((ca * (256 - t256) + cb * t256) >> 8) << s;
  }
  return out;
}

}  // namespace

void look_make(Look* l, int w, int h, bool night) {
  nbt::ui::draw::set_density(nbt::ui::draw::density_for(static_cast<size_t>(w), static_cast<size_t>(h)));
  const nbt::ui::Palette& p = nbt::ui::palette(nbt::ui::theme());
  const int density = nbt::ui::draw::density();
  const nbt::ui::Fonts f = nbt::ui::fonts(nbt::ui::language(), density);
  l->night = night;
  l->bg = p.background;
  l->panel = p.panel;
  l->panel_hi = mix(p.panel, p.foreground, 28);
  l->fg = night ? mix(p.foreground, p.background, 70) : p.foreground;
  l->muted = night ? mix(p.muted, p.background, 50) : p.muted;
  l->faint = mix(p.muted, p.background, 120);
  l->rule = p.rule;
  l->accent = p.accent;
  l->track = p.track;
  /* Status colours: one meaning on every screen, readable at night too. */
  l->ok = night ? 0x3fae84 : nbt::ui::draw::kLive;
  l->info = night ? 0x5c8fd0 : 0x6fb4ff;
  l->warn = night ? 0xd99a3a : 0xffb547;
  l->crit = night ? 0xd65050 : 0xff5a5a;
  l->data = night ? 0x5c8fd0 : 0x6fb4ff;
  l->sim = night ? 0x8f7cc8 : 0xb49cff;
  l->unknown = l->muted;
  l->absent = l->faint;
  l->title = f.title;
  l->item = f.item;
  l->line = f.line;
  l->big = density >= 2 ? &healthstudio_fonts_numbers_56 : f.title;
  l->huge = density >= 2 ? &healthstudio_fonts_numbers_96 : f.code;
}

uint32_t level_color(const Look& l, int level) {
  switch (level) {
    case kLvlOk: return l.ok;
    case kLvlInfo: return l.info;
    case kLvlWarn: return l.warn;
    case kLvlCrit: return l.crit;
    case kLvlAbsent: return l.absent;
    default: return l.unknown;
  }
}

uint32_t quality_color(const Look& l, int q) {
  switch (q) {
    case kQualLive: return l.ok;
    case kQualEstimated: return l.info;
    case kQualSimulated: return l.sim;
    case kQualStale: return l.warn;
    case kQualUnsupported: return l.absent;
    default: return l.muted;
  }
}

lv_obj_t* rect(lv_obj_t* parent, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color, int32_t radius,
               lv_opa_t opa) {
  lv_obj_t* o = lv_obj_create(parent);
  if (!o) return NULL;
  lv_obj_remove_style_all(o);
  lv_obj_set_scrollable(o, false);
  lv_obj_set_clickable(o, false);
  lv_obj_set_pos(o, x, y);
  lv_obj_set_size(o, w, h);
  lv_obj_set_style_bg_color(o, lv_color_hex(color), 0);
  lv_obj_set_style_bg_opa(o, opa, 0);
  lv_obj_set_style_radius(o, radius, 0);
  return o;
}

lv_obj_t* text(lv_obj_t* parent, const lv_font_t* font, uint32_t color, int32_t x, int32_t y, int32_t w,
               lv_text_align_t align, const char* initial) {
  lv_obj_t* t = lv_label_create(parent);
  if (!t) return NULL;
  lv_obj_remove_style_all(t);
  lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
  lv_obj_set_style_text_font(t, font, 0);
  lv_obj_set_style_text_color(t, lv_color_hex(color), 0);
  lv_obj_set_style_text_align(t, align, 0);
  lv_obj_set_pos(t, x, y);
  lv_obj_set_width(t, w);
  lv_obj_set_height(t, lv_font_get_line_height(font));
  lv_label_set_text(t, initial ? initial : "");
  return t;
}

lv_obj_t* para(lv_obj_t* parent, const lv_font_t* font, uint32_t color, int32_t x, int32_t y, int32_t w,
               int lines) {
  lv_obj_t* t = text(parent, font, color, x, y, w);
  if (!t) return NULL;
  lv_label_set_long_mode(t, LV_LABEL_LONG_WRAP);
  lv_obj_set_height(t, lv_font_get_line_height(font) * lines);
  lv_obj_set_style_text_line_space(t, 0, 0);
  return t;
}

void set_text(lv_obj_t* label, const char* s) {
  if (!label) return;
  const char* now = lv_label_get_text(label);
  if (now && s && !strcmp(now, s)) return;
  lv_label_set_text(label, s ? s : "");
}

void set_text_color(lv_obj_t* label, uint32_t color) {
  if (!label) return;
  if (lv_color_to_u32(lv_obj_get_style_text_color(label, LV_PART_MAIN)) == (color | 0xFF000000u)) return;
  lv_obj_set_style_text_color(label, lv_color_hex(color), 0);
}

void set_bg(lv_obj_t* obj, uint32_t color) {
  if (!obj) return;
  if (lv_color_to_u32(lv_obj_get_style_bg_color(obj, LV_PART_MAIN)) == (color | 0xFF000000u)) return;
  lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
}

void set_border(lv_obj_t* obj, uint32_t color, int32_t width) {
  if (!obj) return;
  if (lv_obj_get_style_border_width(obj, LV_PART_MAIN) != width) lv_obj_set_style_border_width(obj, width, 0);
  if (lv_color_to_u32(lv_obj_get_style_border_color(obj, LV_PART_MAIN)) != (color | 0xFF000000u))
    lv_obj_set_style_border_color(obj, lv_color_hex(color), 0);
  lv_obj_set_style_border_opa(obj, LV_OPA_COVER, 0);
}

void set_visible(lv_obj_t* obj, bool visible) {
  if (!obj) return;
  if (lv_obj_is_hidden(obj) == visible) lv_obj_set_hidden(obj, !visible);
}

void set_width(lv_obj_t* obj, int32_t w) {
  if (obj && lv_obj_get_style_width(obj, LV_PART_MAIN) != w) lv_obj_set_width(obj, w);
}

}  // namespace hs
