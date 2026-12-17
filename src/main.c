// main.c - microswaybar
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
#include "localtime.h"
#include "out.h"
#include "systemstat.h"
#include "types.h"

#include <stdio.h>
#include <unistd.h>

#define GPU_CARD_FILE_INDEX "card1"

constexpr bool monitor_gpu = true;

constexpr u8 systemstat_update_interval = 3;
constexpr u8 mem_update_interval        = 1;

constexpr size_t time_buf_size = 64;

int main(void) {
    write_header();

    // open files
    FILE *stat_fp = fopen("/proc/stat", "r");
    if (!stat_fp) {
        perror("Failed to fopen /proc/stat");
        return 1;
    }
    FILE *loads_fp = fopen("/proc/loadavg", "r");
    if (!loads_fp) {
        perror("Failed to fopen /proc/loadavg");
        return -1;
    }
    FILE *meminfo_fp = fopen("/proc/meminfo", "r");
    if (!meminfo_fp) {
        perror("Failed to fopen /proc/meminfo");
        return 1;
    }
    FILE *amdgpu_busy_percent_fp;
    if (monitor_gpu) {
        amdgpu_busy_percent_fp = fopen("/sys/class/drm/" GPU_CARD_FILE_INDEX "/device/gpu_busy_percent", "r");
        if (!amdgpu_busy_percent_fp) {
            perror("Failed to fopen /sys/class/drm/card1/device/gpu_busy_percent");
            return -1;
        }
        setvbuf(amdgpu_busy_percent_fp, nullptr, _IONBF, 0);
    };
    setvbuf(stat_fp, nullptr, _IONBF, 0);
    setvbuf(loads_fp, nullptr, _IONBF, 0);
    setvbuf(meminfo_fp, nullptr, _IONBF, 0);

    // variables/init
    // cores
    i16 cores = get_logical_cores();

    // cpu
    cpu_stats cpu_stats, cpu_stats_prev;
    f64       cpu_usage;
    colorhsv  cpu_usage_color;
    char      cpu_usage_hex[10];
    read_cpu_stats(&cpu_stats_prev, stat_fp);
    cpu_stats = cpu_stats_prev;

    // loads
    f64      loads_trend_short, loads_trend_medium, loads_1min, loads_5min, loads_15min = 0.0;
    colorhsv loads_trend_short_color, loads_trend_medium_color, loads_1min_color, loads_5min_color,
        loads_15min_color;
    char loads_trend_short_hex[10], loads_trend_medium_hex[10], loads_1min_hex[10], loads_5min_hex[10],
        loads_15min_hex[10];
    get_load_avg(&loads_1min, &loads_5min, &loads_15min, loads_fp, cores);

    // gpu
    i8f      gpu_usage;
    colorhsv gpu_usage_color;
    char     gpu_usage_hex[10];
    if (monitor_gpu) {
        gpu_usage = get_amdgpu_usage(amdgpu_busy_percent_fp);
    }

    // mem
    umax     used_mem, total_mem;
    f64      mem_percent;
    colorhsv used_mem_color;
    char     used_mem_hex[10];
    total_mem   = get_mem_total_mib(meminfo_fp);
    used_mem    = get_mem_used_mib(meminfo_fp);
    mem_percent = ((f64)used_mem / (f64)total_mem) * 100.0;

    // time
    char time_buf[time_buf_size];
    char time_short_buf[time_buf_size];

    u8 count = 9, mem_count = 9;
    for (;;) {
        if (count >= systemstat_update_interval) {
            // rewind files
            rewind(stat_fp);
            rewind(loads_fp);
            if (monitor_gpu)
                rewind(amdgpu_busy_percent_fp);

            // get stats
            // cpu
            if (read_cpu_stats(&cpu_stats, stat_fp) == 0) {
                cpu_usage      = get_cpu_usage(&cpu_stats_prev, &cpu_stats);
                cpu_stats_prev = cpu_stats;
            }
            // load avgs and trends
            get_load_avg(&loads_1min, &loads_5min, &loads_15min, loads_fp, cores);
            loads_trend_short  = loads_1min / (loads_5min > 0.01 ? loads_5min : 0.01);
            loads_trend_medium = loads_5min / (loads_15min > 0.01 ? loads_15min : 0.01);
            // gpu
            if (monitor_gpu)
                gpu_usage = get_amdgpu_usage(amdgpu_busy_percent_fp);

            // get colors
            get_color_from_sequence(&cpu_usage_color, cpu_colorsequence, cpu_colorsequence_count,
                                    cpu_usage / 100.0);
            get_color_from_sequence(&loads_trend_short_color, loads_trend_colorsequence,
                                    loads_trend_colorsequence_count, loads_trend_short - 0.5);
            get_color_from_sequence(&loads_trend_medium_color, loads_trend_colorsequence,
                                    loads_trend_colorsequence_count, loads_trend_medium - 0.5);
            get_color_from_sequence(&loads_1min_color, loads_xmin_colorsequence,
                                    loads_xmin_colorsequence_count, loads_1min);
            get_color_from_sequence(&loads_5min_color, loads_xmin_colorsequence,
                                    loads_xmin_colorsequence_count, loads_5min);
            get_color_from_sequence(&loads_15min_color, loads_xmin_colorsequence,
                                    loads_xmin_colorsequence_count, loads_15min);
            if (monitor_gpu) {
                get_color_from_sequence(&gpu_usage_color, gpu_colorsequence, gpu_colorsequence_count,
                                        (f64)gpu_usage / 100.0);
            }

            // set hex colors
            colorhsv_to_hexstring(cpu_usage_color, 255u, cpu_usage_hex);
            colorhsv_to_hexstring(loads_trend_short_color, 255u, loads_trend_short_hex);
            colorhsv_to_hexstring(loads_trend_medium_color, 255u, loads_trend_medium_hex);
            colorhsv_to_hexstring(loads_1min_color, 255u, loads_1min_hex);
            colorhsv_to_hexstring(loads_5min_color, 255u, loads_5min_hex);
            colorhsv_to_hexstring(loads_15min_color, 255u, loads_15min_hex);
            if (monitor_gpu) {
                colorhsv_to_hexstring(gpu_usage_color, 255u, gpu_usage_hex);
            }

            count = 0;
        }
        if (mem_count >= mem_update_interval) {
            rewind(meminfo_fp);

            used_mem    = get_mem_used_mib(meminfo_fp);
            mem_percent = ((f64)used_mem / (f64)total_mem) * 100.0;

            get_color_from_sequence(&used_mem_color, mem_colorsequence, mem_colorsequence_count,
                                    mem_percent / 100.0);
            colorhsv_to_hexstring(used_mem_color, 255u, used_mem_hex);

            mem_count = 0;
        }
        get_local_time(time_buf, time_buf_size);
        get_local_time_short(time_short_buf, time_buf_size);

        update_out(cpu_usage, cpu_usage_hex, loads_1min, loads_1min_hex, loads_5min, loads_5min_hex,
                   loads_15min, loads_15min_hex, loads_trend_short, loads_trend_short_hex, loads_trend_medium,
                   loads_trend_medium_hex, monitor_gpu ? gpu_usage : 0,
                   monitor_gpu ? gpu_usage_hex : "#101010ff", used_mem, mem_percent, used_mem_hex, time_buf,
                   time_short_buf);

        ++count;
        ++mem_count;
        sleep(1);
    }

    return 0;
}
