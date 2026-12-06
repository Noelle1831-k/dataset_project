#include "app.h"

bool matches_entry(const Entry *entry, const char *region, const char *kind,
                   long long min_quality) {
    if (strcmp(region, "*") != 0 && strcmp(entry->region, region) != 0) {
        return false;
    }
    if (strcmp(kind, "*") != 0 && strcmp(entry->kind, kind) != 0) {
        return false;
    }
    return entry->quality >= min_quality;
}

static int list_compare(const void *left_ptr, const void *right_ptr) {
    const Entry *left = (const Entry *)left_ptr;
    const Entry *right = (const Entry *)right_ptr;
    if (left->quality != right->quality) {
        return left->quality > right->quality ? -1 : 1;
    }
    if (left->popularity != right->popularity) {
        return left->popularity > right->popularity ? -1 : 1;
    }
    if (left->visits != right->visits) {
        return left->visits > right->visits ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int select_entries(const Store *store, const char *region, const char *kind,
                   long long min_quality, long long limit, Entry *out,
                   int capacity) {
    int count = store_snapshot(store, out, capacity);
    int kept = 0;
    int i = 0;
    while (i < count) {
        if (matches_entry(&out[i], region, kind, min_quality)) {
            out[kept] = out[i];
            kept += 1;
        }
        i += 1;
    }
    qsort(out, (size_t)kept, sizeof(Entry), list_compare);
    if (limit < (long long)kept) {
        kept = (int)limit;
    }
    return kept;
}

long long score_entry(const Entry *entry) {
    return entry->quality * 100 + entry->popularity;
}

void listing_row(const Entry *entry, char *out, size_t capacity) {
    snprintf(out, capacity, "%s %s %s %s %lld %lld %lld %lld",
             entry->id, entry->title, entry->region, entry->kind,
             entry->quality, entry->popularity, entry->visits,
             score_entry(entry));
}
