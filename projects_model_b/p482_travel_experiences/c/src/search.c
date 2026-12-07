#include "common.h"

static const char *const SRCH_THEMES[] = {
    "adventure", "culture", "cuisine", "nature", "wellness"
};
static const char *const SRCH_SORTS[] = {"cost", "rating", "duration", "revenue", "id"};
static const char *const SRCH_ORDERS[] = {"asc", "desc"};
static const char *const SRCH_FILTER_KEYS[] = {
    "theme", "min_cost", "max_cost", "min_duration", "max_duration",
    "sort", "order", "limit"
};

typedef struct {
    char theme[THEME_CAP];
    bool has_theme;
    int64_t min_cost;
    int64_t max_cost;
    int64_t min_duration;
    int64_t max_duration;
    int sort_key;
    int order;
    int64_t limit;
} FilterQuery;

static const char *srch_get(const FieldMap *values, const char *key) {
    for (int index = 0; index < values->count; index++) {
        if (strcmp(values->items[index].key, key) == 0) {
            return values->items[index].value;
        }
    }
    return NULL;
}

static bool srch_allowed(const char *const *keys, int n, const char *key) {
    for (int index = 0; index < n; index++) {
        if (strcmp(keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode srch_parse_filter(const FieldMap *values, FilterQuery *query, const char **err) {
    int key_count = (int)(sizeof(SRCH_FILTER_KEYS) / sizeof(SRCH_FILTER_KEYS[0]));
    for (int index = 0; index < values->count; index++) {
        if (!srch_allowed(SRCH_FILTER_KEYS, key_count, values->items[index].key)) {
            *err = "EXTRA_ARG";
            return ST_BAD_ARG;
        }
    }
    memset(query, 0, sizeof(*query));
    query->min_cost = 0;
    query->max_cost = 10000000;
    query->min_duration = 0;
    query->max_duration = 100000;
    query->sort_key = 4;
    query->order = 0;
    query->limit = 20;
    StatusCode status = ST_OK;
    if (srch_get(values, "theme") != NULL) {
        status = lex_parse_choice(srch_get(values, "theme"), SRCH_THEMES, 5, "BAD_THEME",
                                  query->theme, sizeof(query->theme), err);
        if (status != ST_OK) {
            return status;
        }
        query->has_theme = true;
    }
    if (srch_get(values, "min_cost") != NULL) {
        status = lex_parse_range(srch_get(values, "min_cost"), 0, 10000000, &query->min_cost, err);
        if (status != ST_OK) {
            return status;
        }
    }
    if (srch_get(values, "max_cost") != NULL) {
        status = lex_parse_range(srch_get(values, "max_cost"), 0, 10000000, &query->max_cost, err);
        if (status != ST_OK) {
            return status;
        }
    }
    if (srch_get(values, "min_duration") != NULL) {
        status = lex_parse_range(srch_get(values, "min_duration"), 0, 100000, &query->min_duration, err);
        if (status != ST_OK) {
            return status;
        }
    }
    if (srch_get(values, "max_duration") != NULL) {
        status = lex_parse_range(srch_get(values, "max_duration"), 0, 100000, &query->max_duration, err);
        if (status != ST_OK) {
            return status;
        }
    }
    if (srch_get(values, "sort") != NULL) {
        char sort_word[VALUE_CAP];
        status = lex_parse_choice(srch_get(values, "sort"), SRCH_SORTS, 5, "BAD_FIELD",
                                  sort_word, sizeof(sort_word), err);
        if (status != ST_OK) {
            return status;
        }
        for (int index = 0; index < 5; index++) {
            if (strcmp(sort_word, SRCH_SORTS[index]) == 0) {
                query->sort_key = index;
            }
        }
    }
    if (srch_get(values, "order") != NULL) {
        char order_word[VALUE_CAP];
        status = lex_parse_choice(srch_get(values, "order"), SRCH_ORDERS, 2, "BAD_FIELD",
                                  order_word, sizeof(order_word), err);
        if (status != ST_OK) {
            return status;
        }
        query->order = strcmp(order_word, "desc") == 0 ? 1 : 0;
    }
    if (srch_get(values, "limit") != NULL) {
        status = lex_parse_range(srch_get(values, "limit"), 1, 100, &query->limit, err);
        if (status != ST_OK) {
            return status;
        }
    }
    if (query->min_cost > query->max_cost || query->min_duration > query->max_duration) {
        *err = "RANGE";
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static bool srch_matches(const Experience *exp, const FilterQuery *query) {
    if (query->has_theme && strcmp(exp->theme, query->theme) != 0) {
        return false;
    }
    if (exp->cost < query->min_cost || exp->cost > query->max_cost) {
        return false;
    }
    if (exp->duration < query->min_duration || exp->duration > query->max_duration) {
        return false;
    }
    return true;
}

static int64_t srch_primary(const Experience *exp, int sort_key) {
    if (sort_key == 0) {
        return exp->cost;
    }
    if (sort_key == 1) {
        return dom_rating_bp(exp);
    }
    if (sort_key == 2) {
        return exp->duration;
    }
    if (sort_key == 3) {
        return exp->revenue;
    }
    return 0;
}

static bool srch_before(const Experience *left, const Experience *right, const FilterQuery *query) {
    if (query->sort_key == 4) {
        int compare = strcmp(left->ident, right->ident);
        return query->order == 0 ? compare < 0 : compare > 0;
    }
    int64_t left_key = srch_primary(left, query->sort_key);
    int64_t right_key = srch_primary(right, query->sort_key);
    if (left_key != right_key) {
        if (query->order == 1) {
            return left_key > right_key;
        }
        return left_key < right_key;
    }
    return strcmp(left->ident, right->ident) < 0;
}

static void srch_sort(Experience **rows, int count, const FilterQuery *query) {
    for (int index = 1; index < count; index++) {
        Experience *key = rows[index];
        int slot = index - 1;
        while (slot >= 0 && srch_before(key, rows[slot], query)) {
            rows[slot + 1] = rows[slot];
            slot--;
        }
        rows[slot + 1] = key;
    }
}

StatusCode srch_filter(Registry *reg, const FieldMap *values, char *out, size_t cap, const char **err) {
    FilterQuery query;
    StatusCode status = srch_parse_filter(values, &query, err);
    if (status != ST_OK) {
        return status;
    }
    Experience *items[MAX_ENTRIES];
    Experience *hits[MAX_ENTRIES];
    int count = reg_collect(reg, items, MAX_ENTRIES);
    int hits_count = 0;
    for (int index = 0; index < count; index++) {
        if (srch_matches(items[index], &query)) {
            hits[hits_count] = items[index];
            hits_count++;
        }
    }
    srch_sort(hits, hits_count, &query);
    size_t used = 0;
    out[0] = '\0';
    fmt_line(out, cap, &used, "RESULT count=%d\n", hits_count);
    int written = 0;
    for (int index = 0; index < hits_count; index++) {
        if ((int64_t)written >= query.limit) {
            break;
        }
        const Experience *exp = hits[index];
        fmt_line(out, cap, &used,
                 "ROW id=%s theme=%s duration=%" PRId64 " cost=%" PRId64
                 " rating_bp=%" PRId64 " slots=%" PRId64 " revenue=%" PRId64 "\n",
                 exp->ident, exp->theme, exp->duration, exp->cost,
                 dom_rating_bp(exp), exp->slots, exp->revenue);
        written++;
    }
    return ST_OK;
}

static bool srch_rank_before(const Experience *left, const Experience *right) {
    int64_t left_rating = dom_rating_bp(left);
    int64_t right_rating = dom_rating_bp(right);
    if (left_rating != right_rating) {
        return left_rating > right_rating;
    }
    if (left->rating_count != right->rating_count) {
        return left->rating_count > right->rating_count;
    }
    return strcmp(left->ident, right->ident) < 0;
}

static void srch_rank_sort(Experience **rows, int count) {
    for (int index = 1; index < count; index++) {
        Experience *key = rows[index];
        int slot = index - 1;
        while (slot >= 0 && srch_rank_before(key, rows[slot])) {
            rows[slot + 1] = rows[slot];
            slot--;
        }
        rows[slot + 1] = key;
    }
}

StatusCode srch_leaderboard(Registry *reg, const FieldMap *values, char *out, size_t cap, const char **err) {
    for (int index = 0; index < values->count; index++) {
        if (strcmp(values->items[index].key, "k") != 0 &&
            strcmp(values->items[index].key, "theme") != 0) {
            *err = "EXTRA_ARG";
            return ST_BAD_ARG;
        }
    }
    if (srch_get(values, "k") == NULL) {
        *err = "BAD_FIELD";
        return ST_BAD_ARG;
    }
    int64_t top = 0;
    StatusCode status = lex_parse_range(srch_get(values, "k"), 1, 50, &top, err);
    if (status != ST_OK) {
        return status;
    }
    char theme[THEME_CAP];
    bool has_theme = false;
    if (srch_get(values, "theme") != NULL) {
        status = lex_parse_choice(srch_get(values, "theme"), SRCH_THEMES, 5, "BAD_THEME",
                                  theme, sizeof(theme), err);
        if (status != ST_OK) {
            return status;
        }
        has_theme = true;
    }
    Experience *items[MAX_ENTRIES];
    Experience *hits[MAX_ENTRIES];
    int count = reg_collect(reg, items, MAX_ENTRIES);
    int hits_count = 0;
    for (int index = 0; index < count; index++) {
        if (!has_theme || strcmp(items[index]->theme, theme) == 0) {
            hits[hits_count] = items[index];
            hits_count++;
        }
    }
    if (hits_count == 0) {
        *err = "EMPTY";
        return ST_EMPTY;
    }
    srch_rank_sort(hits, hits_count);
    size_t used = 0;
    out[0] = '\0';
    int position = 0;
    while (position < hits_count && (int64_t)position < top) {
        const Experience *exp = hits[position];
        fmt_line(out, cap, &used, "RANK %d %s rating_bp=%" PRId64 " reviews=%" PRId64 "\n",
                 position + 1, exp->ident, dom_rating_bp(exp), exp->rating_count);
        position++;
    }
    return ST_OK;
}
