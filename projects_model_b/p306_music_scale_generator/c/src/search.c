#include "common.h"

static const char *const FILTER_ALLOWED[] = {"scale", "root", "min_span", "max_span"};
static const char *const RANK_ALLOWED[] = {"scale", "root", "limit"};

static StatusCode read_scale_filter(const ParsedLine *line, char *scale, bool *has_scale) {
    *has_scale = false;
    const char *value = lex_get(line, "scale");
    if (value == NULL) {
        return ST_OK;
    }
    StatusCode status = lex_lower_arg(line, "scale", scale, MAX_SCALE_NAME + 1);
    if (status != ST_OK) {
        return status;
    }
    if (dom_scale_index(scale) < 0) {
        return ST_BAD_ARG;
    }
    *has_scale = true;
    return ST_OK;
}

static StatusCode read_root_filter(const ParsedLine *line, int *root, bool *has_root) {
    *has_root = false;
    const char *value = lex_get(line, "root");
    if (value == NULL) {
        return ST_OK;
    }
    StatusCode status = dom_parse_root(value, root);
    if (status == ST_OK) {
        *has_root = true;
    }
    return status;
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *line,
                       ScaleEntity *output, int *count) {
    StatusCode status = lex_require_keys(line, FILTER_ALLOWED, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char scale[MAX_SCALE_NAME + 1];
    bool has_scale = false;
    status = read_scale_filter(line, scale, &has_scale);
    if (status != ST_OK) {
        return status;
    }
    int root = 0;
    bool has_root = false;
    status = read_root_filter(line, &root, &has_root);
    if (status != ST_OK) {
        return status;
    }
    int low = 0;
    int high = 0;
    status = lex_bounded_int_or(line, "min_span", 0, 11, 0, &low);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded_int_or(line, "max_span", 0, 11, 11, &high);
    if (status != ST_OK) {
        return status;
    }
    if (low > high) {
        return ST_RANGE;
    }
    ScaleEntity candidates[MAX_ENTITIES];
    int candidate_count = 0;
    reg_by_scale(registry, has_scale ? scale : NULL, candidates, &candidate_count);
    int used = 0;
    for (int index = 0; index < candidate_count; index++) {
        const ScaleEntity *entity = &candidates[index];
        if (has_root && entity->root != root) {
            continue;
        }
        int span = dom_span(entity);
        if (span < low || span > high) {
            continue;
        }
        output[used++] = *entity;
    }
    *count = used;
    return ST_OK;
}

static int rank_compare(const void *left, const void *right) {
    const ScaleEntity *a = (const ScaleEntity *)left;
    const ScaleEntity *b = (const ScaleEntity *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_rank(const Registry *registry, const ParsedLine *line, RankResult *ranked) {
    memset(ranked, 0, sizeof(*ranked));
    StatusCode status = lex_require_keys(line, RANK_ALLOWED, 3, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char scale[MAX_SCALE_NAME + 1];
    bool has_scale = false;
    status = read_scale_filter(line, scale, &has_scale);
    if (status != ST_OK) {
        return status;
    }
    int root = 0;
    bool has_root = false;
    status = read_root_filter(line, &root, &has_root);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded_int_or(line, "limit", 1, 20, 5, &ranked->limit);
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity candidates[MAX_ENTITIES];
    int candidate_count = 0;
    reg_by_scale(registry, has_scale ? scale : NULL, candidates, &candidate_count);
    for (int index = 0; index < candidate_count; index++) {
        if (has_root && candidates[index].root != root) {
            continue;
        }
        ranked->items[ranked->count++] = candidates[index];
    }
    qsort(ranked->items, (size_t)ranked->count, sizeof(ScaleEntity), rank_compare);
    ranked->top_count = ranked->count < ranked->limit ? ranked->count : ranked->limit;
    return ST_OK;
}
