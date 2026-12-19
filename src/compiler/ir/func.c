#include "common/list.h"
#include "module.h"
#include "func.h"
#include "bb.h"

velo_ir_func_t *velo_ir_func_new(velo_ir_module_t *module, const char *name, velo_ir_type_t return_type) {
    velo_ir_func_t *func = velo_ir_module_alloc_func(module);
    if(!func) {
        return NULL;
    }
    func->return_type = return_type;
    func->module = module;
    func->name = name;
    return func;
err:
    return NULL;
}

velo_ir_bb_t *velo_ir_func_alloc_bb(velo_ir_func_t *func) {
    velo_ir_bb_t *bb = velo_aa_calloc(func->module->allocator, 1, sizeof(velo_ir_bb_t));
    if(!bb) {
        return NULL;
    }
    velo_list_append(func->bb_first, func->bb_last, bb);
    bb->index = func->bb_counter++;
    return bb;
}
