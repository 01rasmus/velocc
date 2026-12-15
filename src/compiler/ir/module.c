#include <stdlib.h>
#include <string.h>
#include "common/arr.h"
#include "module.h"
#include "compiler/ir/ins.h"
#include "func.h"
#include "reg.h"
#include "bb.h"

velo_ir_module_t *velo_ir_module_new() {
    velo_ir_module_t *mod = malloc(sizeof(velo_ir_module_t));
    if(mod) {
        memset(mod, 0, sizeof(velo_ir_module_t));
    }
    return mod;
}

/**
 * allocation functions
 */
velo_ir_func_t *velo_ir_module_alloc_func(velo_ir_module_t *module) {
    velo_ir_func_t *fn = calloc(1, sizeof(velo_ir_func_t));
    if(!fn) {
        goto err;
    }

    if(!velo_arr_push(module->functions, fn)) {
        goto err;
    }
    
    return fn;
err:
    free(fn);
    return NULL;
}

velo_ir_bb_t *velo_ir_module_alloc_bb(velo_ir_module_t *module) {
    velo_ir_bb_t *bb = calloc(1, sizeof(velo_ir_bb_t));
    if(!bb) {
        goto err;
    }

    if(!velo_arr_push(module->basic_blocks, bb)) {
        goto err;
    }
    
    bb->index = velo_arr_len(module->basic_blocks) - 1;
    return bb;
err:
    free(bb);
    return NULL;
}

velo_ir_reg_t *velo_ir_module_alloc_reg(velo_ir_module_t *module) {
    velo_ir_reg_t *reg = calloc(1, sizeof(velo_ir_reg_t));
    if(!reg) {
        goto err;
    }

    if(!velo_arr_push(module->registers, reg)) {
        goto err;
    }

    reg->module = module;
    reg->index = velo_arr_len(module->registers) - 1;
    return reg;
err:
    free(reg);
    return NULL;
}

static inline void free_instructions(velo_ir_ins_t *instruction) {
    switch(instruction->type) {
        case VELO_IR_INS_CALL: {
            velo_arr_free(instruction->call.args);
            break;
        }
        case VELO_IR_INS_JUMP: {
            velo_arr_free(instruction->jump.args);
            break;
        }
        case VELO_IR_INS_BRANCH: {
            velo_arr_free(instruction->branch.if_false_args);
            velo_arr_free(instruction->branch.if_true_args);
            break;
        }
        default:
            break;
    }
}

/**
 * frees all of the internal objects as well
 */
void velo_ir_module_free(velo_ir_module_t *module) {
    if(!module) {
        return;
    }

    for(size_t i = 0; i < velo_arr_len(module->functions); i++) {
        free(module->functions[i]);
    }
    for(size_t i = 0; i < velo_arr_len(module->basic_blocks); i++) {
        free_instructions(module->basic_blocks[i]->instructions);
        velo_arr_free(module->basic_blocks[i]->arg_ins_indices);
        velo_arr_free(module->basic_blocks[i]->instructions);
        free(module->basic_blocks[i]);
    }
    for(size_t i = 0; i < velo_arr_len(module->registers); i++) {
        free(module->registers[i]);
    }

    velo_arr_free(module->functions);
    velo_arr_free(module->basic_blocks);
    velo_arr_free(module->registers);
    free(module);
}
