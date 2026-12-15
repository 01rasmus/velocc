#pragma once
#include <stdint.h>

typedef struct velo_ir_module_t velo_ir_module_t;

velo_ir_module_t *velo_bf_compile(const char *filename, const char *content);
