#include "time_utils.h"

#include <time.h>

uint32_t get_now_ts(void) {
    time_t now = time(NULL);
    return (uint32_t)now;
}

void ts_to_string(uint32_t ts, char *out, size_t out_size) {
    if (!out || out_size == 0) return;

    time_t t = (time_t)ts;
    struct tm *tm_info = localtime(&t);
    if (!tm_info) {
        out[0] = '\0';
        return;
    }

    strftime(out, out_size, "%Y-%m-%d %H:%M:%S", tm_info);
}