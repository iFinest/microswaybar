// SPDX-License-Identifier: GPL-3.0-or-later
// types.h - microswaybar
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

#ifndef TYPES_H_
#define TYPES_H_

#include <stdint.h>

typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;
typedef uintmax_t umax;

typedef uint_fast8_t  u8f;
typedef uint_fast16_t u16f;
typedef uint_fast32_t u32f;

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;
typedef intmax_t imax;

typedef int_fast8_t  i8f;
typedef int_fast16_t i16f;
typedef int_fast32_t i32f;

typedef float  f32;
typedef double f64;

typedef struct {
    u64 user;
    u64 nice;
    u64 system;
    u64 idle;
    u64 iowait;
    u64 irq;
    u64 softirq;
    u64 steal;
} cpu_stats;

typedef struct {
    u16 hue;
    u8  saturation;
    u8  value;
} colorhsv;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
} colorrgb;

typedef struct {
    colorhsv colorhsv;
    f64      alpha;
} colorsequence_point;

#endif // TYPES_H_
