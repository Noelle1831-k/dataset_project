#include "common.h"

static const FilterOptions *g_filter = NULL;
static int g_leaderboard_mode = 0;

static int64_t primary_value(const Creature *creature, const FilterOptions *options) {
    if (options->sort_key == SORT_RARITY) return dom_rarity(creature);
    if (options->sort_key == SORT_GEN) return creature->gen;
    return dom_score(creature);
}

static int compare_filter(const void *left, const void *right) {
    const Creature *a = *(const Creature *const *)left;
    const Creature *b = *(const Creature *const *)right;
    int64_t av = primary_value(a, g_filter);
    int64_t bv = primary_value(b, g_filter);
    if (av != bv) {
        if (g_filter->descending) return av > bv ? -1 : 1;
        return av < bv ? -1 : 1;
    }
    int name_cmp = strcmp(a->name, b->name);
    if (name_cmp != 0) return name_cmp;
    return strcmp(a->cid, b->cid);
}

static int compare_leaderboard(const void *left, const void *right) {
    const Creature *a = *(const Creature *const *)left;
    const Creature *b = *(const Creature *const *)right;
    int64_t av = dom_score(a);
    int64_t bv = dom_score(b);
    (void)g_leaderboard_mode;
    if (av != bv) return av > bv ? -1 : 1;
    int name_cmp = strcmp(a->name, b->name);
    if (name_cmp != 0) return name_cmp;
    return strcmp(a->cid, b->cid);
}

int srch_parse_sort(const char *name) {
    if (name == NULL) return -1;
    if (strcmp(name, "score") == 0) return SORT_SCORE;
    if (strcmp(name, "rarity") == 0) return SORT_RARITY;
    if (strcmp(name, "gen") == 0) return SORT_GEN;
    return -1;
}

int srch_select(const Creature *items, int count, const FilterOptions *options,
                int *out_index, int out_cap) {
    const Creature **rows = (const Creature **)malloc((size_t)(count > 0 ? count : 1)
        * sizeof(const Creature *));
    int row_count = 0;
    int index = 0;
    if (rows == NULL) return 0;
    while (index < count) {
        const Creature *creature = &items[index];
        int64_t value = dom_score(creature);
        if (options->cid != NULL && strcmp(creature->cid, options->cid) != 0) {
            index += 1;
            continue;
        }
        if (options->species != NULL && strcmp(creature->species, options->species) != 0) {
            index += 1;
            continue;
        }
        if (options->has_min && value < options->min_score) {
            index += 1;
            continue;
        }
        if (options->has_max && value > options->max_score) {
            index += 1;
            continue;
        }
        rows[row_count++] = creature;
        index += 1;
    }
    g_filter = options;
    qsort(rows, (size_t)row_count, sizeof(const Creature *), compare_filter);
    if (options->limit > 0 && (int64_t)row_count > options->limit) {
        row_count = (int)options->limit;
    }
    if (row_count > out_cap) row_count = out_cap;
    index = 0;
    while (index < row_count) {
        out_index[index] = (int)(rows[index] - items);
        index += 1;
    }
    free(rows);
    return row_count;
}

int srch_leaderboard(const Creature *items, int count, int64_t k,
                     int *out_index, int out_cap) {
    const Creature **rows = (const Creature **)malloc((size_t)(count > 0 ? count : 1)
        * sizeof(const Creature *));
    int index = 0;
    int limit = (int)k;
    if (rows == NULL) return 0;
    while (index < count) {
        rows[index] = &items[index];
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(const Creature *), compare_leaderboard);
    if (limit > count) limit = count;
    if (limit > out_cap) limit = out_cap;
    index = 0;
    while (index < limit) {
        out_index[index] = (int)(rows[index] - items);
        index += 1;
    }
    free(rows);
    return limit;
}
