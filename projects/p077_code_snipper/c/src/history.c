#include "app.h"

static void push_entry(History *history, const Entry *entry) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 0; i + 1 < history->count; i++) {
            history->entries[i] = history->entries[i + 1];
        }
        history->count = HISTORY_LIMIT - 1;
    }
    history->entries[history->count] = *entry;
    history->count++;
}

void history_init(History *history) {
    history->count = 0;
}

int history_size(const History *history) {
    return history->count;
}

void history_push(History *history, const Entry *entry) {
    push_entry(history, entry);
}

void history_record_add(History *history, const char *sid) {
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = 0;
    strcpy(entry.sid, sid);
    entry.has_before = 0;
    push_entry(history, &entry);
}

void history_record_update(History *history, const char *sid, const Snippet *before) {
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = 1;
    strcpy(entry.sid, sid);
    entry.has_before = 1;
    snippet_copy(&entry.before, before);
    push_entry(history, &entry);
}

void history_record_delete(History *history, const char *sid, const Snippet *before) {
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = 2;
    strcpy(entry.sid, sid);
    entry.has_before = 1;
    snippet_copy(&entry.before, before);
    push_entry(history, &entry);
}

void history_restore(Store *store, const Entry *entry) {
    store_remove(store, entry->sid, NULL);
    if (!entry->has_before) {
        return;
    }
    const Snippet *before = &entry->before;
    Snippet rebuilt;
    snippet_copy(&rebuilt, before);
    rebuilt.revs = before->revs;
    store_put(store, &rebuilt);
}

int history_undo(Store *store, History *history, int count) {
    int applied = 0;
    while (applied < count && history->count > 0) {
        history->count--;
        history_restore(store, &history->entries[history->count]);
        applied++;
    }
    return applied;
}
