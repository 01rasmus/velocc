#pragma once
#include <stdint.h>
#include <stdio.h>

#define VELO_TRIPLE_COUNT   2

typedef struct velo_ir_t velo_ir_t;
typedef struct velo_target_t velo_target_t;

typedef struct velo_register_t {
    int32_t needs_store;

    //overlapping register names. if only one apply, the rest are null
    const char *int64;
    const char *int32;
    const char *int16;
    const char *int8;
    const char *f32;
    const char *f64;
} velo_register_t;

typedef struct velo_target_t {
    const char *triple_identifier;

    //emitters
    int32_t (*emit_assembly)(FILE *f, velo_ir_t *ir, const velo_target_t *target);

    //registers
    const velo_register_t *registers;
    size_t register_count;
    uint32_t register_gp_lower;
    uint32_t register_gp_upper;
    uint32_t register_int_ret;
    uint32_t register_int_args_lower;
    uint32_t register_int_args_upper;
    uint32_t register_stack_ptr;
    uint32_t register_frame_ptr;
    uint32_t register_link_ptr;
} velo_target_t;

extern const velo_target_t velo_triplets[VELO_TRIPLE_COUNT];