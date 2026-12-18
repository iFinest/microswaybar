// out.c (out.h implementation) - microswaybar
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

#include "out.h"

#include "types.h"

#include <errno.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

#define NOSEPARATOR_JSON "\"separator\":false,\"separator_block_width\":0"
#define BLOCK_TXT(txt)   "{\"full_text\":\"" txt "\"," NOSEPARATOR_JSON "},"
#define BLOCK_COL(fmt)   "{\"full_text\":\"" fmt "\",\"color\":\"%s\"," NOSEPARATOR_JSON "},"

ssize_t write_all(int fd, const void *voidp_buf, size_t len) {
    const char *buf     = voidp_buf;
    size_t      written = 0;

    while (written < len) {
        ssize_t n = write(fd, buf + written, len - written);

        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }

        if (n == 0) {
            errno = EIO;
            return -1;
        }

        written += (size_t)n;
    }

    return (ssize_t)written;
}

bool write_header(void) {
    const char header[] = "{\"version\":1}\n[\n";

    return write_all(STDOUT_FILENO, header, sizeof(header) - 1) == sizeof(header) - 1;
}

void update_out(f64 cpu, const char *cpu_color, f64 loads_1min, const char *loads_1min_color, f64 loads_5min,
                const char *loads_5min_color, f64 loads_15min, const char *loads_15min_color,
                f64 short_loads_trend, const char *short_loads_trend_color, f64 medium_loads_trend,
                const char *medium_loads_trend_color, i8f gpu, const char *gpu_color, umax mem,
                f64 mem_percent, const char *mem_color, const char *time_str, const char *time_short_str) {
    static bool first = true;
    char        buf[2048];

    int len = snprintf(buf, sizeof(buf),
                       "%s["                                                     // start
                       BLOCK_TXT("|CPU ") BLOCK_COL("%.1f%%")                    // cpu
                       BLOCK_TXT("|LOAD Avgs ")                                  // load label
                       BLOCK_COL("%.3f ") BLOCK_COL("%.3f ") BLOCK_COL("%.3f ")  // avgs
                       BLOCK_TXT("Ratios ") BLOCK_COL("%.2f ") BLOCK_COL("%.2f") // ratios
                       BLOCK_TXT("|GPU ") BLOCK_COL("%" PRIdFAST8 "%%")          // gpu
                       BLOCK_TXT("|MEM ")                                        // mem title
                       BLOCK_COL("%" PRIuMAX "M ") BLOCK_COL("%.1f%%")           // mem
                       BLOCK_TXT("|")                                            // time separator
                       "{\"full_text\":\"%s\",\"short_text\":"                   // time
                       "\"%s\"," NOSEPARATOR_JSON "}]",                          // time + end
                       first ? "" : ",\n", cpu, cpu_color, loads_1min, loads_1min_color, loads_5min,
                       loads_5min_color, loads_15min, loads_15min_color, short_loads_trend,
                       short_loads_trend_color, medium_loads_trend, medium_loads_trend_color, gpu, gpu_color,
                       mem, mem_color, mem_percent, mem_color, time_str, time_short_str);

    if (len < 0 || (size_t)len >= sizeof(buf))
        return;

    if (write_all(STDOUT_FILENO, buf, (size_t)len) == len)
        first = false;
}
