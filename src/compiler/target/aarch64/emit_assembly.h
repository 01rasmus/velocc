#pragma once
#include <stdint.h>
#include "compiler/target/target.h"

int32_t velo_target_aarch64_emit_assembly(FILE *f, velo_ir_t *ir, const velo_target_t *target);