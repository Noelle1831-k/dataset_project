#include "common.h"

static bool vec_push(DeviceVec *vec, const Device *device) {
    if (vec->len == vec->cap) {
        size_t next = vec->cap == 0 ? 8 : vec->cap * 2;
        Device *grown = (Device *)realloc(vec->items, next * sizeof(Device));
        if (grown == NULL) {
            return false;
        }
        vec->items = grown;
        vec->cap = next;
    }
    vec->items[vec->len] = *device;
    vec->len += 1;
    return true;
}

void vec_free(DeviceVec *vec) {
    free(vec->items);
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

Device *reg_get(Registry *reg, const char *dev_id) {
    size_t index = 0;
    for (index = 0; index < reg->len; index += 1) {
        if (strcmp(reg->items[index].dev_id, dev_id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *dev_id) {
    size_t index = 0;
    for (index = 0; index < reg->len; index += 1) {
        if (strcmp(reg->items[index].dev_id, dev_id) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_add(Registry *reg, const Device *device) {
    if (reg_has(reg, device->dev_id)) {
        return ST_DUP;
    }
    if (reg->len == reg->cap) {
        size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
        Device *grown = (Device *)realloc(reg->items, next * sizeof(Device));
        if (grown == NULL) {
            return ST_EMPTY;
        }
        reg->items = grown;
        reg->cap = next;
    }
    reg->items[reg->len] = *device;
    reg->len += 1;
    reg->enrolled += 1;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *dev_id) {
    size_t index = 0;
    for (index = 0; index < reg->len; index += 1) {
        if (strcmp(reg->items[index].dev_id, dev_id) == 0) {
            size_t tail = reg->len - index - 1;
            if (tail > 0) {
                memmove(&reg->items[index], &reg->items[index + 1], tail * sizeof(Device));
            }
            reg->len -= 1;
            reg->removed += 1;
            return true;
        }
    }
    return false;
}

void reg_restore(Registry *reg, const Device *device) {
    Device *existing = reg_get(reg, device->dev_id);
    if (existing != NULL) {
        *existing = *device;
        return;
    }
    if (reg->len == reg->cap) {
        size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
        Device *grown = (Device *)realloc(reg->items, next * sizeof(Device));
        if (grown == NULL) {
            return;
        }
        reg->items = grown;
        reg->cap = next;
    }
    reg->items[reg->len] = *device;
    reg->len += 1;
}

size_t reg_size(const Registry *reg) {
    return reg->len;
}

int64_t reg_total_threats(const Registry *reg) {
    int64_t total = 0;
    size_t index = 0;
    for (index = 0; index < reg->len; index += 1) {
        total += reg->items[index].threats;
    }
    return total;
}

int64_t reg_blocked(const Registry *reg) {
    int64_t blocked = 0;
    size_t index = 0;
    for (index = 0; index < reg->len; index += 1) {
        blocked += reg->items[index].blocked;
    }
    return blocked;
}

static int cmp_by_id(const void *left, const void *right) {
    const Device *a = (const Device *)left;
    const Device *b = (const Device *)right;
    return strcmp(a->dev_id, b->dev_id);
}

void reg_ordered(const Registry *reg, DeviceVec *out) {
    size_t index = 0;
    vec_free(out);
    for (index = 0; index < reg->len; index += 1) {
        vec_push(out, &reg->items[index]);
    }
    if (out->len > 1) {
        qsort(out->items, out->len, sizeof(Device), cmp_by_id);
    }
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}
