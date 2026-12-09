#include "aarch64/emit_assembly.h"
#include "x86_64/emit_assembly.h"
#include "target.h"

/**
 * x86_64-linux-gnu
 */

static const velo_register_t velo_x86_64_linux_gnu_registers[] = {

    //integer arguments registers
    { .needs_store = 0, .int64 = "rdi", .int32 = "edi", .int16 = "di", .int8 = "dil" },
    { .needs_store = 0, .int64 = "rsi", .int32 = "esi", .int16 = "si", .int8 = "sil" },
    { .needs_store = 0, .int64 = "rdx", .int32 = "edx", .int16 = "dx", .int8 = "dl" },
    { .needs_store = 0, .int64 = "rcx", .int32 = "ecx", .int16 = "cx", .int8 = "cl" },
    { .needs_store = 0, .int64 = "r8", .int32 = "r8d", .int16 = "r8w", .int8 = "r8b" },
    { .needs_store = 0, .int64 = "r9", .int32 = "r9d", .int16 = "r9w", .int8 = "r9b" },

    //return register
    { .needs_store = 0, .int64 = "rax", .int32 = "eax", .int16 = "ax", .int8 = "al" },

    //general purpose
    { .needs_store = 1, .int64 = "rbx", .int32 = "ebx", .int16 = "bx", .int8 = "bl" },
    { .needs_store = 0, .int64 = "r10", .int32 = "r10d", .int16 = "r10w", .int8 = "r10b" },
    { .needs_store = 0, .int64 = "r11", .int32 = "r11d", .int16 = "r11w", .int8 = "r11b" },
    { .needs_store = 1, .int64 = "r12", .int32 = "r12d", .int16 = "r12w", .int8 = "r12b" },
    { .needs_store = 1, .int64 = "r13", .int32 = "r13d", .int16 = "r13w", .int8 = "r13b" },
    { .needs_store = 1, .int64 = "r14", .int32 = "r14d", .int16 = "r14w", .int8 = "r14b" },
    { .needs_store = 1, .int64 = "r15", .int32 = "r15d", .int16 = "r15w", .int8 = "r15b" },

    //stack pointer
    { .needs_store = 1, .int64 = "rsp", .int32 = "esp", .int16 = "sp", .int8 = "spl" },

    //frame pointer
    { .needs_store = 1, .int64 = "rbp", .int32 = "ebp", .int16 = "bp", .int8 = "bpl" },
};

static const velo_target_t velo_x86_64_linux_gnu = {
    .triple_identifier = "x86_64-linux-gnu",
    .emit_assembly = velo_target_x86_64_emit_assembly,
    .registers = velo_x86_64_linux_gnu_registers,
    .register_count = sizeof(velo_x86_64_linux_gnu_registers) / sizeof(*velo_x86_64_linux_gnu_registers),
    .register_gp_lower = 7,
    .register_gp_upper = 14,
    .register_int_ret = 6,
    .register_int_args_lower = 0,
    .register_int_args_upper = 6,
    .register_stack_ptr = 14,
    .register_frame_ptr = 15,
    .register_link_ptr = -1,
};

/**
 * aarch64-linux-gnu
 */
