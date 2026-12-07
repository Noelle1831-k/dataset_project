#include "common.h"

typedef struct {
    bool has_category;
    bool has_min_qty;
    bool has_max_value;
    bool has_status;
    int category_index;
    int status_index;
    int64_t min_qty;
    int64_t max_value;
} FilterSpec;

static StatusCode parse_filter(const PairList *pairs, FilterSpec *spec) {
    memset(spec, 0, sizeof(FilterSpec));
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->items[index].key;
        if (strcmp(key, "cat") != 0 && strcmp(key, "min_qty") != 0 &&
            strcmp(key, "max_value") != 0 && strcmp(key, "status") != 0) {
            return ST_BAD_ARG;
        }
    }
    StatusCode status = ST_OK;
    const char *raw = lex_get(pairs, "cat");
    if (raw != NULL) {
        status = lex_enum(raw, DOM_CATEGORIES, 6, &spec->category_index);
        if (status != ST_OK) return status;
        spec->has_category = true;
    }
    raw = lex_get(pairs, "min_qty");
    if (raw != NULL) {
        status = lex_int(raw, 0, DOM_QTY_MAX, &spec->min_qty);
        if (status != ST_OK) return status;
        spec->has_min_qty = true;
    }
    raw = lex_get(pairs, "max_value");
    if (raw != NULL) {
        status = lex_int(raw, 0, DOM_VALUE_MAX, &spec->max_value);
        if (status != ST_OK) return status;
        spec->has_max_value = true;
    }
    raw = lex_get(pairs, "status");
    if (raw != NULL) {
        status = lex_enum(raw, DOM_STATUSES, 2, &spec->status_index);
        if (status != ST_OK) return status;
        spec->has_status = true;
    }
    return ST_OK;
}

static bool matches_filter(const Item *item, const FilterSpec *spec, int64_t clock) {
    if (spec->has_category &&
        strcmp(item->category, DOM_CATEGORIES[spec->category_index]) != 0) return false;
    if (spec->has_min_qty && item->qty < spec->min_qty) return false;
    if (spec->has_max_value && item->value > spec->max_value) return false;
    if (spec->has_status &&
        strcmp(dom_status(item, clock), DOM_STATUSES[spec->status_index]) != 0) return false;
    return true;
}

StatusCode srch_filter(const Registry *reg, const PairList *pairs, int64_t clock,
                       Item *out, int cap, int *count) {
    FilterSpec spec;
    StatusCode status = parse_filter(pairs, &spec);
    if (status != ST_OK) return status;
    Item sorted[DOM_CAPACITY];
    int total = reg_ordered(reg, sorted);
    int used = 0;
    for (int index = 0; index < total; ++index) {
        if (!matches_filter(&sorted[index], &spec, clock)) continue;
        if (used >= cap) return ST_INTERNAL;
        out[used] = sorted[index];
        used += 1;
    }
    *count = used;
    return ST_OK;
}

static int64_t score_of(const Item *item, int sort_index) {
    if (sort_index == 1) return item->qty;
    if (sort_index == 2) return dom_total(item);
    return item->value;
}

static int compare_ranks(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode srch_leaderboard(const Registry *reg, const PairList *pairs, RankEntry *out,
                            int cap, int *shown, int64_t *rank) {
    if (!lex_has(pairs, "k")) return ST_SYNTAX;
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->items[index].key;
        if (strcmp(key, "k") != 0 && strcmp(key, "by") != 0) return ST_BAD_ARG;
    }
    int64_t limit = 0;
    StatusCode status = lex_int(lex_get(pairs, "k"), 1, 64, &limit);
    if (status != ST_OK) return status;
    int sort_index = 0;
    const char *raw = lex_get(pairs, "by");
    if (raw != NULL) {
        status = lex_enum(raw, DOM_SORT_KEYS, 3, &sort_index);
        if (status != ST_OK) return status;
    }
    Item sorted[DOM_CAPACITY];
    int total = reg_ordered(reg, sorted);
    if (total == 0) return ST_EMPTY;
    RankEntry scored[DOM_CAPACITY];
    for (int index = 0; index < total; ++index) {
        scored[index].score = score_of(&sorted[index], sort_index);
        snprintf(scored[index].id, sizeof(scored[index].id), "%s", sorted[index].id);
    }
    qsort(scored, (size_t)total, sizeof(RankEntry), compare_ranks);
    int limit_count = limit < (int64_t)total ? (int)limit : total;
    if (limit_count > cap) limit_count = cap;
    for (int index = 0; index < limit_count; ++index) out[index] = scored[index];
    *shown = limit_count;
    *rank = limit;
    return ST_OK;
}
