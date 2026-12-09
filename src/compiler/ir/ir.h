#pragma once
#include <stddef.h>
#include <stdint.h>

#define VELO_REG_NONE           UINT64_MAX
#define VELO_REG_NULL           UINT64_C(0)

typedef struct velo_ir_ins_t velo_ir_ins_t;

typedef uint64_t velo_ir_reg_t;
typedef uint64_t velo_ir_label_t;

/**
 * types
 */
typedef enum velo_ir_type_t {
    VELO_IR_TYPE_U8,
    VELO_IR_TYPE_U16,
    VELO_IR_TYPE_U32,
    VELO_IR_TYPE_U64,
    VELO_IR_TYPE_I8,
    VELO_IR_TYPE_I16,
    VELO_IR_TYPE_I32,
    VELO_IR_TYPE_I64,
    VELO_IR_TYPE_F32,
    VELO_IR_TYPE_F64,
    VELO_IR_TYPE_PTR,
    VELO_IR_TYPE_VOID,
} velo_ir_type_t;

typedef struct velo_ir_func_t {
    const char *name;
    velo_ir_ins_t *instructions;
    size_t instruction_count;
} velo_ir_func_t;

typedef struct velo_ir_t {
    velo_ir_func_t **functions;
    size_t function_count;
} velo_ir_t;

velo_ir_t *velo_ir_new();
int32_t velo_ir_add_func(velo_ir_t *ir, velo_ir_func_t *function);
void velo_ir_free(velo_ir_t *ir);

velo_ir_func_t *velo_ir_func_new(const char *name);
velo_ir_reg_t velo_ir_func_push_ins(velo_ir_func_t *func, velo_ir_ins_t ins);
void velo_ir_func_free(velo_ir_func_t *func);