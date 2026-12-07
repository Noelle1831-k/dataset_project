#include "common.h"

typedef struct {
    bool has_id;
    char id[32];
    bool has_field;
    char field[16];
    int64_t min_depth;
    int64_t max_depth;
    int64_t min_difficulty;
    int64_t max_difficulty;
    char sort[16];
    int64_t limit;
} Criteria;

static int sort_mode = 0;

static const char *const filter_keys[] = {
    "id", "field", "mindepth", "maxdepth", "mindifficulty", "maxdifficulty",
    "sort", "limit"
};

static StatusCode build_criteria(const TokenList *tokens, Criteria *criteria,
                                 const char **err) {
    PairList pairs;
    if (lex_parse_pairs(tokens, 1, filter_keys, 8, &pairs, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(criteria, 0, sizeof(*criteria));
    criteria->min_depth = 1;
    criteria->max_depth = 8;
    criteria->min_difficulty = 1;
    criteria->max_difficulty = 100;
    criteria->limit = 20;
    strcpy(criteria->sort, "score");
    const char *value = lex_pair_value(&pairs, "id");
    if (value != NULL) {
        if (dom_normalize_id(value, criteria->id, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        criteria->has_id = true;
    }
    value = lex_pair_value(&pairs, "field");
    if (value != NULL) {
        if (dom_normalize_field(value, criteria->field, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        criteria->has_field = true;
    }
    struct Bound {
        const char *key;
        int64_t *target;
        int64_t lower;
        int64_t upper;
    };
    struct Bound bounds[] = {
        {"mindepth", &criteria->min_depth, 0, 8},
        {"maxdepth", &criteria->max_depth, 0, 8},
        {"mindifficulty", &criteria->min_difficulty, 0, 100},
        {"maxdifficulty", &criteria->max_difficulty, 0, 100}
    };
    for (size_t index = 0; index < sizeof(bounds) / sizeof(bounds[0]); ++index) {
        value = lex_pair_value(&pairs, bounds[index].key);
        if (value != NULL &&
            lex_parse_range(value, bounds[index].lower, bounds[index].upper,
                            bounds[index].target) != ST_OK) {
            lex_set_error(err, "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    if (criteria->min_depth > criteria->max_depth ||
        criteria->min_difficulty > criteria->max_difficulty) {
        lex_set_error(err, "RANGE");
        return ST_BAD_ARG;
    }
    value = lex_pair_value(&pairs, "limit");
    if (value != NULL &&
        lex_parse_range(value, 1, 100, &criteria->limit) != ST_OK) {
        lex_set_error(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    value = lex_pair_value(&pairs, "sort");
    if (value != NULL) {
        char mode[16];
        lex_lower_copy(value, mode, sizeof(mode));
        if (strcmp(mode, "score") != 0 && strcmp(mode, "id") != 0 &&
            strcmp(mode, "depth") != 0 && strcmp(mode, "difficulty") != 0) {
            lex_set_error(err, "BAD_ARG");
            return ST_BAD_ARG;
        }
        strcpy(criteria->sort, mode);
    }
    return ST_OK;
}

static bool matches(const Concept *concept, const Criteria *criteria) {
    if (criteria->has_id && strcmp(concept->concept_id, criteria->id) != 0) {
        return false;
    }
    if (criteria->has_field && strcmp(concept->field_name, criteria->field) != 0) {
        return false;
    }
    if (concept->depth < criteria->min_depth || concept->depth > criteria->max_depth) {
        return false;
    }
    if (concept->difficulty < criteria->min_difficulty ||
        concept->difficulty > criteria->max_difficulty) {
        return false;
    }
    return true;
}

static int compare_concepts(const void *left_ptr, const void *right_ptr) {
    const Concept *left = left_ptr;
    const Concept *right = right_ptr;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (sort_mode == 0) {
        if (left_score != right_score) {
            return left_score > right_score ? -1 : 1;
        }
    } else if (sort_mode == 2) {
        if (left->depth != right->depth) {
            return left->depth > right->depth ? -1 : 1;
        }
    } else if (sort_mode == 3 && left->difficulty != right->difficulty) {
        return left->difficulty < right->difficulty ? -1 : 1;
    }
    return strcmp(left->concept_id, right->concept_id);
}

static int mode_number(const char *mode) {
    if (strcmp(mode, "id") == 0) {
        return 1;
    }
    if (strcmp(mode, "depth") == 0) {
        return 2;
    }
    if (strcmp(mode, "difficulty") == 0) {
        return 3;
    }
    return 0;
}

StatusCode srch_filter(const Registry *registry, const TokenList *tokens,
                       FilterResult *out, const char **err) {
    Criteria criteria;
    if (build_criteria(tokens, &criteria, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    out->total = 0;
    out->shown = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (matches(&registry->items[index], &criteria)) {
            out->rows[out->total] = registry->items[index];
            out->total += 1;
        }
    }
    sort_mode = mode_number(criteria.sort);
    if (out->total > 0) {
        qsort(out->rows, (size_t)out->total, sizeof(Concept), compare_concepts);
    }
    out->shown = out->total;
    if ((int64_t)out->shown > criteria.limit) {
        out->shown = (int)criteria.limit;
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const TokenList *tokens,
                            Concept *rows, int *row_count, const char **err) {
    if (tokens->count != 2) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    int64_t limit = 0;
    if (lex_parse_range(tokens->items[1], 1, 100, &limit) != ST_OK) {
        lex_set_error(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    for (int index = 0; index < registry->count; ++index) {
        rows[index] = registry->items[index];
    }
    sort_mode = 0;
    if (registry->count > 0) {
        qsort(rows, (size_t)registry->count, sizeof(Concept), compare_concepts);
    }
    *row_count = registry->count;
    if ((int64_t)*row_count > limit) {
        *row_count = (int)limit;
    }
    return ST_OK;
}
