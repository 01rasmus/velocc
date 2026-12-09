#include <stdlib.h>
#include <string.h>
#include "common/btree.h"
#include "resolver.h"
#include "target.h"

static int32_t has_register(uint64_t reg, const uint64_t *reserved, size_t reserved_count) {
    for(size_t i = 0; i < reserved_count; i++) {
        if(reg == reserved[i]) {
            return 1;
        }
    }
    return 0;
}

static int64_t find_free_register(velo_reg_resolver_t *resolver, const uint64_t *reserved, size_t reserved_count) {

    //check the general purpose registers first
    for(size_t i = resolver->target->register_gp_lower; i < resolver->target->register_gp_upper; i++) {
        if(!has_register(i, reserved, reserved_count) && resolver->phys_to_virt[i] == VELO_REG_NULL) {
            return (int64_t)i;
        }
    }

    //otherwise, let's check the 
    for(size_t i = resolver->target->register_int_args_lower; i < resolver->target->register_int_args_upper; i++) {
        if(!has_register(i, reserved, reserved_count) && resolver->phys_to_virt[i] == VELO_REG_NULL) {
            return (int64_t)i;
        }
    }

    return -1;
}

static int _cmpr_entries(const void *a, const void *b) {
    const velo_reg_resolver_entry_t *lhs = a;
    const velo_reg_resolver_entry_t *rhs = b;

    if(lhs->virtual_reg > rhs->virtual_reg) {
        return 1;
    }
    if(lhs->virtual_reg < rhs->virtual_reg) {
        return -1;
    }
    return 0;
}

velo_reg_resolver_t *velo_reg_resolver_new(const velo_target_t *target) {
    velo_reg_resolver_t *resolver = malloc(sizeof(velo_reg_resolver_t));
    if(!resolver) {
        goto err;
    }
    
    //allocate a backwards lookup table to get physical register to virtual register
    size_t ptv_size = sizeof(velo_ir_reg_t) * target->register_count;
    resolver->phys_to_virt = malloc(ptv_size);
    if(!resolver->phys_to_virt) {
        goto err;
    }
    resolver->target = target;
    resolver->map = NULL;
    memset(resolver->phys_to_virt, 0, ptv_size);
    
    return resolver;
err:
    velo_reg_resolver_free(resolver);
    return NULL;
}

int32_t velo_reg_resolver_reserve(velo_reg_resolver_t *resolver, FILE *f, const velo_reg_reserve_t *reservations, size_t reservation_count) {

    uint64_t reserved[256];
    size_t res_count = 0;

    //accumulate the physical reservations
    for(size_t i = 0; i < reservation_count; i++) {
        const velo_reg_reserve_t *res = &reservations[i];
        if(res->type != VELO_REG_RESERVE_PHYS) {
            continue;
        }

        //make the physical register free to use
        //by evicting the register to the stack
        if(resolver->phys_to_virt[res->phys] != VELO_REG_NULL) {

            //somehow move the value in that register to the stack
            velo_reg_resolver_entry_t *exist = velo_btree_find(resolver->map, &(velo_reg_resolver_entry_t){.virtual_reg = resolver->phys_to_virt[res->phys] }, _cmpr_entries);

            exist->location = VELO_REG_RESOLVER_LOC_STACK;
            exist->stack_offset = 16;
            /** emit some assembly */

            resolver->phys_to_virt[res->phys] = VELO_REG_NULL;
        }

        //claim the physical register as reserved
        reserved[res_count++] = res->phys;
    }

    for(size_t i = 0; i < reservation_count; i++) {
        const velo_reg_reserve_t *res = &reservations[i];
        if(res->type != VELO_REG_RESERVE_VIRT) {
            continue;
        }

        velo_reg_resolver_entry_t *exist = velo_btree_find(resolver->map, &(velo_reg_resolver_entry_t){.virtual_reg = res->virt}, _cmpr_entries);

        //first check if it already is attached to a register
        if(exist && exist->location == VELO_REG_RESOLVER_LOC_REG) {
            reserved[res_count++] = exist->physical_register;
            continue;
        }

        //if it exists but is on the stack, we need to reload it
        if(exist && exist->location == VELO_REG_RESOLVER_LOC_STACK) {
            //todo: add some assembly to reload it
            continue;
        }

        //otherwise, we need to find a register that is free
        int64_t new_index = find_free_register(resolver, reserved, res_count);
        if(new_index < 0) {
            //an error occurred. there are no free registers. is there a way to handle this?
            //on x86_64 maybe this wont happen since most instructions only take a handful
            //of instructions. except for calls maybe?
            return 0;
        }

        //if we could find a free index, lets add it
        velo_reg_resolver_entry_t entry = {
            .location = VELO_REG_RESOLVER_LOC_REG,
            .virtual_reg = res->virt,
            .physical_register = new_index,
        };
        velo_btree_ins(resolver->map, &entry, _cmpr_entries);
        resolver->phys_to_virt[new_index] = res->virt;
        reserved[res_count++] = new_index;
    }

    return 1;
}

const char *velo_reg_resolver_resolve_virt(velo_reg_resolver_t *resolver, velo_ir_type_t type, velo_ir_reg_t virtual_register) {
    velo_reg_resolver_entry_t key = {
        .virtual_reg = virtual_register,
    };
    velo_reg_resolver_entry_t *entry = velo_btree_find(resolver->map, &key, _cmpr_entries);
    if(!entry) {
        return NULL;
    }

    if(entry->location != VELO_REG_RESOLVER_LOC_REG) {
        return NULL;
    }

    return velo_reg_resolver_resolve_phys(resolver, type, entry->physical_register);
}

const char *velo_reg_resolver_resolve_phys(velo_reg_resolver_t *resolver, velo_ir_type_t type, uint64_t physical_register) {
    if(physical_register >= resolver->target->register_count) {
        return NULL;
    }
    const velo_register_t *reg = &resolver->target->registers[physical_register];
    switch(type) {
        case VELO_IR_TYPE_U8:
        case VELO_IR_TYPE_I8:
            return reg->int8;

        case VELO_IR_TYPE_U16:
        case VELO_IR_TYPE_I16:
            return reg->int16;

        case VELO_IR_TYPE_U32:
        case VELO_IR_TYPE_I32:
            return reg->int32;

        case VELO_IR_TYPE_U64:
        case VELO_IR_TYPE_I64:
        case VELO_IR_TYPE_PTR:
            return reg->int64;

        default:
        case VELO_IR_TYPE_F32:
        case VELO_IR_TYPE_F64:
            return NULL;
    }
}

void velo_reg_resolver_free(velo_reg_resolver_t *resolver) {
    if(!resolver) {
        return;
    }
    velo_btree_free(resolver->map);
    free(resolver->phys_to_virt);
    free(resolver);
}