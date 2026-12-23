#pragma once
#include <stdint.h>

typedef enum velo_measurement_t {
    VELO_MEASUREMENT_FILE_LOAD = 0,
    VELO_MEASUREMENT_TOKENIZATION,
    VELO_MEASUREMENT_IR_CONSTRUCTION,
    VELO_MEASUREMENT_IR_LIVENESS,
    VELO_MEASUREMENT_REGISTER_ALLOC,
    VELO_MEASUREMENT_LLVM_IR_EMISSION,
    VELO_MEASUREMENT_ASSEMBLY_EMISSION,
    VELO_MEASUREMENT_COUNT,
} velo_measurement_t;

typedef struct velo_measurements_t {
    double measurement_totals[VELO_MEASUREMENT_COUNT];
    double measure_start_points[VELO_MEASUREMENT_COUNT];
    int32_t measurements_used[VELO_MEASUREMENT_COUNT];
} velo_measurements_t;

void velo_measure_start(velo_measurements_t *measurements, velo_measurement_t measurement);
void velo_measure_stop(velo_measurements_t *measurements, velo_measurement_t measurement);
void velo_measurements_print(velo_measurements_t *measurements);
