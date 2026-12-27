#pragma once
#include <stdint.h>
#include <stdio.h>
#include "compiler/ir/ins.h"
#include "compiler/ir/module.h"

//figure out host architecture
#ifdef __x86_64__
#define VELO_HOST_ARCH      "x86_64"
#elif defined(__aarch64__)
#define VELO_HOST_ARCH      "aarch64"
#else
#define VELO_HOST_ARCH      "unknown"
#endif

//figure out operating system and set a default environment
#ifdef __linux__
#define VELO_HOST_OS        "linux"
#define VELO_HOST_ENV       "gnu"
#elif defined(__APPLE__)
#define VELO_HOST_OS        "apple"
#define VELO_HOST_ENV       "darwin"
#else
#define VELO_HOST_OS        "unknown"
#define VELO_HOST_ENV       "unknown"
#endif

#define VELO_HOST_TRIPLE    VELO_HOST_ARCH "-" VELO_HOST_OS "-" VELO_HOST_ENV
#define VELO_TRIPLE_COUNT   3

typedef struct velo_target_t velo_target_t;
typedef struct velo_ir_func_t velo_ir_func_t;

typedef enum velo_register_saver_t {
    VELO_REG_SAVER_NA = 0,
    VELO_REG_SAVER_CALLER,
    VELO_REG_SAVER_CALLEE,
} velo_register_saver_t;

typedef struct velo_register_t {
    velo_register_saver_t saver;

    //overlapping register names. if only one apply, the rest are null
    const char *int64;
    const char *int32;
    const char *int16;
    const char *int8;
    const char *f32;
    const char *f64;
} velo_register_t;

typedef struct velo_target_emitter_callbacks_t {
    void (*file_header)(FILE *f, const velo_target_t *target, const velo_ir_module_t *module);
    void (*file_footer)(FILE *f, const velo_target_t *target, const velo_ir_module_t *module);
    void (*fn_header)(FILE *f, const velo_target_t *target, const velo_ir_func_t *func);
    void (*add)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, const velo_ir_reg_t *rhs);
    void (*addi)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, uint64_t rhs);
    void (*sub)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, const velo_ir_reg_t *rhs);
    void (*subi)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, uint64_t rhs);
    void (*mov)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src);
    void (*movi)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, uint64_t value);
    void (*load)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src_addr);
    void (*store)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *src, const velo_ir_reg_t *dst_addr);
    uint64_t (*push_regs)(FILE *f, const velo_target_t *target, const char **regs, size_t regc);
    void (*pop_regs)(FILE *f, const velo_target_t *target, const char **regs, size_t regc);
    void (*block_arg)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *reg, uint64_t arg_index);
    void (*label)(FILE *f, const char *fn_name, uint64_t label);
    void (*jump)(FILE *f, const velo_target_t *target, const char *fn_name, const velo_ir_bb_t *destination, velo_ir_reg_t **args, size_t argc);
    void (*branch)(FILE *f, const velo_target_t *target, const char *fn_name, const velo_ir_bb_t *dst_if_true, const velo_ir_bb_t *dst_if_false, velo_ir_condition_t jump_type, const velo_ir_reg_t *cnd, velo_ir_reg_t **args_if_true, size_t argc_if_true, velo_ir_reg_t **args_if_false, size_t argc_if_false);
    void (*call)(FILE *f, const velo_target_t *target, const char *symbol, velo_ir_reg_t **args, size_t argc);
    void (*ret)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *value);
    void (*reti)(FILE *f, const velo_target_t *target, const velo_ir_func_t *func, uint64_t size);
    void (*alloc)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *ptr_dst, const velo_ir_reg_t *size);
    void (*alloci)(FILE *f, const velo_target_t *target, const velo_ir_reg_t *ptr_dst, uint64_t size);
} velo_target_emitter_callbacks_t;

typedef struct velo_target_t {
    const char *triple_identifier;

    //emitters
    const velo_target_emitter_callbacks_t *assembly_emit_callbacks;

    //conventions
    const char *symbol_prefix;

    //registers
    const velo_register_t *registers;
    size_t register_count;
    uint32_t register_gp_lower;
    uint32_t register_gp_upper;
    uint32_t register_int_ret;
    uint32_t register_int_args_lower;
    uint32_t register_int_args_upper;
    uint32_t register_stack_ptr;
    uint32_t register_frame_ptr;
    uint32_t register_link_ptr;
} velo_target_t;

const velo_target_t *velo_target_find(const char *triple_identifier);
const velo_target_t *velo_target_host();
int32_t velo_target_emit_assembly(FILE *f, velo_ir_module_t *module, const velo_target_t *target);
const char *velo_ir_reg_str(const velo_target_t *target, const velo_ir_reg_t *reg);
const char *velo_phys_reg_str(const velo_target_t *target, velo_ir_type_t type, uint64_t index);
int velo_ir_reg_cmpr(const velo_target_t *target, const velo_ir_reg_t *a, const velo_ir_reg_t *b);
int32_t velo_target_print_target_triples();
int32_t velo_target_print_host_target_triple();

extern const velo_target_t *velo_triplets[VELO_TRIPLE_COUNT];
