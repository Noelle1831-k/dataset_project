#include "app.h"

int history_record(History *history, const char *kind, const char *a, const char *b, long long num) {
    if (history->count > MAX_ENTRIES) {
        for (int i = 1; i < history->count; i += 1) {
            history->items[i - 1] = history->items[i];
        }
        history->count = MAX_ENTRIES;
    }
    Entry *entry = &history->items[history->count];
    memset(entry, 0, sizeof(Entry));
    history->seq += 1;
    entry->seq = history->seq;
    copy_field(entry->kind, kind, FIELD_LEN);
    copy_field(entry->a, a, FIELD_LEN);
    copy_field(entry->b, b, FIELD_LEN);
    entry->num = num;
    entry->hasSnap = 0;
    entry->hasPrev = 0;
    history->count += 1;
    return history->count - 1;
}

void history_attach_frame(History *history, int index, const Frame *frame) {
    if (index < 0 || index >= history->count) {
        return;
    }
    history->items[index].hasSnap = 1;
    history->items[index].snap = *frame;
}

void history_attach_prev(History *history, int index, int hasPrev, const char *prev) {
    if (index < 0 || index >= history->count) {
        return;
    }
    history->items[index].hasPrev = hasPrev;
    copy_field(history->items[index].prevPhoto, prev, FIELD_LEN);
}

int history_pop(History *history, Entry *out) {
    if (history->count == 0) {
        return 0;
    }
    *out = history->items[history->count - 1];
    history->count -= 1;
    return 1;
}

void history_render(History *history, int limit) {
    int total = history->count;
    int take = total;
    if (limit < take) {
        take = limit;
    }
    printf("HISTORY %d\n", total);
    int index = total - 1;
    int count = 0;
    while (index >= 0 && count < take) {
        Entry *entry = &history->items[index];
        const char *b = entry->b;
        if (strcmp(entry->kind, "FRAME") == 0 || strcmp(entry->kind, "DELETE") == 0 || strcmp(entry->kind, "CATEGORY") == 0) {
            b = "-";
        }
        printf("EV %d %s %s %s\n", entry->seq, entry->kind, entry->a, b);
        index -= 1;
        count += 1;
    }
}
