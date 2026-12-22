#pragma once
#include <stdint.h>

typedef struct velo_ir_bb_t velo_ir_bb_t;
typedef struct velo_ir_module_t velo_ir_module_t;

int32_t velo_ir_calculate_liveness(velo_ir_module_t *module);
int32_t velo_ir_calculate_bb_register_uses_and_defs(velo_ir_bb_t *bb);
int32_t velo_ir_calculate_bb_liveness(velo_ir_bb_t *bb);
