#include "common.h"

static bool state_owns(const State *state, int64_t id)
{
    for (int i = 0; i < state->owned_count; ++i) {
        if (state->owned[i] == id) {
            return true;
        }
    }
    return false;
}

static int64_t sort_value(const Province *row, int mode)
{
    if (mode == SORT_INCOME) {
        return row->income;
    }
    if (mode == SORT_LOOT) {
        return row->loot;
    }
    return row->defense;
}

static bool query_less(const Province *left, const Province *right, int sort_mode)
{
    if (sort_mode == SORT_ID) {
        return left->id < right->id;
    }
    int64_t a = sort_value(left, sort_mode);
    int64_t b = sort_value(right, sort_mode);
    if (a != b) {
        return a > b;
    }
    return left->id < right->id;
}

StatusCode srch_parse(const Args *args, FilterQuery *query)
{
    static const char *const KEYS[] = {"owned", "min_def", "sort", "top"};
    StatusCode status = args_only(args, KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    query->owned_mode = OWNED_ANY;
    if (args_has(args, "owned")) {
        char mode[MAX_TOKEN + 1];
        status = args_word(args, "owned", mode, sizeof(mode));
        if (status != ST_OK) {
            return status;
        }
        if (strcmp(mode, "any") == 0) {
            query->owned_mode = OWNED_ANY;
        } else if (strcmp(mode, "yes") == 0) {
            query->owned_mode = OWNED_YES;
        } else if (strcmp(mode, "no") == 0) {
            query->owned_mode = OWNED_NO;
        } else {
            return ST_BAD_ARG;
        }
    }
    status = args_int_opt(args, "min_def", 0, &query->min_def);
    if (status != ST_OK) {
        return status;
    }
    if (query->min_def < 0 || query->min_def > 10000) {
        return ST_RANGE;
    }
    query->sort_mode = SORT_DEF;
    if (args_has(args, "sort")) {
        char key[MAX_TOKEN + 1];
        status = args_word(args, "sort", key, sizeof(key));
        if (status != ST_OK) {
            return status;
        }
        if (!dom_is_sort_key(key)) {
            return ST_BAD_ARG;
        }
        if (strcmp(key, "income") == 0) {
            query->sort_mode = SORT_INCOME;
        } else if (strcmp(key, "loot") == 0) {
            query->sort_mode = SORT_LOOT;
        } else if (strcmp(key, "id") == 0) {
            query->sort_mode = SORT_ID;
        }
    }
    status = args_int_opt(args, "top", 0, &query->top);
    if (status != ST_OK) {
        return status;
    }
    if (query->top < 0 || query->top > 100) {
        return ST_RANGE;
    }
    return ST_OK;
}

int srch_select(const State *state, const FilterQuery *query,
                const Province *rows[WORLD_COUNT])
{
    int count = 0;
    for (int i = 0; i < WORLD_COUNT; ++i) {
        const Province *row = &WORLD[i];
        bool owned = state_owns(state, row->id);
        if (query->owned_mode == OWNED_YES && !owned) {
            continue;
        }
        if (query->owned_mode == OWNED_NO && owned) {
            continue;
        }
        if (row->defense < query->min_def) {
            continue;
        }
        rows[count++] = row;
    }
    for (int i = 1; i < count; ++i) {
        const Province *key = rows[i];
        int j = i - 1;
        while (j >= 0 && query_less(key, rows[j], query->sort_mode)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    if (query->top > 0 && (int64_t)count > query->top) {
        count = (int)query->top;
    }
    return count;
}

StatusCode srch_render(const State *state, const Args *args, LineList *out)
{
    FilterQuery query;
    StatusCode status = srch_parse(args, &query);
    if (status != ST_OK) {
        return status;
    }
    const Province *rows[WORLD_COUNT];
    int count = srch_select(state, &query, rows);
    lines_pushf(out, "OK FILTER count=%d", count);
    for (int i = 0; i < count; ++i) {
        const Province *row = rows[i];
        lines_pushf(out, "T rank=%d id=%" PRId64 " name=%s def=%" PRId64
                    " income=%" PRId64 " loot=%" PRId64 " owned=%d",
                    i + 1, row->id, row->name, row->defense, row->income,
                    row->loot, state_owns(state, row->id) ? 1 : 0);
    }
    return ST_OK;
}
