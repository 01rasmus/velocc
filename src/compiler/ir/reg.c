#include "module.h"
#include "func.h"
#include "reg.h"
#include "bb.h"

velo_ir_reg_t *velo_ir_reg_new(const velo_ir_bb_t *bb, velo_ir_type_t type) {
    velo_ir_reg_t *reg = velo_ir_module_alloc_reg(bb->func->module);
    if(!reg) {
        return NULL;
    }
    reg->phys_reg = -1;
    reg->type = type;
    return reg;
}

uint64_t velo_ir_reg_id(const velo_ir_reg_t *reg) {
    return reg->id;
}
