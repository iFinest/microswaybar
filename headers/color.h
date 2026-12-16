// color.h - microswaybar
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

#ifndef COLOR_H_
#define COLOR_H_

#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint16_t hue;
    uint8_t saturation;
    uint8_t value;
} colorhsv_t;

typedef struct {
    colorhsv_t colorhsv;
    double alpha;
} colorsequence_point_t;

extern const colorsequence_point_t cpu_colorsequence[];
extern const size_t cpu_colorsequence_count;
extern const colorsequence_point_t loads_trend_colorsequence[];
extern const size_t loads_trend_colorsequence_count;
extern const colorsequence_point_t loads_xmin_colorsequence[];
extern const size_t loads_xmin_colorsequence_count;
extern const colorsequence_point_t gpu_colorsequence[];
extern const size_t gpu_colorsequence_count;
extern const colorsequence_point_t mem_colorsequence[];
extern const size_t mem_colorsequence_count;

void lerp_colorhsv(colorhsv_t *new, colorhsv_t original, colorhsv_t target,
                   double alpha);

void get_color_from_sequence(colorhsv_t *point,
                             const colorsequence_point_t sequence[],
                             size_t count, double alpha);

void colorhsv_to_hexstring(colorhsv_t c, uint8_t alpha, char out[10]);

#endif // COLOR_H_
