#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const Summary *a = (const Summary *)left;
    const Summary *b = (const Summary *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->goals != b->goals) {
        return a->goals > b->goals ? -1 : 1;
    }
    return strcmp(a->ath_id, b->ath_id);
}

int top_rows(Store *store, long long min_total, int limit, Summary *rows, int max_rows) {
    int capacity = store->athlete_count;
    if (capacity < 1) {
        return 0;
    }
    Summary *all = (Summary *)malloc((size_t)capacity * sizeof(Summary));
    if (all == NULL) {
        return 0;
    }
    int found = query_candidates(store, min_total, all, capacity);
    qsort(all, (size_t)found, sizeof(Summary), compare_rows);
    int kept = 0;
    for (int idx = 0; idx < found; idx += 1) {
        if (kept >= limit || kept >= max_rows) {
            break;
        }
        rows[kept] = all[idx];
        kept += 1;
    }
    free(all);
    return kept;
}

static void append_text(char *out, size_t cap, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used + length >= cap) {
        return;
    }
    memcpy(out + *used, text, length);
    *used += length;
    out[*used] = '\0';
}

void format_top(const Summary *rows, int count, char *out, size_t cap) {
    if (cap == 0) {
        return;
    }
    size_t used = 0;
    char line[160];
    snprintf(line, sizeof(line), "TOP %d", count);
    append_text(out, cap, &used, line);
    for (int idx = 0; idx < count; idx += 1) {
        snprintf(line, sizeof(line), "\n%d %s %s %lld %d", idx + 1, rows[idx].ath_id,
                 rows[idx].name, rows[idx].total, rows[idx].records);
        append_text(out, cap, &used, line);
    }
}
