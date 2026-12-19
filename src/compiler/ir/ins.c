#include "common/arena.h"
#include "module.h"
#include "func.h"
#include "ins.h"
#include "bb.h"

velo_ir_ins_t *velo_ir_ins_new(const velo_ir_bb_t *bb) {
    return velo_aa_calloc(bb->func->module->allocator, 1, sizeof(velo_ir_ins_t));
}

const velo_ir_reg_t **velo_ir_ins_copy_args(velo_arena_allocator_t *allocator, const velo_ir_reg_t **args, size_t count) {
    const velo_ir_reg_t **args_cpy = velo_aa_alloc(allocator, count * sizeof(*args));
    if(!args_cpy) {
        return NULL;
    }
    for(size_t i = 0; i < count; i++) {
        args_cpy[i] = args[i];
    }
    return args_cpy;
err:
    return NULL;
}
