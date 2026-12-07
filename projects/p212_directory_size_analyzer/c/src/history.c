#include "app.h"

void history_push(History *journal, const HistoryEntry *entry) {
    if (journal->count >= journal->limit) {
        int move = 0;
        while (move < journal->count - 1) {
            journal->entries[move] = journal->entries[move + 1];
            move += 1;
        }
        journal->count -= 1;
        journal->dropped += 1;
    }
    journal->entries[journal->count] = *entry;
    journal->count += 1;
}

const HistoryEntry *history_peek(const History *journal) {
    if (journal->count == 0) {
        return NULL;
    }
    return &journal->entries[journal->count - 1];
}

bool history_pop(History *journal, HistoryEntry *out) {
    if (journal->count == 0) {
        return false;
    }
    *out = journal->entries[journal->count - 1];
    journal->count -= 1;
    return true;
}

static bool needs_capacity(int kind) {
    return kind == KIND_DEL || kind == KIND_PURGE;
}

void history_replay(Store *store, History *journal, char *out, int cap) {
    const HistoryEntry *peeked = history_peek(journal);
    if (peeked == NULL) {
        snprintf(out, (size_t)cap, "ERR EMPTY_HISTORY");
        return;
    }
    if (needs_capacity(peeked->kind) && store_is_full(store)) {
        snprintf(out, (size_t)cap, "ERR CAPACITY");
        return;
    }
    HistoryEntry entry;
    if (!history_pop(journal, &entry)) {
        snprintf(out, (size_t)cap, "ERR EMPTY_HISTORY");
        return;
    }
    if (entry.kind == KIND_ADD) {
        store_drop(store, entry.id);
        snprintf(out, (size_t)cap, "OK UNDO ADD %lld", entry.id);
        return;
    }
    if (entry.kind == KIND_UPDATE) {
        Dir *record = store_find(store, entry.id);
        if (record == NULL) {
            snprintf(out, (size_t)cap, "ERR NOT_FOUND");
            return;
        }
        record->size = entry.before;
        snprintf(out, (size_t)cap, "OK UNDO UPDATE %lld %lld", entry.id, record->size);
        return;
    }
    if (entry.kind == KIND_DEL) {
        int index = 0;
        while (index < entry.count) {
            store_insert(store, &entry.records[index]);
            index += 1;
        }
        snprintf(out, (size_t)cap, "OK UNDO DEL %lld %lld", entry.id, entry.before);
        return;
    }
    int restored = 0;
    int index = 0;
    while (index < entry.count) {
        store_insert(store, &entry.records[index]);
        restored += 1;
        index += 1;
    }
    snprintf(out, (size_t)cap, "OK UNDO PURGE %s %d", entry.owner, restored);
}
