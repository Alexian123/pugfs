#ifndef __TIME_UTILS_H
#define __TIME_UTILS_H

#include <stddef.h>
#include <stdint.h>

uint32_t get_now_ts(void);

void ts_to_string(uint32_t ts, char *out, size_t out_size);

#endif