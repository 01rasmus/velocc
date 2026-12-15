#include "common/arr.h"
#include "module.h"
#include "func.h"

velo_ir_func_t *velo_ir_func_new(velo_ir_module_t *module, const char *name) {
    char *cpy = NULL;
    velo_ir_func_t *func = velo_ir_module_alloc_func(module);
    if(!func) {
        return NULL;
    }
    func->module = module;
    func->name = name;
    return func;
err:
    return NULL;
}
