#include <stdlib.h>
#include <string.h>
#include "common/mem/list.h"
#include "common/mem/mem.h"
#include "module.h"
#include "func.h"
#include "reg.h"
#include "bb.h"

velo_ir_module_t *velo_ir_module_new() {
    velo_ir_module_t *mod = malloc(sizeof(velo_ir_module_t));
    if(!mod) {
        goto err;
    }
    memset(mod, 0, sizeof(velo_ir_module_t));
    mod->ir_mem_ctx = velo_mem_ctx_new(); //panics if it fails, no need to check
    return mod;
err:
    velo_ir_module_free(mod);
    return NULL;
}

velo_ir_func_t *velo_ir_module_alloc_func(velo_ir_module_t *module) {
    velo_ir_func_t *fn = velo_mem_calloc(module->ir_mem_ctx, 1, sizeof(velo_ir_func_t));
    if(!fn) {
        return NULL;
    }
    velo_list_append(module->fn_first, module->fn_last, fn);
    return fn;
}

velo_ir_reg_t *velo_ir_module_alloc_reg(velo_ir_module_t *module) {
    velo_ir_reg_t *reg = velo_mem_calloc(module->ir_mem_ctx, 1, sizeof(velo_ir_reg_t));
    if(!reg) {
        return NULL;
    }
    reg->id = module->reg_counter++;
    velo_list_append(module->reg_first, module->reg_last, reg);
    return reg;
}

/**
 * frees all of the internal objects as well
 */
void velo_ir_module_free(velo_ir_module_t *module) {
    if(!module) {
        return;
    }
    velo_mem_free(module->ir_mem_ctx);
    free(module);
}
