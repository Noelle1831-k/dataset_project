#include "common.h"

typedef struct {
    int64_t seq;
    int idx;
} SeqPair;

static SeqPair sort_scratch[MAX_ENTRIES];

static int compare_seq(const void *left, const void *right)
{
    const SeqPair *a = (const SeqPair *)left;
    const SeqPair *b = (const SeqPair *)right;
    if (a->seq < b->seq) {
        return -1;
    }
    if (a->seq > b->seq) {
        return 1;
    }
    return 0;
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
    reg->next_seq = 1;
}

DomEntry *reg_find(Registry *reg, const char *sid)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

const DomEntry *reg_find_c(const Registry *reg, const char *sid)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *sid)
{
    return reg_find_c(reg, sid) != NULL;
}

int64_t reg_seq(const Registry *reg, const char *sid)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            return reg->seq[i];
        }
    }
    return 0;
}

int reg_size(const Registry *reg)
{
    return reg->count;
}

bool reg_full(const Registry *reg)
{
    return reg->count >= MAX_ENTRIES;
}

bool reg_add(Registry *reg, const DomEntry *entry, int64_t seq)
{
    if (reg->count >= MAX_ENTRIES || reg_has(reg, entry->sid)) {
        return false;
    }
    int64_t slot = seq;
    if (slot < 0) {
        slot = reg->next_seq;
        reg->next_seq += 1;
    } else if (reg->next_seq <= slot) {
        reg->next_seq = slot + 1;
    }
    reg->items[reg->count] = *entry;
    reg->seq[reg->count] = slot;
    reg->count += 1;
    reg->c_log += 1;
    return true;
}

bool reg_replace(Registry *reg, const DomEntry *entry, int64_t seq)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].sid, entry->sid) == 0) {
            reg->items[i] = *entry;
            if (seq >= 0) {
                reg->seq[i] = seq;
            }
            reg->c_update += 1;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *reg, const char *sid)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            int last = reg->count - 1;
            reg->items[i] = reg->items[last];
            reg->seq[i] = reg->seq[last];
            reg->count = last;
            reg->c_remove += 1;
            return true;
        }
    }
    return false;
}

int reg_all(const Registry *reg, DomEntry *out, int cap)
{
    if (reg->count > MAX_ENTRIES) {
        return 0;
    }
    for (int i = 0; i < reg->count; i += 1) {
        sort_scratch[i].seq = reg->seq[i];
        sort_scratch[i].idx = i;
    }
    qsort(sort_scratch, (size_t)reg->count, sizeof(SeqPair), compare_seq);
    int n = reg->count;
    if (n > cap) {
        n = cap;
    }
    for (int i = 0; i < n; i += 1) {
        out[i] = reg->items[sort_scratch[i].idx];
    }
    return n;
}
