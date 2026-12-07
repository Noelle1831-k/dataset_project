#include "common.h"

static const char *const QUERY_KEYS[] = {"dir", "x", "y", "sort", "limit"};
static const char *const RANK_KEYS[] = {"k"};

static int cmp_id(const void *lhs, const void *rhs) {
    return strcmp(((const Arrow *)lhs)->ident, ((const Arrow *)rhs)->ident);
}

static int cmp_x(const void *lhs, const void *rhs) {
    const Arrow *a = (const Arrow *)lhs;
    const Arrow *b = (const Arrow *)rhs;
    if (a->x != b->x) {
        return a->x < b->x ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int cmp_y(const void *lhs, const void *rhs) {
    const Arrow *a = (const Arrow *)lhs;
    const Arrow *b = (const Arrow *)rhs;
    if (a->y != b->y) {
        return a->y < b->y ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int cmp_dir(const void *lhs, const void *rhs) {
    const Arrow *a = (const Arrow *)lhs;
    const Arrow *b = (const Arrow *)rhs;
    if (a->dir != b->dir) {
        return a->dir < b->dir ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static void sort_rows(Arrow *rows, int count, const char *mode) {
    if (strcmp(mode, "x") == 0) {
        qsort(rows, (size_t)count, sizeof(Arrow), cmp_x);
    } else if (strcmp(mode, "y") == 0) {
        qsort(rows, (size_t)count, sizeof(Arrow), cmp_y);
    } else if (strcmp(mode, "dir") == 0) {
        qsort(rows, (size_t)count, sizeof(Arrow), cmp_dir);
    } else {
        qsort(rows, (size_t)count, sizeof(Arrow), cmp_id);
    }
}

static int filter_rows(Registry *reg, const char *raw_dir, int has_x, int x,
                       int has_y, int y, Arrow *picked) {
    int wanted = -1;
    if (raw_dir != NULL && strcmp(raw_dir, "ALL") != 0) {
        wanted = dom_dir_index(raw_dir);
    }
    Arrow sorted[MAX_ARROWS];
    reg_sort_ids(reg, sorted);
    int count = 0;
    for (int i = 0; i < reg->arrow_count; i++) {
        if (wanted >= 0 && sorted[i].dir != wanted) {
            continue;
        }
        if (has_x && sorted[i].x != x) {
            continue;
        }
        if (has_y && sorted[i].y != y) {
            continue;
        }
        picked[count++] = sorted[i];
    }
    return count;
}

StatusCode srch_query(Registry *reg, const Pair *pairs, int npairs,
                      char out[][OUT_MAX], int *out_count, int max_lines) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, QUERY_KEYS, 5)) {
        return ST_BAD_ARG;
    }
    const char *raw_dir = lex_lookup(pairs, npairs, "dir");
    if (raw_dir != NULL && strcmp(raw_dir, "ALL") != 0 &&
        dom_dir_index(raw_dir) < 0) {
        return ST_BAD_ARG;
    }
    const char *mode = lex_lookup(pairs, npairs, "sort");
    if (mode == NULL) {
        mode = "id";
    }
    if (strcmp(mode, "id") != 0 && strcmp(mode, "x") != 0 &&
        strcmp(mode, "y") != 0 && strcmp(mode, "dir") != 0) {
        return ST_BAD_ARG;
    }
    int has_x = 0;
    int has_y = 0;
    int x = 0;
    int y = 0;
    for (int i = 0; i < npairs; i++) {
        if (strcmp(pairs[i].key, "x") == 0 || strcmp(pairs[i].key, "y") == 0) {
            long long v = 0;
            if (!lex_decode_int(pairs[i].val, &v)) {
                return ST_BAD_TYPE;
            }
            if (!reg_in_bounds(reg, (int)v, 0)) {
                return ST_RANGE;
            }
            if (pairs[i].key[0] == 'x') {
                has_x = 1;
                x = (int)v;
            } else {
                has_y = 1;
                y = (int)v;
            }
        }
    }
    long long limit = 64;
    const char *raw_limit = lex_lookup(pairs, npairs, "limit");
    if (raw_limit != NULL) {
        if (!lex_decode_int(raw_limit, &limit)) {
            return ST_BAD_TYPE;
        }
        if (limit < 0 || limit > 64) {
            return ST_RANGE;
        }
    }
    Arrow picked[MAX_ARROWS];
    int total = filter_rows(reg, raw_dir, has_x, x, has_y, y, picked);
    sort_rows(picked, total, mode);
    int shown = total;
    if (shown > (int)limit) {
        shown = (int)limit;
    }
    int pos = 0;
    for (int i = 0; i < shown && pos < max_lines - 1; i++) {
        snprintf(out[pos], OUT_MAX, "ARROW id=%s x=%d y=%d dir=%s",
                 picked[i].ident, picked[i].x, picked[i].y,
                 dom_dir_name(picked[i].dir));
        pos++;
    }
    snprintf(out[pos], OUT_MAX, "QUERY count=%d shown=%d", total, shown);
    pos++;
    *out_count = pos;
    return ST_OK;
}

typedef struct {
    int dist;
    char ident[ID_MAX + 1];
} RankRow;

static int cmp_rank(const void *lhs, const void *rhs) {
    const RankRow *a = (const RankRow *)lhs;
    const RankRow *b = (const RankRow *)rhs;
    if (a->dist != b->dist) {
        return a->dist < b->dist ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

StatusCode srch_rank(Registry *reg, const Pair *pairs, int npairs,
                     char out[][OUT_MAX], int *out_count, int max_lines) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, RANK_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    long long k = 5;
    const char *raw_k = lex_lookup(pairs, npairs, "k");
    if (raw_k != NULL) {
        if (!lex_decode_int(raw_k, &k)) {
            return ST_BAD_TYPE;
        }
        if (k < 1 || k > 64) {
            return ST_RANGE;
        }
    }
    RankRow rows[MAX_ARROWS];
    for (int i = 0; i < reg->arrow_count; i++) {
        rows[i].dist = dom_manhattan(reg->arrows[i].x, reg->arrows[i].y,
                                     reg->goal_x, reg->goal_y);
        memcpy(rows[i].ident, reg->arrows[i].ident,
               strlen(reg->arrows[i].ident) + 1);
    }
    qsort(rows, (size_t)reg->arrow_count, sizeof(RankRow), cmp_rank);
    int shown = reg->arrow_count;
    if (shown > (int)k) {
        shown = (int)k;
    }
    int pos = 0;
    for (int i = 0; i < shown && pos < max_lines - 1; i++) {
        snprintf(out[pos], OUT_MAX, "RANK i=%d id=%s dist=%d",
                 i + 1, rows[i].ident, rows[i].dist);
        pos++;
    }
    snprintf(out[pos], OUT_MAX, "RANK_TOTAL shown=%d total=%d",
             shown, reg->arrow_count);
    pos++;
    *out_count = pos;
    return ST_OK;
}
