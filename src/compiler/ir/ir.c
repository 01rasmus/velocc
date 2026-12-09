#include <stdlib.h>
#include <string.h>
#include "common/arr.h"
#include "ins.h"
#include "ir.h"

velo_ir_t *velo_ir_new() {
    velo_ir_t *ir = malloc(sizeof(velo_ir_t));
    if(ir) {
        memset(ir, 0, sizeof(velo_ir_t));
    }
    return ir;
}

int32_t velo_ir_add_func(velo_ir_t *ir, velo_ir_func_t *function) {
    if(velo_arr_push(ir->functions, function)) {
        ir->function_count++;
        return 1;
    }
    return 0;
}

void velo_ir_free(velo_ir_t *ir) {
    if(!ir) {
        return;
    }

    for(size_t i = 0; i < ir->function_count; i++) {
        velo_ir_func_free(ir->functions[i]);
    }
    velo_arr_free(ir->functions);
    free(ir);
}

velo_ir_func_t *velo_ir_func_new(const char *name) {
    velo_ir_func_t *func = malloc(sizeof(velo_ir_func_t));
    if(!func) {
        return NULL;
    }

    *func = (velo_ir_func_t){
        .name = name,
    };

    return func;
}

velo_ir_reg_t velo_ir_func_push_ins(velo_ir_func_t *func, velo_ir_ins_t ins) {
    if(velo_arr_push(func->instructions, ins)) {
        func->instruction_count++;
        return 1;
    }
    return VELO_REG_NULL;
}

void velo_ir_func_free(velo_ir_func_t *func) {
    if(!func) {
        return;
    }

    for(size_t i = 0; i < func->instruction_count; i++) {
        velo_ir_ins_free(&func->instructions[i]);
    }
    velo_arr_free(func->instructions);
    free(func);
}