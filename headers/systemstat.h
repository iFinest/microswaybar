// SPDX-License-Identifier: GPL-3.0-or-later
// systemstat.h - microswaybar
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

#ifndef SYSTEMSTAT_H_
#define SYSTEMSTAT_H_

#include "types.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

i16  get_logical_cores();
int  read_cpu_stats(cpu_stats *stats, FILE *fp);
f64  get_cpu_usage(const cpu_stats *prev, const cpu_stats *curr);
int  get_load_avg(f64 *mins1, f64 *mins5, f64 *mins15, FILE *fp, i16 cores);
umax get_mem_total(FILE *fp);
umax get_mem_used(FILE *fp);
umax get_mem_total_mib(FILE *fp);
umax get_mem_used_mib(FILE *fp);
i8f  get_amdgpu_usage(FILE *fp);

#endif // SYSTEMSTAT_H_
