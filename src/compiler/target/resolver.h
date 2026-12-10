#pragma once
#include <stdio.h>
#include "compiler/ir/ir.h"

#define velo_reserve_virt(VIRT) \
    ((velo_reg_reserve_t){.type = VELO_REG_RESERVE_VIRT, .virt = (VIRT)})

#define velo_reserve_phys(PHYS) \
    ((velo_reg_reserve_t){.type = VELO_REG_RESERVE_PHYS, .phys = (PHYS)})

typedef struct velo_target_t velo_target_t;

typedef int64_t velo_phys_reg_t;

typedef enum velo_reg_reserve_type_t {
    VELO_REG_RESERVE_VIRT,
    VELO_REG_RESERVE_PHYS,
} velo_reg_reserve_type_t;

typedef struct velo_reg_reserve_t {
    velo_reg_reserve_type_t type;
    union {
        velo_ir_reg_t virt;
        velo_phys_reg_t phys;
    };
} velo_reg_reserve_t;

typedef enum velo_reg_resolver_location_t {
    VELO_REG_RESOLVER_LOC_REG,
    VELO_REG_RESOLVER_LOC_STACK,
} velo_reg_resolver_location_t;

typedef struct velo_reg_resolver_entry_t {
    velo_ir_reg_t virtual_reg;
    velo_reg_resolver_location_t location;
    
    union {
        velo_phys_reg_t physical_register;
        int64_t stack_offset;
    };
} velo_reg_resolver_entry_t;

typedef struct velo_reg_resolver_t {
    const velo_target_t *target;
    velo_reg_resolver_entry_t *map;
    velo_ir_reg_t *phys_to_virt;
} velo_reg_resolver_t;

velo_reg_resolver_t *velo_reg_resolver_new(const velo_target_t *target);
int32_t velo_reg_resolver_reserve(velo_reg_resolver_t *resolver, FILE *f, const velo_reg_reserve_t *reservations, size_t reservation_count);
velo_phys_reg_t velo_reg_resolver_resolve_virt(velo_reg_resolver_t *resolver, velo_ir_reg_t virtual_register);
velo_phys_reg_t velo_reg_resolver_resolve_phys(velo_reg_resolver_t *resolver, velo_phys_reg_t physical_register);
void velo_reg_resolver_free(velo_reg_resolver_t *resolver);