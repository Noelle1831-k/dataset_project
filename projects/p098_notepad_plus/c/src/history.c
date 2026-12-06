#include "app.h"

static int ensure_entry_cap(History *history, int wanted) {
    int next = history->cap == 0 ? 4 : history->cap;
    HistoryEntry *grown = NULL;
    if (wanted <= history->cap) {
        return 1;
    }
    while (next < wanted) {
        next *= 2;
    }
    grown = (HistoryEntry *)realloc(history->items, sizeof(HistoryEntry) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    history->items = grown;
    history->cap = next;
    return 1;
}

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->cap = 0;
}

void history_free(History *history) {
    int index = 0;
    while (index < history->count) {
        doc_free(&history->items[index].snapshot);
        index += 1;
    }
    free(history->items);
    history->items = NULL;
    history->count = 0;
    history->cap = 0;
}

int history_record(History *history, Workspace *workspace, int doc_id) {
    HistoryEntry *entry = NULL;
    Doc *doc = workspace_find(workspace, doc_id);
    if (!ensure_entry_cap(history, history->count + 1)) {
        return 0;
    }
    entry = &history->items[history->count];
    doc_zero(&entry->snapshot);
    entry->doc_id = doc_id;
    entry->existed = doc != NULL;
    if (doc != NULL && !doc_clone(&entry->snapshot, doc)) {
        return 0;
    }
    history->count += 1;
    return 1;
}

int history_undo(History *history, Workspace *workspace, int steps) {
    int undone = 0;
    while (undone < steps && history->count > 0) {
        HistoryEntry entry = history->items[history->count - 1];
        history->count -= 1;
        workspace_remove(workspace, entry.doc_id);
        if (entry.existed) {
            workspace_put_clone(workspace, &entry.snapshot);
        }
        doc_free(&entry.snapshot);
        undone += 1;
    }
    return undone;
}

int history_depth(const History *history) {
    return history->count;
}
