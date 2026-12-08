#include "common.h"

static void reg_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

StatusCode reg_add(Registry *registry, const Target *target, char *err, size_t err_cap) {
    if (reg_find(registry, target->ident) != NULL) {
        reg_fail(err, err_cap, "DUPLICATE");
        return ST_BAD_ARG;
    }
    if (registry->count >= MAX_TARGETS) {
        reg_fail(err, err_cap, "FULL");
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *target;
    ++registry->count;
    ++registry->added;
    return ST_OK;
}

Target *reg_find(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

Target *reg_require(Registry *registry, const char *ident, char *err, size_t err_cap) {
    Target *target = reg_find(registry, ident);
    if (target == NULL) {
        reg_fail(err, err_cap, "NOT_FOUND");
    }
    return target;
}

int reg_active_count(const Registry *registry) {
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (registry->items[index].state == TS_ACTIVE) {
            ++count;
        }
    }
    return count;
}

int reg_total(const Registry *registry) {
    return registry->count;
}

void reg_mark_eliminated(Registry *registry) {
    ++registry->eliminated;
}
