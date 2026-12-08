#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const CharacterClass *a = (const CharacterClass *)left;
    const CharacterClass *b = (const CharacterClass *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

CharacterClass *reg_find(Registry *reg, const char *id) {
    reg->lookups++;
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const CharacterClass *entry) {
    if (reg->count >= MAX_ENTITIES || reg_find(reg, entry->id) != NULL) {
        return false;
    }
    reg->items[reg->count] = *entry;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            for (int j = i; j + 1 < reg->count; j++) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

bool reg_replace(Registry *reg, const CharacterClass *entry) {
    CharacterClass *found = reg_find(reg, entry->id);
    if (found == NULL) {
        return false;
    }
    *found = *entry;
    return true;
}

int reg_all(Registry *reg, CharacterClass *out, int capacity) {
    int count = reg->count < capacity ? reg->count : capacity;
    for (int i = 0; i < count; i++) {
        out[i] = reg->items[i];
    }
    qsort(out, (size_t)count, sizeof(CharacterClass), compare_ids);
    return count;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_role_counts(const Registry *reg, int64_t counts[4]) {
    for (int i = 0; i < 4; i++) {
        counts[i] = 0;
    }
    for (int i = 0; i < reg->count; i++) {
        int index = dom_role_index(reg->items[i].role);
        if (index >= 0 && index < 4) {
            counts[index]++;
        }
    }
}

void reg_snapshot(const Registry *reg, Registry *out) {
    *out = *reg;
}

void reg_restore(Registry *reg, const Registry *snapshot) {
    *reg = *snapshot;
}
