#include "app.h"

void history_init(History *h)
{
    h->entries = NULL;
    h->count = 0;
    h->cap = 0;
}

static int history_reserve(History *h)
{
    if (h->count < h->cap) {
        return 1;
    }
    int next = h->cap == 0 ? 8 : h->cap * 2;
    HistoryEntry *grown = (HistoryEntry *)realloc(h->entries, (size_t)next * sizeof(HistoryEntry));
    if (grown == NULL) {
        return 0;
    }
    h->entries = grown;
    h->cap = next;
    return 1;
}

void history_record(History *h, const Store *st, const char *op)
{
    if (!history_reserve(h)) {
        return;
    }
    HistoryEntry *entry = &h->entries[h->count];
    memset(entry, 0, sizeof(HistoryEntry));
    strncpy(entry->op, op, OP_CAP - 1);
    entry->op[OP_CAP - 1] = '\0';
    store_clone(&entry->snap, st);
    h->count += 1;
    while (h->count > HISTORY_LIMIT) {
        store_free(&h->entries[0].snap);
        int move = 1;
        while (move < h->count) {
            h->entries[move - 1] = h->entries[move];
            move += 1;
        }
        h->count -= 1;
    }
}

int history_undo(History *h, Store *st, char *op_out, size_t cap)
{
    if (h->count == 0) {
        return 0;
    }
    HistoryEntry *entry = &h->entries[h->count - 1];
    strncpy(op_out, entry->op, cap - 1);
    op_out[cap - 1] = '\0';
    store_free(st);
    *st = entry->snap;
    h->count -= 1;
    return 1;
}

void history_clear(History *h)
{
    int i = 0;
    while (i < h->count) {
        store_free(&h->entries[i].snap);
        i += 1;
    }
    free(h->entries);
    history_init(h);
}
