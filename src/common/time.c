#include <bits/time.h>
#include <time.h>
#include "time.h"

double velo_time_now_ms() {
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return ((double)(time.tv_sec) + (double)(time.tv_nsec) / 1e9) * 1000.0;
}

double velo_timings_total(velo_timings_t timings) {
    return timings.file_load + timings.tokenization + timings.ir_construction + timings.target_emission;
}
