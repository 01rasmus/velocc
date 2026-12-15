#pragma once
#include <stdint.h>
#include <stdio.h>

typedef struct velo_target_t velo_target_t;
typedef struct velo_ir_module_t velo_ir_module_t;

int32_t velo_target_emit_llvm_ir(FILE *f, velo_ir_module_t *ir_module, const velo_target_t *target);
