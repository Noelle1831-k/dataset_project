#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_intern(Registry *reg, const char *word) {
    for (int index = 0; index < reg->pool.count; ++index) {
        if (strcmp(reg->pool.items[index], word) == 0) return index;
    }
    if (reg->pool.count >= MAX_TOKEN_POOL) return -1;
    const int ident = reg->pool.count;
    const size_t len = strlen(word);
    memcpy(reg->pool.items[ident], word, len + 1);
    reg->pool.count += 1;
    return ident;
}

const char *reg_word(const Registry *reg, int ident) {
    if (ident < 0 || ident >= reg->pool.count) return "?";
    return reg->pool.items[ident];
}

int reg_size(const Registry *reg) {
    return reg->count;
}

DomFile *reg_find(Registry *reg, const char *name) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->files[index].name, name) == 0) return &reg->files[index];
    }
    return NULL;
}

bool reg_add(Registry *reg, const char *name, const int *ids, int ntok) {
    if (reg->count >= MAX_FILES || reg_find(reg, name) != NULL) return false;
    DomFile *slot = &reg->files[reg->count];
    if (dom_make_file(name, ids, ntok, slot) != ST_OK) return false;
    reg->count += 1;
    return true;
}

bool reg_drop(Registry *reg, const char *name) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->files[index].name, name) != 0) continue;
        for (int move = index + 1; move < reg->count; ++move) {
            reg->files[move - 1] = reg->files[move];
        }
        reg->count -= 1;
        return true;
    }
    return false;
}

bool reg_set_tokens(Registry *reg, const char *name, const int *ids, int ntok) {
    DomFile *file = reg_find(reg, name);
    if (file == NULL) return false;
    for (int index = 0; index < ntok; ++index) file->token_ids[index] = ids[index];
    file->ntok = ntok;
    return true;
}

void reg_restore(Registry *reg, const char *name, const int *ids, int ntok) {
    DomFile *file = reg_find(reg, name);
    if (file != NULL) {
        reg_set_tokens(reg, name, ids, ntok);
        return;
    }
    if (reg->count >= MAX_FILES) return;
    DomFile *slot = &reg->files[reg->count];
    if (dom_make_file(name, ids, ntok, slot) == ST_OK) reg->count += 1;
}

static int file_ptr_cmp(const void *lhs, const void *rhs) {
    const DomFile *left = *(const DomFile *const *)lhs;
    const DomFile *right = *(const DomFile *const *)rhs;
    return strcmp(left->name, right->name);
}

int reg_order(const Registry *reg, const DomFile **out, int cap) {
    const int count = reg->count < cap ? reg->count : cap;
    for (int index = 0; index < count; ++index) out[index] = &reg->files[index];
    qsort(out, (size_t)count, sizeof(out[0]), file_ptr_cmp);
    return count;
}

int64_t reg_total_tokens(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) {
        total += (int64_t)reg->files[index].ntok;
    }
    return total;
}
