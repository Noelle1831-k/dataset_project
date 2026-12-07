#include "common.h"

static unsigned reg_hash(const char *key) {
    unsigned value = 5381u;
    for (const char *p = key; *p != '\0'; p++) value = value * 33u + (unsigned char)*p;
    return value & 127u;
}

static void reg_rebuild(Registry *reg) {
    for (int i = 0; i < 128; i++) {
        reg->index[i].key[0] = '\0';
        reg->index[i].slot = -1;
    }
    for (int slot = 0; slot < reg->count; slot++) {
        unsigned probe = reg_hash(reg->items[slot].id);
        while (reg->index[probe].slot >= 0) probe = (probe + 1u) & 127u;
        strcpy(reg->index[probe].key, reg->items[slot].id);
        reg->index[probe].slot = slot;
    }
}

void reg_init(Registry *reg) { reg->count = 0; reg_rebuild(reg); }

Territory *reg_get(Registry *reg, const char *id) {
    unsigned probe = reg_hash(id);
    for (unsigned step = 0; step < 128u; step++) {
        int slot = reg->index[probe].slot;
        if (slot < 0) return NULL;
        if (strcmp(reg->index[probe].key, id) == 0) return &reg->items[slot];
        probe = (probe + 1u) & 127u;
    }
    return NULL;
}

int reg_count(const Registry *reg) { return reg->count; }

bool reg_add(Registry *reg, const Territory *item) {
    if (reg->count >= DOM_MAX_TERRITORIES) return false;
    reg->items[reg->count] = *item;
    reg->count++;
    reg_rebuild(reg);
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int slot = 0; slot < reg->count; slot++) {
        if (strcmp(reg->items[slot].id, id) == 0) {
            for (int i = slot; i + 1 < reg->count; i++) reg->items[i] = reg->items[i + 1];
            reg->count--;
            reg_rebuild(reg);
            return true;
        }
    }
    return false;
}

void reg_clear(Registry *reg) { reg->count = 0; reg_rebuild(reg); }

void reg_restore(Registry *reg, const Territory *items, int count) {
    reg->count = count;
    for (int i = 0; i < count; i++) reg->items[i] = items[i];
    reg_rebuild(reg);
}
