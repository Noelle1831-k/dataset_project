#include "common.h"

void reg_init(Registry *reg)
{
    reg->items = NULL;
    reg->size = 0;
    reg->cap = 0;
    reg->seq = 0;
    reg->mutations = 0;
}

void reg_free(Registry *reg)
{
    free(reg->items);
    reg->items = NULL;
    reg->size = 0;
    reg->cap = 0;
}

void rl_init(RecordList *list)
{
    list->items = NULL;
    list->size = 0;
    list->cap = 0;
}

void rl_free(RecordList *list)
{
    free(list->items);
    list->items = NULL;
    list->size = 0;
    list->cap = 0;
}

int rl_push(RecordList *list, const Record *record)
{
    if (list->size == list->cap) {
        size_t next = list->cap == 0 ? 8 : list->cap * 2;
        Record *grown = (Record *)realloc(list->items, next * sizeof(Record));
        if (grown == NULL) {
            return 0;
        }
        list->items = grown;
        list->cap = next;
    }
    list->items[list->size] = *record;
    list->size++;
    return 1;
}

static size_t reg_lower_bound(const Registry *reg, int64_t rid)
{
    size_t low = 0;
    size_t high = reg->size;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (reg->items[mid].rid < rid) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

static int reg_reserve(Registry *reg, size_t need)
{
    if (need <= reg->cap) {
        return 1;
    }
    size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
    while (next < need) {
        next *= 2;
    }
    Record *grown = (Record *)realloc(reg->items, next * sizeof(Record));
    if (grown == NULL) {
        return 0;
    }
    reg->items = grown;
    reg->cap = next;
    return 1;
}

bool reg_contains(const Registry *reg, int64_t rid)
{
    if (reg->size == 0) {
        return false;
    }
    size_t at = reg_lower_bound(reg, rid);
    return at < reg->size && reg->items[at].rid == rid;
}

int reg_add(Registry *reg, const Record *record)
{
    if (reg_contains(reg, record->rid)) {
        return 0;
    }
    if (!reg_reserve(reg, reg->size + 1)) {
        return 0;
    }
    size_t at = reg_lower_bound(reg, record->rid);
    if (at < reg->size) {
        memmove(&reg->items[at + 1], &reg->items[at], (reg->size - at) * sizeof(Record));
    }
    reg->items[at] = *record;
    reg->size++;
    if (record->seq > reg->seq) {
        reg->seq = record->seq;
    }
    return 1;
}

int reg_replace(Registry *reg, const Record *record)
{
    if (!reg_contains(reg, record->rid)) {
        return 0;
    }
    reg->items[reg_lower_bound(reg, record->rid)] = *record;
    return 1;
}

const Record *reg_get(const Registry *reg, int64_t rid)
{
    if (!reg_contains(reg, rid)) {
        return NULL;
    }
    return &reg->items[reg_lower_bound(reg, rid)];
}

Record *reg_get_mut(Registry *reg, int64_t rid)
{
    if (!reg_contains(reg, rid)) {
        return NULL;
    }
    return &reg->items[reg_lower_bound(reg, rid)];
}

int reg_remove(Registry *reg, int64_t rid)
{
    if (!reg_contains(reg, rid)) {
        return 0;
    }
    size_t at = reg_lower_bound(reg, rid);
    if (at + 1 < reg->size) {
        memmove(&reg->items[at], &reg->items[at + 1],
                (reg->size - at - 1) * sizeof(Record));
    }
    reg->size--;
    return 1;
}

size_t reg_count(const Registry *reg)
{
    return reg->size;
}

int64_t reg_next_seq(Registry *reg)
{
    reg->seq++;
    return reg->seq;
}

void reg_count_mutation(Registry *reg)
{
    reg->mutations++;
}

static int rl_compare_seq(const void *left, const void *right)
{
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->seq < b->seq) {
        return -1;
    }
    if (a->seq > b->seq) {
        return 1;
    }
    return 0;
}

void reg_records(const Registry *reg, RecordList *out)
{
    rl_init(out);
    for (size_t i = 0; i < reg->size; i++) {
        if (!rl_push(out, &reg->items[i])) {
            return;
        }
    }
    if (out->size > 1) {
        qsort(out->items, out->size, sizeof(Record), rl_compare_seq);
    }
}
