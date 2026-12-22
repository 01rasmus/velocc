#include "time.h"

#if defined(__unix__)
#include <bits/time.h>
#include <time.h>

double _velo_time_now() {
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return ((double)(time.tv_sec) + (double)(time.tv_nsec) / 1e9) * 1000.0;
}
#elif defined(__WIN32)
#include <windows.h>
#include <winnt.h>

double _velo_time_now() {
    LARGE_INTEGER freq;
    LARGE_INTEGER time;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&time);
    return ((double)time.QuadPart / (double)freq.QuadPart) * 1000.0;
}
#endif

double velo_time_now_ms() {
    return _velo_time_now();
}

double velo_timings_total(velo_timings_t timings) {
    return timings.file_load + timings.tokenization + timings.ir_construction + timings.target_emission + timings.ir_liveness + timings.register_alloc;
}
