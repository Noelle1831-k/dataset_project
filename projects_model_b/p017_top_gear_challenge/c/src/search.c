#include "common.h"

static const char *const SORT_NAMES[] = {"score", "time", "dist"};
static const char *const BOARD_KEYS[] = {"k", "sort"};
static Registry *sort_registry = NULL;

static int64_t car_score(const Car *car) {
    return met_score(car, &sort_registry->session);
}

static int compare_score(const void *left, const void *right) {
    Car *a = *(Car *const *)left;
    Car *b = *(Car *const *)right;
    int64_t sa = car_score(a);
    int64_t sb = car_score(b);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (a->ticks != b->ticks) {
        return a->ticks < b->ticks ? -1 : 1;
    }
    return strcmp(a->cid, b->cid);
}

static int compare_time(const void *left, const void *right) {
    Car *a = *(Car *const *)left;
    Car *b = *(Car *const *)right;
    if (a->ticks != b->ticks) {
        return a->ticks < b->ticks ? -1 : 1;
    }
    if (a->dist != b->dist) {
        return a->dist > b->dist ? -1 : 1;
    }
    return strcmp(a->cid, b->cid);
}

static int compare_dist(const void *left, const void *right) {
    Car *a = *(Car *const *)left;
    Car *b = *(Car *const *)right;
    if (a->dist != b->dist) {
        return a->dist > b->dist ? -1 : 1;
    }
    int64_t sa = car_score(a);
    int64_t sb = car_score(b);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    return strcmp(a->cid, b->cid);
}

StatusCode srch_leaderboard(Registry *reg, const FieldMap *fields) {
    Car *pool[MAX_CARS];
    Car *rows[MAX_CARS];
    int64_t scores[MAX_CARS];
    int total;
    int row_count;
    int64_t top_k = 0;
    char sort_key[VALUE_LEN];
    int i;
    StatusCode status;
    status = lex_reject_unknown(fields, BOARD_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int_or(fields, "k", 1, 50, 10, &top_k);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_choice(fields, "sort", SORT_NAMES, 3, "score",
                               sort_key, VALUE_LEN);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has_session(reg)) {
        return ST_STATE;
    }
    total = reg_collect_moved(reg, pool, MAX_CARS);
    if (total == 0) {
        return ST_EMPTY;
    }
    for (i = 0; i < total; i += 1) {
        rows[i] = pool[i];
        scores[i] = met_score(rows[i], &reg->session);
    }
    sort_registry = reg;
    if (strcmp(sort_key, "time") == 0) {
        qsort(rows, (size_t)total, sizeof(Car *), compare_time);
    } else if (strcmp(sort_key, "dist") == 0) {
        qsort(rows, (size_t)total, sizeof(Car *), compare_dist);
    } else {
        qsort(rows, (size_t)total, sizeof(Car *), compare_score);
    }
    row_count = total;
    if (top_k < total) {
        row_count = (int)top_k;
    }
    printf("OK LEADERBOARD count=%d shown=%d median=%" PRId64
           " p90=%" PRId64 " sort=%s\n",
           total, row_count, met_median(scores, total),
           met_percentile(scores, total, 90), sort_key);
    for (i = 0; i < row_count; i += 1) {
        met_row_line((int64_t)(i + 1), rows[i], met_score(rows[i], &reg->session));
    }
    sort_registry = NULL;
    return ST_OK;
}
