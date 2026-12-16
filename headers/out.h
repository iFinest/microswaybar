// out.h - microswaybar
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

#ifndef OUT_H_
#define OUT_H_

#include <errno.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

ssize_t write_all(int fd, const void *voidp_buf, size_t len);
bool write_header(void);
void update_out(double cpu, const char *cpu_color, double loads_1min,
                const char *loads_1min_color, double loads_5min,
                const char *loads_5min_color, double loads_15min,
                const char *loads_15min_color, double short_loads_trend,
                const char *short_loads_trend_color, double medium_loads_trend,
                const char *medium_loads_trend_color, int_fast8_t gpu,
                const char *gpu_color, uintmax_t mem, double mem_percent,
                const char *mem_color, const char *time_str,
                const char *time_short_str);

#endif // OUT_H_
