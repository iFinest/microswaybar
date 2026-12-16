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

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    uint64_t user;
    uint64_t nice;
    uint64_t system;
    uint64_t idle;
    uint64_t iowait;
    uint64_t irq;
    uint64_t softirq;
    uint64_t steal;
} cpu_stats_t;

int16_t get_logical_cores();
int_fast8_t read_cpu_stats(cpu_stats_t *stats, FILE *fp);
double get_cpu_usage(const cpu_stats_t *prev, const cpu_stats_t *curr);
int get_load_avg(double *mins1, double *mins5, double *mins15, FILE *fp,
                 int16_t cores);
uintmax_t get_mem_total(FILE *fp);
uintmax_t get_mem_used(FILE *fp);
uintmax_t get_mem_total_mib(FILE *fp);
uintmax_t get_mem_used_mib(FILE *fp);
int_fast8_t get_amdgpu_usage(FILE *fp);

#endif // SYSTEMSTAT_H_
