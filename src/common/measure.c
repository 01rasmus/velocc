#include "measure.h"
#include "log.h"

#if defined(__unix__)
#include <bits/time.h>
#include <time.h>

static double _velo_time_now() {
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return ((double)(time.tv_sec) + (double)(time.tv_nsec) / 1e9) * 1000.0;
}
#elif defined(__WIN32)
#include <windows.h>
#include <winnt.h>

static double _velo_time_now() {
    LARGE_INTEGER freq;
    LARGE_INTEGER time;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&time);
    return ((double)time.QuadPart / (double)freq.QuadPart) * 1000.0;
}
#endif

const char *_measurement_name(velo_measurement_t measurement) {
    switch(measurement) {
        case VELO_MEASUREMENT_FILE_LOAD: return "file load";
        case VELO_MEASUREMENT_TOKENIZATION: return "tokenization";
        case VELO_MEASUREMENT_IR_CONSTRUCTION: return "ir construction";
        case VELO_MEASUREMENT_IR_LIVENESS: return "ir liveness";
        case VELO_MEASUREMENT_REGISTER_ALLOC: return "register alloc";
        case VELO_MEASUREMENT_ASSEMBLY_EMISSION: return "assembly emission";
        case VELO_MEASUREMENT_LLVM_IR_EMISSION: return "llvm ir emission";

        case VELO_MEASUREMENT_COUNT:
        default:
            break;
    }
    return "unknown";
}

static void _fill(size_t start, size_t end) {
    for(size_t i = start; i < end; i++) {
        fputc(' ', stderr);
    }
}

void velo_measure_start(velo_measurements_t *measurements, velo_measurement_t measurement) {
    measurements->measure_start_points[measurement] = _velo_time_now();
    measurements->measurements_used[measurement] = 1;
}

void velo_measure_stop(velo_measurements_t *measurements, velo_measurement_t measurement) {
    double time_elapsed = _velo_time_now() - measurements->measure_start_points[measurement];
    measurements->measurement_totals[measurement] += time_elapsed;
}

void velo_measurements_print(velo_measurements_t *measurements) {

    //first find the last measurement index
    size_t last = 0;
    for(size_t i = 0; i < VELO_MEASUREMENT_COUNT; i++) {
        if(!measurements->measurements_used[i]) {
            continue;
        }
        last = i;
    }

    //print measurements
    fprintf(stderr, "measurements:");
    double total = 0.0;
    for(size_t i = 0; i < VELO_MEASUREMENT_COUNT; i++) {
        if(!measurements->measurements_used[i]) {
            continue;
        }
        
        const char *tree_seq = i == last ? "└─" : "├─";
        _fill(fprintf(stderr, "\n\t%s%s", tree_seq, _measurement_name(i)), 34);
        fprintf(stderr, "%f ms", measurements->measurement_totals[i]);
        
        total += measurements->measurement_totals[i];
    }
    _fill(fprintf(stderr, VELO_BOLD "\n\n\ttotal"), 35);
    fprintf(stderr, "%f ms\n" VELO_RESET, total);
}
