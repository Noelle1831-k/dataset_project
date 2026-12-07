#include "common.h"

static size_t find_index(const Registry *reg, const char *ident) {
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            return i;
        }
    }
    return SIZE_MAX;
}

static bool reserve(Registry *reg, size_t wanted) {
    if (wanted <= reg->cap) {
        return true;
    }
    size_t capacity = reg->cap == 0 ? 8 : reg->cap;
    while (capacity < wanted) {
        capacity *= 2;
    }
    Sample *items = realloc(reg->items, capacity * sizeof(Sample));
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->cap = capacity;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg_init(reg);
}

bool reg_add(Registry *reg, const Sample *sample) {
    if (find_index(reg, sample->ident) != SIZE_MAX) {
        return false;
    }
    if (!reserve(reg, reg->len + 1)) {
        return false;
    }
    reg->items[reg->len] = *sample;
    reg->len++;
    return true;
}

bool reg_update(Registry *reg, const Sample *sample) {
    size_t index = find_index(reg, sample->ident);
    if (index == SIZE_MAX) {
        return false;
    }
    reg->items[index] = *sample;
    return true;
}

bool reg_remove(Registry *reg, const char *ident) {
    size_t index = find_index(reg, ident);
    if (index == SIZE_MAX) {
        return false;
    }
    for (size_t i = index + 1; i < reg->len; i++) {
        reg->items[i - 1] = reg->items[i];
    }
    reg->len--;
    return true;
}

const Sample *reg_get(const Registry *reg, const char *ident) {
    size_t index = find_index(reg, ident);
    return index == SIZE_MAX ? NULL : &reg->items[index];
}

size_t reg_count(const Registry *reg) {
    return reg->len;
}

const Sample *reg_data(const Registry *reg) {
    return reg->items;
}

void reg_copy_samples(const Registry *reg, Sample **out, size_t *count) {
    *out = NULL;
    *count = reg->len;
    if (reg->len == 0) {
        return;
    }
    *out = malloc(reg->len * sizeof(Sample));
    if (*out != NULL) {
        memcpy(*out, reg->items, reg->len * sizeof(Sample));
    }
}

void reg_restore(Registry *reg, const Sample *samples, size_t count) {
    if (!reserve(reg, count)) {
        return;
    }
    if (count > 0 && samples != NULL) {
        memcpy(reg->items, samples, count * sizeof(Sample));
    }
    reg->len = count;
}
