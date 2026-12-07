#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Match *first = (const Match *)left;
    const Match *second = (const Match *)right;
    return strcmp(first->id, second->id);
}

const char *query_filter(const Store *store, bool has_sport, const char *sport,
                         bool has_minimum, int minimum, MatchList *out) {
    match_list_init(out);
    for (size_t index = 0; index < store->records.count; ++index) {
        const Match *record = &store->records.items[index];
        if (has_sport && strcmp(record->sport, sport) != 0) {
            continue;
        }
        if (has_minimum && record->rating < minimum) {
            continue;
        }
        if (!match_list_push(out, record)) {
            match_list_free(out);
            return "NOMEM";
        }
    }
    return NULL;
}

const char *query_list(const Store *store, bool has_sport, const char *sport,
                       bool has_minimum, int minimum, MatchList *out) {
    const char *error = query_filter(store, has_sport, sport, has_minimum, minimum, out);
    if (error != NULL) {
        return error;
    }
    if (out->count > 1) {
        qsort(out->items, out->count, sizeof(Match), compare_id);
    }
    return NULL;
}

int count_matches(const Store *store, bool has_sport, const char *sport) {
    int total = 0;
    for (size_t index = 0; index < store->records.count; ++index) {
        if (!has_sport || strcmp(store->records.items[index].sport, sport) == 0) {
            total += 1;
        }
    }
    return total;
}
