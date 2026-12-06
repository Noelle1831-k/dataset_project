#include "app.h"

void history_init(History *h) {
    h->top = 0;
}

void history_record(History *h, int op, const char *wid, int old, const Item *rec) {
    if (h->top >= MAX_HISTORY) {
        return;
    }
    HistEntry *entry = &h->entries[h->top];
    entry->op = op;
    entry->old = old;
    snprintf(entry->id, sizeof(entry->id), "%s", wid);
    if (rec != NULL) {
        entry->rec = *rec;
    } else {
        memset(&entry->rec, 0, sizeof(Item));
    }
    h->top += 1;
}

void history_undo(History *h, Store *st) {
    if (h->top == 0) {
        printf("ERR NO_UNDO\n");
        return;
    }
    h->top -= 1;
    HistEntry *entry = &h->entries[h->top];
    if (entry->op == 0) {
        store_remove(st, entry->id);
        printf("OK UNDO ADD %s\n", entry->id);
    } else if (entry->op == 1) {
        Item *rec = store_get(st, entry->id);
        if (rec != NULL) {
            rec->score = entry->old;
        }
        printf("OK UNDO UPDATE %s\n", entry->id);
    } else if (entry->op == 2) {
        store_put(st, &entry->rec);
        printf("OK UNDO DEL %s\n", entry->id);
    } else {
        printf("ERR NO_UNDO\n");
    }
}
