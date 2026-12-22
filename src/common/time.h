#pragma once

typedef struct velo_timings_t {
    double file_load;
    double tokenization;
    double ir_construction;
    double ir_liveness;
    double register_alloc;
    double target_emission;
} velo_timings_t;

double velo_time_now_ms();
double velo_timings_total(velo_timings_t timings);
