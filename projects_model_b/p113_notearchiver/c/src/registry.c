#include "common.h"

Registry *reg_create(void) {
    return (Registry *)calloc(1, sizeof(Registry));
}

void reg_destroy(Registry *reg) {
    free(reg);
}

static int find_index(Registry *reg, const char *nid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->notes[i].nid, nid) == 0) {
            return i;
        }
    }
    return -1;
}

static void order_track(Registry *reg, const char *nid) {
    for (int i = 0; i < reg->order_count; ++i) {
        if (strcmp(reg->order[i], nid) == 0) {
            return;
        }
    }
    if (reg->order_count < NA_MAX_NOTES) {
        snprintf(reg->order[reg->order_count], NA_MAX_IDENT + 1, "%s", nid);
        reg->order_count += 1;
    }
}

Note *reg_get(Registry *reg, const char *nid) {
    const int index = find_index(reg, nid);
    if (index < 0) {
        return NULL;
    }
    return &reg->notes[index];
}

bool reg_has(const Registry *reg, const char *nid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->notes[i].nid, nid) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add(Registry *reg, const Note *note) {
    if (find_index(reg, note->nid) >= 0 || reg->count >= NA_MAX_NOTES) {
        return false;
    }
    reg->notes[reg->count] = *note;
    reg->count += 1;
    order_track(reg, note->nid);
    return true;
}

void reg_put(Registry *reg, const Note *note) {
    const int index = find_index(reg, note->nid);
    if (index < 0) {
        if (reg->count < NA_MAX_NOTES) {
            reg->notes[reg->count] = *note;
            reg->count += 1;
        }
    } else {
        reg->notes[index] = *note;
    }
    order_track(reg, note->nid);
}

bool reg_drop(Registry *reg, const char *nid) {
    const int index = find_index(reg, nid);
    if (index < 0) {
        return false;
    }
    if (index + 1 < reg->count) {
        memmove(&reg->notes[index], &reg->notes[index + 1],
                sizeof(Note) * (size_t)(reg->count - index - 1));
    }
    reg->count -= 1;
    if (reg->order_count > 0 && strcmp(reg->order[reg->order_count - 1], nid) == 0) {
        reg->order_count -= 1;
    }
    return true;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int reg_all(Registry *reg, Note *out, int cap) {
    int total = 0;
    for (int i = 0; i < reg->order_count && total < cap; ++i) {
        const int index = find_index(reg, reg->order[i]);
        if (index >= 0) {
            out[total] = reg->notes[index];
            total += 1;
        }
    }
    return total;
}
