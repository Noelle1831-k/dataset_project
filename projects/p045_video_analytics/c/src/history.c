#include "app.h"

static int history_reserve(Store *st) {
    if (st->hist_count < st->hist_cap) {
        return 1;
    }
    int cap = st->hist_cap > 0 ? st->hist_cap * 2 : 8;
    HistoryEntry *grown = (HistoryEntry *)realloc(st->history, (size_t)cap * sizeof(HistoryEntry));
    if (grown == NULL) {
        return 0;
    }
    st->history = grown;
    st->hist_cap = cap;
    return 1;
}

void record_mutation(Store *st, const char *kind, const char *vid, int existed, const Video *snapshot) {
    if (!history_reserve(st)) {
        return;
    }
    HistoryEntry *entry = &st->history[st->hist_count];
    entry->existed = existed;
    entry->has_snapshot = 0;
    strncpy(entry->kind, kind, KIND_LEN - 1);
    entry->kind[KIND_LEN - 1] = '\0';
    strncpy(entry->vid, vid, NAME_LEN - 1);
    entry->vid[NAME_LEN - 1] = '\0';
    entry->snapshot.segs = NULL;
    entry->snapshot.seg_count = 0;
    entry->snapshot.seg_cap = 0;
    if (existed && snapshot != NULL) {
        clone_video(snapshot, &entry->snapshot);
        entry->has_snapshot = 1;
    }
    st->hist_count = st->hist_count + 1;
}

long long history_size(const Store *st) {
    return (long long)st->hist_count;
}

const char *peek_action(const Store *st) {
    if (st->hist_count == 0) {
        return "";
    }
    return st->history[st->hist_count - 1].kind;
}

long long apply_undo(Store *st, long long n) {
    long long applied = 0;
    while (applied < n) {
        if (st->hist_count == 0) {
            break;
        }
        HistoryEntry entry = st->history[st->hist_count - 1];
        st->hist_count = st->hist_count - 1;
        if (entry.existed && entry.has_snapshot) {
            store_insert(st, &entry.snapshot);
        } else {
            store_remove(st, entry.vid);
        }
        if (entry.has_snapshot) {
            video_free(&entry.snapshot);
        }
        applied = applied + 1;
    }
    return applied;
}

long long count_actions(const Store *st, const char *kind) {
    long long total = 0;
    int i = 0;
    while (i < st->hist_count) {
        if (strcmp(st->history[i].kind, kind) == 0) {
            total = total + 1;
        }
        i += 1;
    }
    return total;
}
