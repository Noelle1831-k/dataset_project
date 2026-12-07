#include "common.h"

void reg_clear(Registry *reg) {
    reg->realm_count = 0;
    reg->army_count = 0;
}

Realm *reg_find_realm(Registry *reg, const char *name) {
    int index = 0;
    while (index < reg->realm_count) {
        if (strcmp(reg->realms[index].name, name) == 0) {
            return &reg->realms[index];
        }
        ++index;
    }
    return NULL;
}

const Realm *reg_find_realm_const(const Registry *reg, const char *name) {
    int index = 0;
    while (index < reg->realm_count) {
        if (strcmp(reg->realms[index].name, name) == 0) {
            return &reg->realms[index];
        }
        ++index;
    }
    return NULL;
}

Army *reg_find_army(Registry *reg, const char *ident) {
    int index = 0;
    while (index < reg->army_count) {
        if (strcmp(reg->armies[index].ident, ident) == 0) {
            return &reg->armies[index];
        }
        ++index;
    }
    return NULL;
}

int reg_count_armies(const Registry *reg, const char *name) {
    int total = 0;
    int index = 0;
    while (index < reg->army_count) {
        if (strcmp(reg->armies[index].realm, name) == 0) {
            ++total;
        }
        ++index;
    }
    return total;
}

int64_t reg_living_troops(const Registry *reg, const char *name) {
    int64_t total = 0;
    int index = 0;
    while (index < reg->army_count) {
        if (strcmp(reg->armies[index].realm, name) == 0 &&
            strcmp(reg->armies[index].status, "home") == 0) {
            total += reg->armies[index].troops;
        }
        ++index;
    }
    return total;
}
