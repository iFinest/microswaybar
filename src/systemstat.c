// systemstat.c (systemstat.h implementation) - microswaybar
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

#include "systemstat.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "types.h"

i16 get_logical_cores() {
    i16 cores = (i16)(sysconf(_SC_NPROCESSORS_ONLN));
    if (cores < 1) {
        perror("sysconf");
        return 1;
    }
    return cores;
}

int read_cpu_stats(cpu_stats *stats, FILE *fp) {
    int fields =
        fscanf(fp,
               "cpu %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64
               " %" SCNu64 " %" SCNu64 " %" SCNu64,
               &stats->user, &stats->nice, &stats->system, &stats->idle,
               &stats->iowait, &stats->irq, &stats->softirq, &stats->steal);

    return (fields == 8) ? 0 : -1;
}

f64 get_cpu_usage(const cpu_stats *prev, const cpu_stats *curr) {
    u64 prev_idle = prev->idle + prev->iowait;
    u64 curr_idle = curr->idle + curr->iowait;

    u64 prev_non_idle = prev->user + prev->nice + prev->system + prev->irq +
                        prev->softirq + prev->steal;
    u64 curr_non_idle = curr->user + curr->nice + curr->system + curr->irq +
                        curr->softirq + curr->steal;

    u64 prev_total = prev_idle + prev_non_idle;
    u64 curr_total = curr_idle + curr_non_idle;

    u64 total_diff = curr_total - prev_total;
    u64 idle_diff = curr_idle - prev_idle;

    if (total_diff == 0)
        return 0.0;

    return (f64)(total_diff - idle_diff) / (f64)total_diff * 100.0;
}

int get_load_avg(f64 *mins1, f64 *mins5, f64 *mins15, FILE *fp, int16_t cores) {
    int parsed = fscanf(fp, "%lf %lf %lf", mins1, mins5, mins15);

    if (parsed != 3)
        return -1;
    if (cores <= 0)
        return -1;

    *mins1 *= 100.0 / cores;
    *mins5 *= 100.0 / cores;
    *mins15 *= 100.0 / cores;

    return 0;
}

umax get_mem_total(FILE *fp) {
    char line[256];
    umax total_kb = 0;
    bool found_total = false;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "MemTotal: %" SCNuMAX " kB", &total_kb) == 1) {
            found_total = true;
        }
        if (found_total) {
            break;
        }
    }

    if (!found_total) {
        return 0;
    }

    return total_kb;
}

umax get_mem_used(FILE *fp) {
    char line[256];
    umax total_kb = 0;
    umax avail_kb = 0;
    bool found_total = false;
    bool found_avail = false;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "MemTotal: %" SCNuMAX " kB", &total_kb) == 1) {
            found_total = true;
        } else if (sscanf(line, "MemAvailable: %" SCNuMAX " kB", &avail_kb) ==
                   1) {
            found_avail = true;
        }

        if (found_total && found_avail) {
            break;
        }
    }

    if (!found_total || !found_avail) {
        return 0;
    }

    return total_kb > avail_kb ? total_kb - avail_kb : 0;
}

umax get_mem_total_mib(FILE *fp) { return get_mem_total(fp) / 1024; }

umax get_mem_used_mib(FILE *fp) { return get_mem_used(fp) / 1024; }

u8f get_amdgpu_usage(FILE *fp) {
    char line[32];

    if (!fp || !fgets(line, sizeof(line), fp)) {
        return -1;
    }

    char *endptr;
    long value = strtol(line, &endptr, 10);

    if (endptr == line || value < 0 || value > 100) {
        return -1;
    }

    return (int_fast8_t)value;
}
