#include "app.h"

static int compare_score(const void *left, const void *right) {
    const CaseItem *a = (const CaseItem *)left;
    const CaseItem *b = (const CaseItem *)right;
    long long left_score = score_of(a);
    long long right_score = score_of(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration < b->duration ? -1 : 1;
    }
    return strcmp(a->cid, b->cid);
}

void sort_by_score(CaseItem *items, int count) {
    if (count < 2) {
        return;
    }
    qsort(items, (size_t)count, sizeof(CaseItem), compare_score);
}

void cmd_rank(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    CaseItem rows[MAX_CASES];
    long long k = 0;
    int total = 0;
    int limit = 0;
    int idx = 0;
    (void)hist;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[1], &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (k < 1 || k > 50) {
        printf("ERR RANGE\n");
        return;
    }
    for (idx = 0; idx < st->case_count; ++idx) {
        rows[total] = st->cases[idx];
        total += 1;
    }
    sort_by_score(rows, total);
    limit = (int)k;
    if (total < limit) {
        limit = total;
    }
    printf("RANK %d\n", limit);
    for (idx = 0; idx < limit; ++idx) {
        printf("R %d %s %lld %s\n", idx + 1, rows[idx].cid, score_of(&rows[idx]), rows[idx].suite);
    }
}

void cmd_schedule(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    CaseItem rows[MAX_CASES];
    CaseItem picked[MAX_CASES];
    long long capacity = 0;
    long long used = 0;
    int total = 0;
    int chosen = 0;
    int skipped = 0;
    int idx = 0;
    (void)hist;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[2], &capacity)) {
        printf("ERR ARG\n");
        return;
    }
    if (capacity > 1000000) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_suite(st, tokens[1]) < 0) {
        printf("ERR NO_SUITE\n");
        return;
    }
    for (idx = 0; idx < st->case_count; ++idx) {
        if (strcmp(st->cases[idx].suite, tokens[1]) == 0) {
            rows[total] = st->cases[idx];
            total += 1;
        }
    }
    sort_by_priority(rows, total);
    for (idx = 0; idx < total; ++idx) {
        if (used + (long long)rows[idx].duration <= capacity) {
            used += (long long)rows[idx].duration;
            picked[chosen] = rows[idx];
            chosen += 1;
        } else {
            skipped += 1;
        }
    }
    printf("SCHED %s %d %lld %d\n", tokens[1], chosen, used, skipped);
    for (idx = 0; idx < chosen; ++idx) {
        printf("PICK %s %d %d\n", picked[idx].cid, picked[idx].priority, picked[idx].duration);
    }
}
