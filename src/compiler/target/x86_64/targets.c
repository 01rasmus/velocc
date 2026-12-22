#include "compiler/target/target.h"
#include "assembly.h"
#include "targets.h"

const velo_register_t velo_x86_64_registers[] = {

    //integer arguments registers
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "rdi", .int32 = "edi", .int16 = "di", .int8 = "dil" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "rsi", .int32 = "esi", .int16 = "si", .int8 = "sil" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "rdx", .int32 = "edx", .int16 = "dx", .int8 = "dl" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "rcx", .int32 = "ecx", .int16 = "cx", .int8 = "cl" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "r8", .int32 = "r8d", .int16 = "r8w", .int8 = "r8b" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "r9", .int32 = "r9d", .int16 = "r9w", .int8 = "r9b" },

    //return register
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "rax", .int32 = "eax", .int16 = "ax", .int8 = "al" },

    //general purpose
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "rbx", .int32 = "ebx", .int16 = "bx", .int8 = "bl" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "r10", .int32 = "r10d", .int16 = "r10w", .int8 = "r10b" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "r11", .int32 = "r11d", .int16 = "r11w", .int8 = "r11b" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "r12", .int32 = "r12d", .int16 = "r12w", .int8 = "r12b" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "r13", .int32 = "r13d", .int16 = "r13w", .int8 = "r13b" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "r14", .int32 = "r14d", .int16 = "r14w", .int8 = "r14b" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "r15", .int32 = "r15d", .int16 = "r15w", .int8 = "r15b" },

    //stack pointer
    { .obligation = VELO_REG_OBLIG_NONE, .int64 = "rsp", .int32 = "esp", .int16 = "sp", .int8 = "spl" },

    //frame pointer
    { .obligation = VELO_REG_OBLIG_NONE, .int64 = "rbp", .int32 = "ebp", .int16 = "bp", .int8 = "bpl" },
};

const velo_target_t velo_x86_64_linux_gnu = {
    .triple_identifier = "x86_64-linux-gnu",
    .assembly_emit_callbacks = &velo_x86_64_assembly_emitter,
    .symbol_prefix = "",
    .registers = velo_x86_64_registers,
    .register_count = sizeof(velo_x86_64_registers) / sizeof(*velo_x86_64_registers),
    .register_gp_lower = 7,
    .register_gp_upper = 14,
    .register_int_ret = 6,
    .register_int_args_lower = 0,
    .register_int_args_upper = 6,
    .register_stack_ptr = 14,
    .register_frame_ptr = 15,
    .register_link_ptr = -1,
};
