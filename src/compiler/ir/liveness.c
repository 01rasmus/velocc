#include <stddef.h>
#include <stdlib.h>
#include "common/btree.h"
#include "liveness.h"
#include "module.h"
#include "func.h"
#include "ins.h"
#include "bb.h"

typedef struct reg_accumulation_t {
    velo_ir_reg_t **used_registers;         //the registers a basic block uses, but doesnt define itself(they come from another block)
    velo_ir_reg_t **defined_registers;      //the registers a basic block defines itself
} reg_accumulation_t;

static int _reg_cmpr(const void *a, const void *b) {
    velo_ir_reg_t *lhs = *(velo_ir_reg_t **)a;
    velo_ir_reg_t *rhs = *(velo_ir_reg_t **)b;
    if(lhs->id > rhs->id) {
        return 1;
    }
    if(lhs->id < rhs->id) {
        return -1;
    }
    return 0;
}

static void _accumulate(const velo_ir_ins_t *ins, velo_ir_reg_t *def_reg, velo_ir_reg_t *const *used_regs, size_t used_regs_n, void *user) {
    reg_accumulation_t *accum = user;
    if(def_reg) {
        velo_btree_ins(accum->defined_registers, &def_reg, _reg_cmpr);
    }
    
    for(size_t i = 0; i < used_regs_n; i++) {
        if(velo_btree_find(accum->defined_registers, &used_regs[i], _reg_cmpr)) {
            continue;
        }
        velo_btree_ins(accum->used_registers, &used_regs[i], _reg_cmpr);
    }
}

int32_t velo_ir_calculate_bb_register_uses_and_defs(velo_ir_bb_t *bb) {
    reg_accumulation_t counts = {0};

    //accumulate unique defined and used registers
    for(velo_ir_ins_t *ins = bb->ins_first; ins; ins = ins->next) {
        velo_ir_ins_enumerate_registers(ins, _accumulate, &counts);
    }

    //copy to the bb
    if(bb->liveness.def_reg) {
        free(bb->liveness.def_reg);
    }
    if(bb->liveness.used_reg) {
        free(bb->liveness.used_reg);
    }

    bb->liveness.def_reg_n = velo_btree_len(counts.defined_registers);
    bb->liveness.def_reg = calloc(bb->liveness.def_reg_n, sizeof(velo_ir_reg_t *));
    for(size_t i = 0; i < bb->liveness.def_reg_n; i++) {
        bb->liveness.def_reg[i] = counts.defined_registers[i];
    }
    bb->liveness.used_reg_n = velo_btree_len(counts.used_registers);
    bb->liveness.used_reg = calloc(bb->liveness.used_reg_n, sizeof(velo_ir_reg_t *));
    for(size_t i = 0; i < bb->liveness.used_reg_n; i++) {
        bb->liveness.used_reg[i] = counts.used_registers[i];
    } 

    //reset the live in/out
    if(bb->liveness.live_in) {
        velo_btree_free(bb->liveness.live_in);
        bb->liveness.live_in = NULL;
    }
    if(bb->liveness.live_out) {
        velo_btree_free(bb->liveness.live_out);
        bb->liveness.live_out = NULL;
    }
    
    //free binary trees
    velo_btree_free(counts.defined_registers);
    velo_btree_free(counts.used_registers);
    return 1;
}

static void _propogate(velo_ir_bb_t *bb, velo_ir_reg_t *reg) {

    //check if we reached the block that defined the register we are propogating.
    //if we did, we stop.
    if(bsearch(&reg, bb->liveness.def_reg, bb->liveness.def_reg_n, sizeof(velo_ir_reg_t *), _reg_cmpr)) {
        return;
    }

    //otherwise that means that the register needs to be used as an input
    //for this block, because its definition is further down the graph.
    if(velo_btree_find(bb->liveness.live_in, &reg, _reg_cmpr)) {
        return;
    }
    velo_btree_ins(bb->liveness.live_in, &reg, _reg_cmpr);

    //continue doing this for all the blocks that preceeds this block.
    //we need to continue until we find the block where the register is defined in.
    for(velo_ir_bb_predecessor_t *pred = bb->pred_first; pred; pred = pred->next) {
        if(velo_btree_find(pred->src->liveness.live_out, &reg, _reg_cmpr)) {
            continue;
        }
        
        velo_btree_ins(pred->src->liveness.live_out, &reg, _reg_cmpr); // <- here we add it as an out parameter
        _propogate(pred->src, reg); // <- and here we continue searching recursively for the block that defined it
    }
}

int32_t velo_ir_calculate_liveness(velo_ir_module_t *module) {
    int32_t res = 1;
    for(velo_ir_func_t *func = module->fn_first; func; func = func->next) {

        //calculate used and defined registers
        for(velo_ir_bb_t *bb = func->bb_first; bb; bb = bb->next) {
            res = velo_ir_calculate_bb_register_uses_and_defs(bb);
            if(!res) {
                goto cleanup;
            }
        }

        //for each block, we propogate its used registers down to 
        //all of its predecessors.
        for(velo_ir_bb_t *bb = func->bb_first; bb; bb = bb->next) {
            for(size_t i = 0; i < bb->liveness.used_reg_n; i++) {
                _propogate(bb, bb->liveness.used_reg[i]);
            }
        }
    }
cleanup:
    return res;
}
