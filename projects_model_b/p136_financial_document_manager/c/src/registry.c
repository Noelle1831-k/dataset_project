#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
    memset(reg->docs, 0, sizeof(reg->docs));
}

int reg_count(const Registry *reg) {
    return reg->count;
}

const Document *reg_find(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->docs[index].id, id) == 0) {
            return &reg->docs[index];
        }
    }
    return NULL;
}

bool reg_insert(Registry *reg, const Document *doc) {
    if (reg->count >= MAX_DOCS || reg_find(reg, doc->id) != NULL) {
        return false;
    }
    dom_clone(doc, &reg->docs[reg->count]);
    reg->count += 1;
    return true;
}

bool reg_replace(Registry *reg, const Document *doc) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->docs[index].id, doc->id) == 0) {
            dom_clone(doc, &reg->docs[index]);
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->docs[index].id, id) == 0) {
            for (int move = index; move + 1 < reg->count; move++) {
                dom_clone(&reg->docs[move + 1], &reg->docs[move]);
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_records(const Registry *reg, Document *out, int *count) {
    for (int index = 0; index < reg->count; index++) {
        dom_clone(&reg->docs[index], &out[index]);
    }
    *count = reg->count;
}

void reg_restore(Registry *reg, const Document *docs, int count) {
    reg->count = 0;
    for (int index = 0; index < count; index++) {
        dom_clone(&docs[index], &reg->docs[index]);
    }
    reg->count = count;
}
