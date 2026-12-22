#include <stdlib.h>
#include "compiler/regalloc/linearscan.h"
#include "compiler/target/llvm.h"
#include "compiler/ir/liveness.h"
#include "compiler/ir/module.h"
#include "compiler/ir/func.h"
#include "compiler/ir/bb.h"
#include "frontends/bf/bf.h"
#include "frontends/c/c.h"
#include "target/target.h"
#include "common/time.h"
#include "common/str.h"
#include "common/log.h"
#include "compiler.h"

velo_compiler_frontend_t frontends[] = {
    { .file_ending = ".c", .compile = velo_c_compile },
    { .file_ending = ".bf", .compile = velo_bf_compile }
};

int32_t velo_compile(const char *filename, const velo_target_t *target, velo_args_t *args, velo_timings_t *timings) {
    int32_t res = 1;
    char *content = NULL;
    velo_ir_module_t *(*compile)(const char *filename, const char *content, velo_args_t *args, velo_timings_t *timings) = NULL;

    //infer what frontend to use
    for(int32_t i = 0; i < sizeof(frontends) / sizeof(*frontends); i++) {
        if(velo_str_ends_with(filename, frontends[i].file_ending)) {
            compile = frontends[i].compile;
            break;
        }
    }

    //unsuported
    if(!compile) {
        res = 0;
        const char *dot = strrchr(filename, '.');
        if(!dot) {
            velo_log_err("could not infer source type from file '%s'\n", filename);
        } else {
            velo_log_err("could not open '%s': file type '%s' is unsupported\n", filename, dot);
        }
        goto cleanup;
    }

    //load file
    const char *err = NULL;
    double start = velo_time_now_ms();
    content = velo_str_from_file(filename, &err);
    if(!content) {
        res = 0;
        if(err) {
            velo_log_err("could not open \"%s\": %s\n", filename, err);
        } else {
            velo_log_err("could not open \"%s\"\n", filename);
        }
        goto cleanup;
    }
    timings->file_load += velo_time_now_ms() - start;

    //compile
    velo_ir_module_t *module = compile(filename, content, args, timings);
    if(!module) {
        res = 0;
        goto cleanup;
    }

    //compile to llvm ir and exit
    if(args->emit_llvm_ir) {
        start = velo_time_now_ms();
        res = velo_target_emit_llvm_ir(stdout, module, target);
        timings->target_emission += velo_time_now_ms() - start;
        goto cleanup;
    }

    //calculate liveness for the ir
    start = velo_time_now_ms();
    res = velo_ir_calculate_liveness(module);
    if(!res) {
        goto cleanup;
    }
    timings->ir_liveness += velo_time_now_ms() - start;
    
    //allocate registers
    start = velo_time_now_ms();
    for(velo_ir_func_t *func = module->fn_first; func; func = func->next) {
        res = velo_regalloc_linearscan(func, target);
        if(!res) {
            goto cleanup;
        }
    }
    timings->register_alloc += velo_time_now_ms() - start;

    //compile to assembly
    start = velo_time_now_ms();
    if(!velo_target_emit_assembly(stdout, module, target))  {
        res = 0;
        goto cleanup;
    }
    timings->target_emission += velo_time_now_ms() - start;

cleanup:
    free(content);
    if(!res) {
        fprintf(stderr, VELO_BOLD "compilation terminated.\n" VELO_RESET);
    }
    return res;
}
