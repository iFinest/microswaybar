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

const colorsequence_point_t cpu_colorsequence[] = {{{120, 100, 100}, 0.0},
                                                   {{0, 100, 100}, 1.0}};
const size_t cpu_colorsequence_count =
    sizeof(cpu_colorsequence) / sizeof(cpu_colorsequence[0]);

const colorsequence_point_t loads_trend_colorsequence[] = {
    {{190, 100, 100}, 0.0}, {{120, 10, 100}, 0.5}, {{40, 70, 100}, 1.0}};

const size_t loads_trend_colorsequence_count =
    sizeof(loads_trend_colorsequence) / sizeof(loads_trend_colorsequence[0]);

const colorsequence_point_t loads_xmin_colorsequence[] = {
    {{180, 100, 100}, 0.0}, {{120, 100, 100}, 0.17}, {{90, 60, 100}, 0.3},
    {{40, 60, 100}, 0.5},   {{30, 100, 100}, 0.8},   {{0, 100, 100}, 1.0}};

const size_t loads_xmin_colorsequence_count =
    sizeof(loads_xmin_colorsequence) / sizeof(loads_xmin_colorsequence[0]);

const colorsequence_point_t gpu_colorsequence[] = {{{120, 100, 100}, 0.0},
                                                   {{0, 100, 100}, 1.0}};

const size_t gpu_colorsequence_count =
    sizeof(gpu_colorsequence) / sizeof(gpu_colorsequence[0]);

const colorsequence_point_t mem_colorsequence[] = {{{0, 0, 100}, 0.0},
                                                   {{40, 60, 100}, 0.75},
                                                   {{20, 100, 100}, 0.95},
                                                   {{0, 100, 100}, 1.0}};

const size_t mem_colorsequence_count =
    sizeof(mem_colorsequence) / sizeof(mem_colorsequence[0]);

void lerp_colorhsv(colorhsv_t *new, colorhsv_t original, colorhsv_t target,
                   double alpha) {
    if (alpha < 0.0)
        alpha = 0.0;
    if (alpha > 1.0)
        alpha = 1.0;

    int delta = ((int32_t)target.hue - (int32_t)original.hue + 540) % 360 - 180;

    new->hue =
        (uint16_t)(((int32_t)original.hue + (int32_t)(delta * alpha) + 360) %
                   360);

    new->saturation =
        (uint8_t)(original.saturation +
                  ((double)target.saturation - original.saturation) * alpha);

    new->value = (uint8_t)(original.value +
                           ((double)target.value - original.value) * alpha);
}

void get_color_from_sequence(colorhsv_t *point,
                             const colorsequence_point_t sequence[],
                             size_t count, double alpha) {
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
            const colorsequence_point_t *from = &sequence[i - 1];
            const colorsequence_point_t *to = &sequence[i];

            double t = (alpha - from->alpha) / (to->alpha - from->alpha);

            lerp_colorhsv(point, from->colorhsv, to->colorhsv, t);
            return;
        }
    }
}

static inline char hex_digit(uint8_t v) {
    return v < 10 ? '0' + v : 'a' + (v - 10);
}

void colorhsv_to_hexstring(colorhsv_t c, uint8_t alpha, char out[10]) {
    uint8_t r, g, b;

    if (c.saturation > 100)
        c.saturation = 100;

    if (c.value > 100)
        c.value = 100;

    if (c.saturation == 0) {
        r = g = b = (uint8_t)((c.value * 255u + 50u) / 100u);
    } else {
        uint32_t h = (uint32_t)c.hue;
        if (h >= 360)
            h %= 360;

        uint32_t region = h / 60u;
        uint32_t rem = h - region * 60u;
        uint32_t rem255 = (rem * 255u) / 60u;

        uint32_t v = ((uint32_t)c.value * 255u + 50u) / 100u;
        uint32_t s = ((uint32_t)c.saturation * 255u + 50u) / 100u;

        uint32_t vs = v * s;          // reuse
        uint32_t p = v - (vs / 255u); // v*(255-s)/255 == v - v*s/255
        uint32_t q = v - (vs * rem255) / (255u * 255u);
        uint32_t t = v - (vs * (255u - rem255)) / (255u * 255u);

        switch (region) {
        case 0:
            r = (uint8_t)v;
            g = (uint8_t)t;
            b = (uint8_t)p;
            break;
        case 1:
            r = (uint8_t)q;
            g = (uint8_t)v;
            b = (uint8_t)p;
            break;
        case 2:
            r = (uint8_t)p;
            g = (uint8_t)v;
            b = (uint8_t)t;
            break;
        case 3:
            r = (uint8_t)p;
            g = (uint8_t)q;
            b = (uint8_t)v;
            break;
        case 4:
            r = (uint8_t)t;
            g = (uint8_t)p;
            b = (uint8_t)v;
            break;
        default:
            r = (uint8_t)v;
            g = (uint8_t)p;
            b = (uint8_t)q;
            break;
        }
    }

    out[0] = '#';
    out[1] = hex_digit(r >> 4);
    out[2] = hex_digit(r & 0xF);
    out[3] = hex_digit(g >> 4);
    out[4] = hex_digit(g & 0xF);
    out[5] = hex_digit(b >> 4);
    out[6] = hex_digit(b & 0xF);
    out[7] = hex_digit(alpha >> 4);
    out[8] = hex_digit(alpha & 0xF);
    out[9] = '\0';
}
