#include <stdlib.h>
#include "common/measure.h"
#include "compiler/regalloc/linearscan.h"
#include "compiler/target/llvm.h"
#include "compiler/ir/liveness.h"
#include "compiler/ir/module.h"
#include "compiler/ir/func.h"
#include "compiler/ir/bb.h"
#include "frontends/bf/bf.h"
#include "frontends/c/c.h"
#include "target/target.h"
#include "common/str.h"
#include "common/log.h"
#include "compiler.h"

velo_compiler_frontend_t frontends[] = {
    { .file_ending = ".c", .compile = velo_c_compile },
    { .file_ending = ".bf", .compile = velo_bf_compile }
};

int32_t velo_compile(const char *filename, const velo_target_t *target, velo_args_t *args, velo_measurements_t *measurements) {
    int32_t res = 1;
    char *content = NULL;
    velo_ir_module_t *(*compile)(const char *filename, const char *content, velo_args_t *args, velo_measurements_t *measurements) = NULL;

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
            velo_log_err(VELO_DIAG_CODE_UNSUPPORTED_SOURCE_FILE, "could not infer source type from file '%s'", filename);
        } else {
            velo_log_err(VELO_DIAG_CODE_UNSUPPORTED_SOURCE_FILE, "could not open '%s': file type '%s' is unsupported", filename, dot);
        }
        goto cleanup;
    }

    //load file
    const char *err = NULL;
    velo_measure_start(measurements, VELO_MEASUREMENT_FILE_LOAD);
    content = velo_str_from_file(filename, &err);
    if(!content) {
        res = 0;
        if(err) {
            velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "could not open \"%s\": %s", filename, err);
        } else {
            velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "could not open \"%s\"", filename);
        }
        goto cleanup;
    }
    velo_measure_stop(measurements, VELO_MEASUREMENT_FILE_LOAD);

    //compile
    velo_ir_module_t *module = compile(filename, content, args, measurements);
    if(!module) {
        res = 0;
        goto cleanup;
    }

    //compile to llvm ir and exit
    if(args->emit_llvm_ir) {
        velo_measure_start(measurements, VELO_MEASUREMENT_LLVM_IR_EMISSION);
        res = velo_target_emit_llvm_ir(stdout, module, target);
        velo_measure_stop(measurements, VELO_MEASUREMENT_LLVM_IR_EMISSION);
        goto cleanup;
    }

    //calculate liveness for the ir
    velo_measure_start(measurements, VELO_MEASUREMENT_IR_LIVENESS);
    res = velo_ir_calculate_liveness(module);
    if(!res) {
        goto cleanup;
    }
    velo_measure_stop(measurements, VELO_MEASUREMENT_IR_LIVENESS);
    
    //allocate registers
    velo_measure_start(measurements, VELO_MEASUREMENT_REGISTER_ALLOC);
    for(velo_ir_func_t *func = module->fn_first; func; func = func->next) {
        res = velo_regalloc_linearscan(func, target);
        if(!res) {
            goto cleanup;
        }
    }
    velo_measure_stop(measurements, VELO_MEASUREMENT_REGISTER_ALLOC);

    //compile to assembly
    velo_measure_start(measurements, VELO_MEASUREMENT_ASSEMBLY_EMISSION);
    if(!velo_target_emit_assembly(stdout, module, target))  {
        res = 0;
        goto cleanup;
    }
    velo_measure_stop(measurements, VELO_MEASUREMENT_ASSEMBLY_EMISSION);

cleanup:
    free(content);
    if(!res && velo_log_get_format() == VELO_LOG_FORMAT_NORMAL) {
        fprintf(stderr, VELO_BOLD "compilation terminated.\n" VELO_RESET);
    }
    return res;
}
