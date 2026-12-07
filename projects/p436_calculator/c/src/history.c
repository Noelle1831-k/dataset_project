#include "app.h"

void hist_init(History *hist) {
    hist->count = 0;
    hist->seq = 0;
}

void hist_record(History *hist, const char *kind, const char *name, bool existed, long long previous) {
    if (hist->count >= MAX_HIST) {
        return;
    }
    hist->seq += 1;
    Entry *entry = &hist->entries[hist->count];
    entry->seq = hist->seq;
    strncpy(entry->kind, kind, (size_t)7);
    entry->kind[7] = '\0';
    strncpy(entry->name, name, (size_t)NAME_LIMIT);
    entry->name[NAME_LIMIT] = '\0';
    entry->existed = existed;
    entry->prev = previous;
    entry->text[0] = '\0';
    hist->count += 1;
}

int hist_size(const History *hist) {
    return hist->count;
}

int hist_tail(const History *hist, int limit, Entry *out, int max) {
    if (hist->count == 0 || limit <= 0) {
        return 0;
    }
    int start = hist->count - limit;
    if (start < 0) {
        start = 0;
    }
    int n = 0;
    int i = start;
    while (i < hist->count && n < max) {
        out[n] = hist->entries[i];
        n += 1;
        i += 1;
    }
    return n;
}

bool hist_undo(History *hist, Store *store, char *kind, char *name) {
    if (hist->count == 0) {
        return false;
    }
    Entry entry = hist->entries[hist->count - 1];
    hist->count -= 1;
    if (entry.existed) {
        store_put(store, entry.name, entry.prev);
    } else {
        store_remove(store, entry.name);
    }
    strncpy(kind, entry.kind, (size_t)7);
    kind[7] = '\0';
    strncpy(name, entry.name, (size_t)NAME_LIMIT);
    name[NAME_LIMIT] = '\0';
    return true;
}

void hist_annotate_text(History *hist, const char *text) {
    if (hist->count == 0) {
        return;
    }
    strncpy(hist->entries[hist->count - 1].text, text, (size_t)159);
    hist->entries[hist->count - 1].text[159] = '\0';
}
