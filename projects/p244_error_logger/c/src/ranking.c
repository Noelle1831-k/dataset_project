#include "app.h"

int record_score(const Record *rec) {
    int weight = severity_weight(rec->sev);
    int base = weight * 100;
    int tags = rec->ntags;
    if (strcmp(rec->status, "open") == 0) {
        base += 50;
    }
    if (tags > 5) {
        tags = 5;
    }
    base += tags * 10;
    return base;
}

int better_record(const Record *left, const Record *right) {
    int score_left = record_score(left);
    int score_right = record_score(right);
    if (score_left != score_right) {
        return score_left > score_right;
    }
    if (left->ts != right->ts) {
        return left->ts > right->ts;
    }
    return left->id < right->id;
}

static int cmp_record(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (better_record(a, b)) {
        return -1;
    }
    if (better_record(b, a)) {
        return 1;
    }
    return 0;
}

void sort_records(Record *pool, int n) {
    qsort(pool, (size_t)n, sizeof(Record), cmp_record);
}

const Record *best_record(const Record *pool, int n) {
    int best = 0;
    int i = 0;
    if (n <= 0) {
        return NULL;
    }
    for (i = 1; i < n; i += 1) {
        if (better_record(&pool[i], &pool[best])) {
            best = i;
        }
    }
    return &pool[best];
}

void cmd_rank(Store *store, char **tokens, int ntokens) {
    static Record pool[MAX_RECORDS];
    int ids[MAX_RECORDS];
    int total = 0;
    int limit = 0;
    int i = 0;
    int shown = 0;
    Record *rec = NULL;
    if (ntokens != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tokens[1], "*") != 0 && !valid_slug(tokens[1], 32)) {
        printf("ERR PROJ\n");
        return;
    }
    if (!parse_pos_id(tokens[2], &limit) || limit > 1000) {
        printf("ERR ARG\n");
        return;
    }
    total = store_ids(store, ids);
    shown = 0;
    for (i = 0; i < total; i += 1) {
        rec = store_get(store, ids[i]);
        if (strcmp(tokens[1], "*") != 0 && strcmp(rec->project, tokens[1]) != 0) {
            continue;
        }
        pool[shown] = *rec;
        shown += 1;
    }
    sort_records(pool, shown);
    if (shown > limit) {
        shown = limit;
    }
    printf("RANK %d\n", shown);
    for (i = 0; i < shown; i += 1) {
        printf("%d %d %d\n", i + 1, pool[i].id, record_score(&pool[i]));
    }
}
