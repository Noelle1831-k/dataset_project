#include "app.h"

FileEntry make_entry(const char *fid, const char *lang, const char *kind,
                     int loc, int blank, int comment, int cplx) {
    FileEntry entry;
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.id, sizeof(entry.id), fid);
    copy_text(entry.lang, sizeof(entry.lang), lang);
    copy_text(entry.kind, sizeof(entry.kind), kind);
    entry.loc = loc;
    entry.blank = blank;
    entry.comment = comment;
    entry.cplx = cplx;
    return entry;
}

int code_lines(const FileEntry *entry) {
    return entry->loc - entry->blank - entry->comment;
}

bool valid_entry(const FileEntry *entry) {
    if (entry->id[0] == '\0') {
        return false;
    }
    if (entry->loc < 1 || entry->blank < 0 || entry->comment < 0) {
        return false;
    }
    if (entry->blank + entry->comment > entry->loc) {
        return false;
    }
    if (entry->cplx < 0) {
        return false;
    }
    return true;
}

void store_init(Store *store) {
    store->count = 0;
    store->revision = 0;
}

int store_size(const Store *store) {
    return store->count;
}

int store_find(const Store *store, const char *fid) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(store->items[mid].id, fid);
        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

bool store_has(const Store *store, const char *fid) {
    return store_find(store, fid) >= 0;
}

FileEntry *store_get(Store *store, const char *fid) {
    int index = store_find(store, fid);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_put(Store *store, const FileEntry *entry) {
    int index = store_find(store, entry->id);
    int pos = 0;
    if (index >= 0) {
        store->items[index] = *entry;
        store->revision += 1;
        return true;
    }
    if (store->count >= MAX_FILES) {
        return false;
    }
    pos = store->count;
    while (pos > 0 && strcmp(store->items[pos - 1].id, entry->id) > 0) {
        store->items[pos] = store->items[pos - 1];
        pos -= 1;
    }
    store->items[pos] = *entry;
    store->count += 1;
    store->revision += 1;
    return true;
}

bool store_remove(Store *store, const char *fid) {
    int index = store_find(store, fid);
    int pos = 0;
    if (index < 0) {
        return false;
    }
    for (pos = index; pos + 1 < store->count; pos += 1) {
        store->items[pos] = store->items[pos + 1];
    }
    store->count -= 1;
    store->revision += 1;
    return true;
}

void store_snapshot(const Store *store, Snapshot *snap) {
    snap->count = store->count;
    memcpy(snap->items, store->items, (size_t)store->count * sizeof(FileEntry));
}

void store_restore(Store *store, const Snapshot *snap) {
    store->count = snap->count;
    memcpy(store->items, snap->items, (size_t)snap->count * sizeof(FileEntry));
    store->revision += 1;
}
