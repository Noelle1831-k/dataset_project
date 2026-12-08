#include "common.h"

static int compare_entity_id(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    return strcmp(a->ident, b->ident);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_ready_count(const Registry *reg) {
    int i;
    int total = 0;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].state, "READY") == 0) {
            total++;
        }
    }
    return total;
}

Entity *reg_find(Registry *reg, const char *ident) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

const Entity *reg_find_const(const Registry *reg, const char *ident) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *ident) {
    return reg_find_const(reg, ident) != NULL;
}

bool reg_add(Registry *reg, const Entity *entity) {
    if (reg_has(reg, entity->ident) || reg->count >= MAX_ENTITIES) {
        return false;
    }
    reg->items[reg->count] = *entity;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *ident) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            int j;
            for (j = i; j + 1 < reg->count; j++) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

int reg_ordered(const Registry *reg, Entity *out, int capacity) {
    int i;
    int count = reg->count < capacity ? reg->count : capacity;
    for (i = 0; i < count; i++) {
        out[i] = reg->items[i];
    }
    qsort(out, (size_t)count, sizeof(Entity), compare_entity_id);
    return count;
}

void reg_snapshot(const Registry *reg, Registry *out) {
    *out = *reg;
}

void reg_restore(Registry *reg, const Registry *snapshot) {
    *reg = *snapshot;
}
