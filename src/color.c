// color.c (color.h implementation) - microswaybar
// Copyright (C) 2026 iFinest
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "color.h"

#include <math.h>
#include <stdint.h>

const colorsequence_point cpu_colorsequence[] = {{{120, 100, 100}, 0.0},
                                                 {{0, 100, 100}, 1.0}};
const size_t cpu_colorsequence_count =
    sizeof(cpu_colorsequence) / sizeof(cpu_colorsequence[0]);

const colorsequence_point loads_trend_colorsequence[] = {{{190, 100, 100}, 0.0},
                                                         {{190, 25, 100}, 0.4},
                                                         {{120, 0, 100}, 0.5},
                                                         {{40, 22, 100}, 0.6},
                                                         {{40, 80, 100}, 1.0}};

const size_t loads_trend_colorsequence_count =
    sizeof(loads_trend_colorsequence) / sizeof(loads_trend_colorsequence[0]);

const colorsequence_point loads_xmin_colorsequence[] = {
    {{180, 100, 100}, 0.0}, {{120, 100, 100}, 0.14}, {{90, 60, 100}, 0.3},
    {{40, 60, 100}, 0.5},   {{30, 100, 100}, 0.8},   {{0, 100, 100}, 1.0}};

const size_t loads_xmin_colorsequence_count =
    sizeof(loads_xmin_colorsequence) / sizeof(loads_xmin_colorsequence[0]);

const colorsequence_point gpu_colorsequence[] = {{{120, 100, 100}, 0.0},
                                                 {{0, 100, 100}, 1.0}};

const size_t gpu_colorsequence_count =
    sizeof(gpu_colorsequence) / sizeof(gpu_colorsequence[0]);

const colorsequence_point mem_colorsequence[] = {{{0, 0, 100}, 0.0},
                                                 {{0, 0, 100}, 0.5},
                                                 {{40, 60, 100}, 0.75},
                                                 {{20, 100, 100}, 0.95},
                                                 {{0, 100, 100}, 1.0}};

const size_t mem_colorsequence_count =
    sizeof(mem_colorsequence) / sizeof(mem_colorsequence[0]);

void lerp_colorhsv(colorhsv *new, colorhsv original, colorhsv target,
                   f64 alpha) {
    if (alpha < 0.0)
        alpha = 0.0;
    if (alpha > 1.0)
        alpha = 1.0;

    int delta = ((i32)target.hue - (i32)original.hue + 540) % 360 - 180;

    new->hue = (u16)(((i32)original.hue + (i32)(delta * alpha) + 360) % 360);

    new->saturation =
        (u8)(original.saturation +
             ((f64)target.saturation - original.saturation) * alpha);

    new->value =
        (u8)(original.value + ((f64)target.value - original.value) * alpha);
}

void get_color_from_sequence(colorhsv *point,
                             const colorsequence_point sequence[], size_t count,
                             f64 alpha) {
    if (!point || !sequence || count == 0)
        return;

    if (alpha <= sequence[0].alpha) {
        *point = sequence[0].colorhsv;
        return;
    }

    if (alpha >= sequence[count - 1].alpha) {
        *point = sequence[count - 1].colorhsv;
        return;
    }

    for (size_t i = 1; i < count; ++i) {
        if (alpha <= sequence[i].alpha) {
            const colorsequence_point *from = &sequence[i - 1];
            const colorsequence_point *to = &sequence[i];

            f64 t = (alpha - from->alpha) / (to->alpha - from->alpha);

            lerp_colorhsv(point, from->colorhsv, to->colorhsv, t);
            return;
        }
    }
}

static inline char hex_digit(u8 v) { return v < 10 ? '0' + v : 'a' + (v - 10); }

void colorhsv_to_colorrgb(colorhsv c, colorrgb *out) {
    u8 r, g, b;

    if (c.saturation > 100)
        c.saturation = 100;

    if (c.value > 100)
        c.value = 100;

    if (c.saturation == 0) {
        r = g = b = (u8)((c.value * 255u + 50u) / 100u);
    } else {
        u32 h = (u32)c.hue;
        if (h >= 360)
            h %= 360;

        u32 region = h / 60u;
        u32 rem = h - region * 60u;
        u32 rem255 = (rem * 255u) / 60u;

        u32 v = ((u32)c.value * 255u + 50u) / 100u;
        u32 s = ((u32)c.saturation * 255u + 50u) / 100u;

        u32 vs = v * s;          // reuse
        u32 p = v - (vs / 255u); // v*(255-s)/255 == v - v*s/255
        u32 q = v - (vs * rem255) / (255u * 255u);
        u32 t = v - (vs * (255u - rem255)) / (255u * 255u);

        switch (region) {
        case 0:
            r = (u8)v;
            g = (u8)t;
            b = (u8)p;
            break;
        case 1:
            r = (u8)q;
            g = (u8)v;
            b = (u8)p;
            break;
        case 2:
            r = (u8)p;
            g = (u8)v;
            b = (u8)t;
            break;
        case 3:
            r = (u8)p;
            g = (u8)q;
            b = (u8)v;
            break;
        case 4:
            r = (u8)t;
            g = (u8)p;
            b = (u8)v;
            break;
        default:
            r = (u8)v;
            g = (u8)p;
            b = (u8)q;
            break;
        }
    }

    *out = (colorrgb){.r = r, .g = g, .b = b};
}

void colorrgb_to_hexstring(colorrgb original, u8 alpha, char out[10]) {
    out[0] = '#';
    out[1] = hex_digit(original.r >> 4);
    out[2] = hex_digit(original.r & 0xF);
    out[3] = hex_digit(original.g >> 4);
    out[4] = hex_digit(original.g & 0xF);
    out[5] = hex_digit(original.b >> 4);
    out[6] = hex_digit(original.b & 0xF);
    out[7] = hex_digit(alpha >> 4);
    out[8] = hex_digit(alpha & 0xF);
    out[9] = '\0';
}

void colorhsv_to_hexstring(colorhsv original, u8 alpha, char out[10]) {
    colorrgb rgb;
    colorhsv_to_colorrgb(original, &rgb);
    colorrgb_to_hexstring(rgb, alpha, out);
}
