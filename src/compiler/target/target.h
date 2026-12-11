#pragma once
#include <stdint.h>
#include <stdio.h>
#include "compiler/ir/ins.h"
#include "compiler/ir/ir.h"
#include "resolver.h"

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

typedef struct velo_ir_t velo_ir_t;
typedef struct velo_target_t velo_target_t;

typedef struct velo_register_t {
    int32_t needs_store;

    //overlapping register names. if only one apply, the rest are null
    const char *int64;
    const char *int32;
    const char *int16;
    const char *int8;
    const char *f32;
    const char *f64;
} velo_register_t;

typedef struct velo_target_emitter_callbacks_t {
    void (*file_header)(FILE *f, const velo_target_t *target, const velo_ir_t *ir);
    void (*file_footer)(FILE *f, const velo_target_t *target, const velo_ir_t *ir);
    void (*fn_header)(FILE *f, const velo_target_t *target, const velo_ir_func_t *func);
    void (*add_reg)(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, velo_phys_reg_t rhs);
    void (*add_imm)(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, uint64_t rhs);
    void (*sub_reg)(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, velo_phys_reg_t rhs);
    void (*sub_imm)(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, uint64_t rhs);
    void (*mov_reg)(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src);
    void (*mov_imm)(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, uint64_t value);
    void (*load)(FILE *f, const velo_target_t *target, velo_ir_type_t dst_type, velo_phys_reg_t dst, velo_phys_reg_t src_addr);
    void (*store)(FILE *f, const velo_target_t *target, velo_ir_type_t src_type, velo_phys_reg_t src, velo_phys_reg_t dst_addr);
    void (*push_reg)(FILE *f, const velo_target_t *target, velo_ir_type_t reg_type, velo_phys_reg_t reg);
    void (*pop_reg)(FILE *f, const velo_target_t *target, velo_ir_type_t reg_type, velo_phys_reg_t reg);
    void (*label)(FILE *f, const char *fn_name, velo_ir_label_t label);
    void (*jump)(FILE *f, const char *fn_name, velo_ir_label_t label);
    void (*jump_if_reg)(FILE *f, const velo_target_t *target, const char *fn_name, velo_ir_label_t label, velo_ir_ins_jump_type_t jump_type, velo_ir_type_t cnd_type, velo_phys_reg_t cnd);
    void (*jump_if_imm)(FILE *f, const char *fn_name, velo_ir_label_t label, velo_ir_ins_jump_type_t jump_type, uint64_t cnd);
    void (*call)(FILE *f, const velo_target_t *target, const char *symbol);
    void (*ret)(FILE *f, const velo_target_t *target);
    void (*alloca_reg)(FILE *f, const velo_target_t *target, velo_ir_type_t size_type, velo_phys_reg_t ptr_dst, velo_phys_reg_t size);
    void (*alloca_imm)(FILE *f, const velo_target_t *target, velo_phys_reg_t ptr_dst, uint64_t size);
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
int32_t velo_target_emit_assembly(FILE *f, velo_ir_t *ir, const velo_target_t *target);
const char *velo_phys_reg_str(const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t reg);

extern const velo_target_t *velo_triplets[VELO_TRIPLE_COUNT];