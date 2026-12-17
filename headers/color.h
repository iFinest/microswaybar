// SPDX-License-Identifier: GPL-3.0-or-later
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

#include "types.h"

#include <stdlib.h>

extern const colorsequence_point cpu_colorsequence[];
extern const size_t              cpu_colorsequence_count;
extern const colorsequence_point loads_trend_colorsequence[];
extern const size_t              loads_trend_colorsequence_count;
extern const colorsequence_point loads_xmin_colorsequence[];
extern const size_t              loads_xmin_colorsequence_count;
extern const colorsequence_point gpu_colorsequence[];
extern const size_t              gpu_colorsequence_count;
extern const colorsequence_point mem_colorsequence[];
extern const size_t              mem_colorsequence_count;

void lerp_colorhsv(colorhsv *new, colorhsv original, colorhsv target, f64 alpha);

void get_color_from_sequence(colorhsv *point, const colorsequence_point sequence[], size_t count, f64 alpha);

void colorhsv_to_colorrgb(colorhsv original, colorrgb *out);

void colorrgb_to_hexstring(colorrgb original, u8 alpha, char out[10]);

void colorhsv_to_hexstring(colorhsv original, u8 alpha, char out[10]);

#endif // COLOR_H_