static const velo_register_t velo_aarch64_linux_gnu_registers[] = {

    //integer arguments registers
    { .needs_store = 1, .int64 = "x0", .int32 = "w0", .int16 = "w0", .int8 = "w0" },
    { .needs_store = 1, .int64 = "x1", .int32 = "w1", .int16 = "w1", .int8 = "w1" },
    { .needs_store = 1, .int64 = "x2", .int32 = "w2", .int16 = "w2", .int8 = "w2" },
    { .needs_store = 1, .int64 = "x3", .int32 = "w3", .int16 = "w3", .int8 = "w3" },
    { .needs_store = 1, .int64 = "x4", .int32 = "w4", .int16 = "w4", .int8 = "w4" },
    { .needs_store = 1, .int64 = "x5", .int32 = "w5", .int16 = "w5", .int8 = "w5" },
    { .needs_store = 1, .int64 = "x6", .int32 = "w6", .int16 = "w6", .int8 = "w6" },
    { .needs_store = 1, .int64 = "x7", .int32 = "w7", .int16 = "w7", .int8 = "w7" },

    //indirect result
    { .needs_store = 1, .int64 = "x8", .int32 = "w8", .int16 = "w8", .int8 = "w8" },

    { .needs_store = 1, .int64 = "x9", .int32 = "w9", .int16 = "w9", .int8 = "w9" },
    { .needs_store = 1, .int64 = "x10", .int32 = "w10", .int16 = "w10", .int8 = "w10" },
    { .needs_store = 1, .int64 = "x11", .int32 = "w11", .int16 = "w11", .int8 = "w11" },
    { .needs_store = 1, .int64 = "x12", .int32 = "w12", .int16 = "w12", .int8 = "w12" },
    { .needs_store = 1, .int64 = "x13", .int32 = "w13", .int16 = "w13", .int8 = "w13" },
    { .needs_store = 1, .int64 = "x14", .int32 = "w14", .int16 = "w14", .int8 = "w14" },
    { .needs_store = 1, .int64 = "x15", .int32 = "w15", .int16 = "w15", .int8 = "w15" },
    { .needs_store = 1, .int64 = "x16", .int32 = "w16", .int16 = "w16", .int8 = "w16" },
    { .needs_store = 1, .int64 = "x17", .int32 = "w17", .int16 = "w17", .int8 = "w17" },
    { .needs_store = 1, .int64 = "x18", .int32 = "w18", .int16 = "w18", .int8 = "w18" },
    { .needs_store = 0, .int64 = "x19", .int32 = "w19", .int16 = "w19", .int8 = "w19" },
    { .needs_store = 0, .int64 = "x20", .int32 = "w20", .int16 = "w20", .int8 = "w20" },
    { .needs_store = 0, .int64 = "x21", .int32 = "w21", .int16 = "w21", .int8 = "w21" },
    { .needs_store = 0, .int64 = "x22", .int32 = "w22", .int16 = "w22", .int8 = "w22" },
    { .needs_store = 0, .int64 = "x23", .int32 = "w23", .int16 = "w23", .int8 = "w23" },
    { .needs_store = 0, .int64 = "x24", .int32 = "w24", .int16 = "w24", .int8 = "w24" },
    { .needs_store = 0, .int64 = "x25", .int32 = "w25", .int16 = "w25", .int8 = "w25" },
    { .needs_store = 0, .int64 = "x26", .int32 = "w26", .int16 = "w26", .int8 = "w26" },
    { .needs_store = 0, .int64 = "x27", .int32 = "w27", .int16 = "w27", .int8 = "w27" },
    { .needs_store = 0, .int64 = "x28", .int32 = "w28", .int16 = "w28", .int8 = "w28" },

    //frame pointer
    { .needs_store = 0, .int64 = "x29", .int32 = "w29", .int16 = "w29", .int8 = "w29" },

    //link register
    { .needs_store = 0, .int64 = "x30", .int32 = "w30", .int16 = "w30", .int8 = "w30" },

    //stack pointer
    { .needs_store = 0, .int64 = "sp"},
};

static const velo_target_t velo_aarch64_linux_gnu = {
    .triple_identifier = "aarch64-linux-gnu",
    .emit_assembly = velo_target_aarch64_emit_assembly,
    .registers = velo_aarch64_linux_gnu_registers,
    .register_count = sizeof(velo_aarch64_linux_gnu_registers) / sizeof(*velo_aarch64_linux_gnu_registers),
    .register_gp_lower = 9,
    .register_gp_upper = 29,
    .register_int_ret = 0,
    .register_int_args_lower = 0,
    .register_int_args_upper = 8,
    .register_stack_ptr = 31,
    .register_frame_ptr = 29,
    .register_link_ptr = 30,
};

const velo_target_t velo_triplets[VELO_TRIPLE_COUNT] = {
    velo_x86_64_linux_gnu,
    velo_aarch64_linux_gnu
};