#include "ins.h"
#include "common/arr.h"

const velo_ir_reg_t **velo_ir_ins_copy_args(const velo_ir_reg_t **args, size_t count) {
    const velo_ir_reg_t **args_cpy = NULL;
    for(size_t i = 0; i < count; i++) {
        if(!velo_arr_push(args_cpy, args[i])) {
            goto err;
        }
    }
    return args_cpy;
err:
    velo_arr_free(args_cpy);
    return NULL;
}
