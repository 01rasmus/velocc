#include "compiler/target/target.h"
#include "assembly.h"
#include "targets.h"

const velo_register_t velo_aarch64_registers[] = {

    //integer arguments registers
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x0", .int32 = "w0", .int16 = "w0", .int8 = "w0" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x1", .int32 = "w1", .int16 = "w1", .int8 = "w1" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x2", .int32 = "w2", .int16 = "w2", .int8 = "w2" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x3", .int32 = "w3", .int16 = "w3", .int8 = "w3" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x4", .int32 = "w4", .int16 = "w4", .int8 = "w4" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x5", .int32 = "w5", .int16 = "w5", .int8 = "w5" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x6", .int32 = "w6", .int16 = "w6", .int8 = "w6" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x7", .int32 = "w7", .int16 = "w7", .int8 = "w7" },

    //indirect result
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x8", .int32 = "w8", .int16 = "w8", .int8 = "w8" },

    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x9", .int32 = "w9", .int16 = "w9", .int8 = "w9" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x10", .int32 = "w10", .int16 = "w10", .int8 = "w10" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x11", .int32 = "w11", .int16 = "w11", .int8 = "w11" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x12", .int32 = "w12", .int16 = "w12", .int8 = "w12" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x13", .int32 = "w13", .int16 = "w13", .int8 = "w13" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x14", .int32 = "w14", .int16 = "w14", .int8 = "w14" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x15", .int32 = "w15", .int16 = "w15", .int8 = "w15" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x16", .int32 = "w16", .int16 = "w16", .int8 = "w16" },
    { .obligation = VELO_REG_OBLIG_CALLER, .int64 = "x17", .int32 = "w17", .int16 = "w17", .int8 = "w17" },
    { .obligation = VELO_REG_OBLIG_NONE, .int64 = "x18", .int32 = "w18", .int16 = "w18", .int8 = "w18" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x19", .int32 = "w19", .int16 = "w19", .int8 = "w19" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x20", .int32 = "w20", .int16 = "w20", .int8 = "w20" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x21", .int32 = "w21", .int16 = "w21", .int8 = "w21" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x22", .int32 = "w22", .int16 = "w22", .int8 = "w22" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x23", .int32 = "w23", .int16 = "w23", .int8 = "w23" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x24", .int32 = "w24", .int16 = "w24", .int8 = "w24" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x25", .int32 = "w25", .int16 = "w25", .int8 = "w25" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x26", .int32 = "w26", .int16 = "w26", .int8 = "w26" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x27", .int32 = "w27", .int16 = "w27", .int8 = "w27" },
    { .obligation = VELO_REG_OBLIG_CALLEE, .int64 = "x28", .int32 = "w28", .int16 = "w28", .int8 = "w28" },

    //frame pointer
    { .obligation = VELO_REG_OBLIG_NONE, .int64 = "x29", .int32 = "w29", .int16 = "w29", .int8 = "w29" },

    //link register
    { .obligation = VELO_REG_OBLIG_NONE, .int64 = "x30", .int32 = "w30", .int16 = "w30", .int8 = "w30" },

    //stack pointer
    { .obligation = VELO_REG_OBLIG_NONE, .int64 = "sp"},
};

const velo_target_t velo_aarch64_linux_gnu = {
    .triple_identifier = "aarch64-linux-gnu",
    .assembly_emit_callbacks = &velo_aarch64_assembly_emitter,
    .symbol_prefix = "",
    .registers = velo_aarch64_registers,
    .register_count = sizeof(velo_aarch64_registers) / sizeof(*velo_aarch64_registers),
    .register_gp_lower = 9,
    .register_gp_upper = 29,
    .register_int_ret = 0,
    .register_int_args_lower = 0,
    .register_int_args_upper = 8,
    .register_stack_ptr = 31,
    .register_frame_ptr = 29,
    .register_link_ptr = 30,
};

const velo_target_t velo_aarch64_apple_darwin = {
    .triple_identifier = "aarch64-apple-darwin",
    .assembly_emit_callbacks = &velo_aarch64_assembly_emitter,
    .symbol_prefix = "_",
    .registers = velo_aarch64_registers,
    .register_count = sizeof(velo_aarch64_registers) / sizeof(*velo_aarch64_registers),
    .register_gp_lower = 9,
    .register_gp_upper = 29,
    .register_int_ret = 0,
    .register_int_args_lower = 0,
    .register_int_args_upper = 8,
    .register_stack_ptr = 31,
    .register_frame_ptr = 29,
    .register_link_ptr = 30,
};
