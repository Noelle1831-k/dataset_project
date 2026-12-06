#include "app.h"

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const Entry *left = (const Entry *)left_ptr;
    const Entry *right = (const Entry *)right_ptr;
    long long left_score = score_entry(left);
    long long right_score = score_entry(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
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

int rank_entries(const Store *store, long long limit, const char *region,
                 const char *kind, Entry *out, int capacity) {
    int count = store_snapshot(store, out, capacity);
    int kept = 0;
    int i = 0;
    while (i < count) {
        if (matches_entry(&out[i], region, kind, 0)) {
            out[kept] = out[i];
            kept += 1;
        }
        i += 1;
    }
    qsort(out, (size_t)kept, sizeof(Entry), rank_compare);
    if (limit < (long long)kept) {
        kept = (int)limit;
    }
    return kept;
}

void rank_row(long long position, const Entry *entry, char *out,
              size_t capacity) {
    snprintf(out, capacity, "%lld %s %s %s %s %lld",
             position, entry->id, entry->title, entry->region, entry->kind,
             score_entry(entry));
}
