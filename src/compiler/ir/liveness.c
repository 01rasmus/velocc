#include <stddef.h>
#include <stdlib.h>
#include "liveness.h"
#include "common/mem/mem.h"
#include "module.h"
#include "func.h"
#include "ins.h"
#include "bb.h"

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
    velo_ir_bb_t *bb = user;
    if(def_reg) {
        velo_mem_vins(bb->liveness.def_reg, &def_reg, _reg_cmpr);
    }
    
    for(size_t i = 0; i < used_regs_n; i++) {
        if(velo_mem_vfind(bb->liveness.def_reg, &used_regs[i], _reg_cmpr)) {
            continue;
        }
        
        velo_mem_vins(bb->liveness.used_reg, &used_regs[i], _reg_cmpr);
    }
}

int32_t velo_ir_calculate_bb_register_uses_and_defs(velo_ir_bb_t *bb) {

    //reset the bb's liveness
    velo_mem_vclear(bb->liveness.def_reg);
    velo_mem_vclear(bb->liveness.used_reg);

    //accumulate unique defined and used registers
    for(velo_ir_ins_t *ins = bb->ins_first; ins; ins = ins->next) {
        velo_ir_ins_enumerate_registers(ins, _accumulate, bb);
    }

    //reset the live in/out
    velo_mem_vclear(bb->liveness.live_in);
    velo_mem_vclear(bb->liveness.live_out);
    return 1;
}

static void _propogate(velo_ir_bb_t *bb, velo_ir_reg_t *reg) {

    //check if we reached the block that defined the register we are propogating.
    //if we did, we stop.
    if(velo_mem_vfind(bb->liveness.def_reg, &reg, _reg_cmpr)) {
        return;
    }

    //otherwise that means that the register needs to be used as an input
    //for this block, because its definition is further down the graph.
    if(velo_mem_vfind(bb->liveness.live_in, &reg, _reg_cmpr)) {
        return;
    }
    velo_mem_vins(bb->liveness.live_in, &reg, _reg_cmpr);

    //continue doing this for all the blocks that preceeds this block.
    //we need to continue until we find the block where the register is defined in.
    for(velo_ir_bb_predecessor_t *pred = bb->pred_first; pred; pred = pred->next) {
        if(velo_mem_vfind(pred->src->liveness.live_out, &reg, _reg_cmpr)) {
            continue;
        }
        
        velo_mem_vins(pred->src->liveness.live_out, &reg, _reg_cmpr); // <- here we add it as an out parameter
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
            for(size_t i = 0; i < velo_mem_vlen(bb->liveness.used_reg); i++) {
                _propogate(bb, bb->liveness.used_reg[i]);
            }
        }
    }
cleanup:
    return res;
}
