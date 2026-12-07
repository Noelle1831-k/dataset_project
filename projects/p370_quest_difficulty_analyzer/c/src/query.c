#include "app.h"

int parse_filters(char tokens[][MAX_TOKEN], int ntok, QueryFilters *out) {
    int argc = ntok - 1;
    out->ok = 0;
    out->error = "ERR BAD_ARGS";
    out->low = 0;
    out->high = 10000;
    out->limit = 10000;
    strncpy(out->grade, "ANY", sizeof(out->grade) - 1);
    out->grade[sizeof(out->grade) - 1] = '\0';
    if (argc == 0) {
        out->ok = 1;
        return 1;
    }
    if (argc != 4) {
        return 0;
    }
    if (strcmp(tokens[1], "ANY") != 0 && grade_index(tokens[1]) < 0) {
        out->error = "ERR BAD_GRADE";
        return 0;
    }
    long long low = 0;
    long long high = 0;
    long long limit = 0;
    if (!parse_uint(tokens[2], &low) || !parse_uint(tokens[3], &high) || !parse_uint(tokens[4], &limit)) {
        return 0;
    }
    if (!in_range_ll(low, 0, 10000) || !in_range_ll(high, 0, 10000)) {
        out->error = "ERR RANGE";
        return 0;
    }
    if (low > high) {
        out->error = "ERR RANGE";
        return 0;
    }
    if (!in_range_ll(limit, 1, 10000)) {
        out->error = "ERR RANGE";
        return 0;
    }
    out->ok = 1;
    strncpy(out->grade, tokens[1], sizeof(out->grade) - 1);
    out->grade[sizeof(out->grade) - 1] = '\0';
    out->low = low;
    out->high = high;
    out->limit = limit;
    return 1;
}

size_t collect_entries(Store *store, const QueryFilters *filters, RankEntry *entries) {
    size_t found = 0;
    size_t i = 0;
    while (i < store->count) {
        Quest *quest = store->items[i];
        i += 1;
        if (quest->deleted) {
            continue;
        }
        long long difficulty = compute_difficulty(quest);
        if (difficulty < filters->low || difficulty > filters->high) {
            continue;
        }
        if (strcmp(filters->grade, "ANY") != 0 && strcmp(grade_of(difficulty), filters->grade) != 0) {
            continue;
        }
        entries[found].difficulty = difficulty;
        entries[found].quest = quest;
        found += 1;
    }
    return found;
}

void cmd_query(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    QueryFilters filters;
    if (!parse_filters(tokens, ntok, &filters)) {
        printf("%s\n", filters.error);
        return;
    }
    RankEntry *entries = NULL;
    if (store->count > 0) {
        entries = (RankEntry *)malloc(store->count * sizeof(RankEntry));
        if (entries == NULL) {
            printf("ERR INTERNAL\n");
            return;
        }
    }
    size_t found = collect_entries(store, &filters, entries);
    rank_sort(entries, &found, filters.limit);
    printf("QUERY %zu\n", found);
    size_t i = 0;
    while (i < found) {
        printf("%s %lld %s\n", entries[i].quest->qid, entries[i].difficulty, grade_of(entries[i].difficulty));
        i += 1;
    }
    free(entries);
}
