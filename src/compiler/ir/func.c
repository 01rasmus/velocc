#include "common/arr.h"
#include "module.h"
#include "func.h"

velo_ir_func_t *velo_ir_func_new(velo_ir_module_t *module, const char *name, velo_ir_type_t return_type) {
    char *cpy = NULL;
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
