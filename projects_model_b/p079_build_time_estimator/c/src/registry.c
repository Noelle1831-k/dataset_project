#include "common.h"

void reg_init(Registry *reg)
{
    reg->count = 0;
    reg->mutation_count = 0;
}

DomProject *reg_find(Registry *reg, const char *ident)
{
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

const DomProject *reg_find_const(const Registry *reg, const char *ident)
{
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const DomProject *project)
{
    if (reg_find(reg, project->ident) != NULL) {
        return ST_EXISTS;
    }
    if (reg->count >= MAX_PROJECTS) {
        return ST_FULL;
    }
    reg->items[reg->count] = *project;
    reg->count += 1;
    reg->mutation_count += 1;
    return ST_OK;
}

StatusCode reg_put(Registry *reg, const DomProject *project)
{
    DomProject *slot = reg_find(reg, project->ident);
    if (slot == NULL) {
        return ST_NOT_FOUND;
    }
    *slot = *project;
    reg->mutation_count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *ident)
{
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            int tail = reg->count - index - 1;
            if (tail > 0) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        (size_t)tail * sizeof(DomProject));
            }
            reg->count -= 1;
            reg->mutation_count += 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

int64_t reg_total(const Registry *reg)
{
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) {
        total += dom_estimate(&reg->items[index]).total;
    }
    return total;
}

void reg_restore(Registry *reg, const Registry *snapshot)
{
    memcpy(reg, snapshot, sizeof(Registry));
}
