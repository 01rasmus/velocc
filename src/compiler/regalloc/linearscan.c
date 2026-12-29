#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "common/mem/mem.h"
#include "compiler/target/target.h"
#include "compiler/ir/func.h"
#include "compiler/ir/ins.h"
#include "compiler/ir/reg.h"
#include "compiler/ir/bb.h"
#include "linearscan.h"

typedef struct collect_ctx_t {
    velo_ir_reg_t **regs;
    uint64_t ins_count;
} collect_ctx_t;

static void _process(const velo_ir_ins_t *ins, velo_ir_reg_t *def_reg, velo_ir_reg_t *const *used_regs, size_t used_regs_n, void *user) {
    collect_ctx_t *ctx = user;

    if(def_reg && !def_reg->def) {
        def_reg->def = ctx->ins_count;
        velo_mem_vpush(ctx->regs, def_reg);
    }

    for(size_t i = 0; i < used_regs_n; i++) {
        used_regs[i]->last_used = ctx->ins_count;
    }
}

static velo_ir_reg_t **_collect_registers(velo_ir_func_t *func, velo_mem_ctx_t *regalloc_mem_ctx) {
    collect_ctx_t ctx = {
        .regs = velo_mem_valloc(regalloc_mem_ctx, sizeof(velo_ir_reg_t *)),
        .ins_count = 1
    };

    for(velo_ir_bb_t *bb = func->bb_first; bb; bb = bb->next) {
        for(velo_ir_ins_t *ins = bb->ins_first; ins; ins = ins->next, ctx.ins_count++) {
            velo_ir_ins_enumerate_registers(ins, _process, &ctx);
        }

        for(size_t i = 0; i < velo_mem_vlen(bb->liveness.live_out); i++) {
            bb->liveness.live_out[i]->last_used = ctx.ins_count;
        }
    }
    
    return ctx.regs;
}

static int32_t _scan_registers(velo_ir_reg_t **collected_regs, const velo_target_t *target) {
    int32_t res = 1;
    size_t num_phys_regs = target->register_gp_upper - target->register_gp_lower;
    velo_ir_reg_t **used = calloc(num_phys_regs, sizeof(velo_ir_reg_t *));
    if(!used) {
        velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "out of memory trying to allocate registers");
        res = 0;
        goto cleanup;
    }
    
    for(size_t i = 0; i < velo_mem_vlen(collected_regs); i++) {
        velo_ir_reg_t *r = collected_regs[i];

        //find unused slot
        int32_t found = 0;
        for(size_t f = 0; f < num_phys_regs; f++) {
            if(used[f] && r->def < used[f]->last_used) {
                continue;
            }

            r->phys_reg = f + target->register_gp_lower;
            used[f] = r;
            found = 1;
            break;
        }

        if(found) {
            continue;
        }

        velo_log_err(VELO_DIAG_CODE_UNIMPLEMENTED_FEATURE, "spilling is not implemented yet, ran out of registers");
        res = 0;
        goto cleanup;
    }
    
cleanup:
    free(used);
    return res;
}

int32_t velo_regalloc_linearscan(velo_ir_func_t *func, const velo_target_t *target) {
    int32_t res = 1;
    velo_mem_ctx_t *regalloc_mem_ctx = velo_mem_ctx_new();
    velo_ir_reg_t **collected_regs = _collect_registers(func, regalloc_mem_ctx);
    if(!collected_regs) {
        velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "unable to collect registers for function '%s'", func->name);
        res = 0;
        goto cleanup;
    }

    if(!_scan_registers(collected_regs, target)) {
        res = 0;
        goto cleanup;
    }

cleanup:
    velo_mem_free(regalloc_mem_ctx);
    return res;
}
