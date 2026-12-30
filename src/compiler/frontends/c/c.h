#pragma once
#include <stddef.h>
#include <stdint.h>
#include "common/diagnostics/measure.h"
#include "common/mem/mem.h"

typedef struct velo_c_token_t velo_c_token_t;
typedef struct velo_ir_module_t velo_ir_module_t;
typedef struct velo_args_t velo_args_t;

typedef struct velo_c_macro_t {
    const velo_c_token_t (*replace_func)(const velo_c_token_t *root_token, velo_mem_ctx_t *translation_unit_mem_ctx);
    const char *name;
    size_t name_len;
    const velo_c_token_t *replacement_list;
    size_t replacement_count;
} velo_c_macro_t;

typedef struct velo_c_translation_ctx_t {
    velo_mem_ctx_t *mem_ctx;     //the memory context for a whole translation unit
    
    velo_c_token_t *processed_tokens;
    velo_c_macro_t *macros;
    int32_t res;

    //stacks
    velo_c_token_t *cond_directive_stack;
    ptrdiff_t *macro_use_stack;  //used to make sure recursive macro expansion doesnt continue forever
} velo_c_translation_ctx_t;

int32_t velo_c_macro_cmpr(const void *a, const void *b);
velo_ir_module_t *velo_c_compile(const char *filename, velo_args_t *args, velo_measurements_t *measurements);
