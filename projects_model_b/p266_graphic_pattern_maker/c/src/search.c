#include "common.h"

static int64_t sort_number(const Pattern *pattern, const char *key)
{
    if (strcmp(key, "score") == 0) return pattern->score;
    if (strcmp(key, "scale") == 0) return pattern->scale;
    if (strcmp(key, "rotation") == 0) return pattern->rotation;
    return pattern->opacity;
}

static int compare_patterns(const Pattern *a, const Pattern *b, const char *key, bool descending)
{
    int primary = 0;
    if (strcmp(key, "id") == 0) primary = strcmp(a->id, b->id);
    else {
        const int64_t left = sort_number(a, key);
        const int64_t right = sort_number(b, key);
        primary = left < right ? -1 : (left > right ? 1 : 0);
    }
    if (descending) primary = -primary;
    if (primary != 0) return primary;
    return strcmp(a->id, b->id);
}

static void insertion_sort(Pattern *items, int count, const char *key, bool descending)
{
    for (int i = 1; i < count; i += 1) {
        const Pattern hold = items[i];
        int j = i - 1;
        while (j >= 0 && compare_patterns(&items[j], &hold, key, descending) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = hold;
    }
}

static const char *value_or(const FieldSet *fields, const char *key, const char *fallback)
{
    const char *value = lex_get(fields, key);
    return value == NULL ? fallback : value;
}

StatusCode srch_select(Registry *reg, const FieldSet *fields, Selection *out)
{
    static const char *const keys[] = {"motif", "blend", "min_scale", "max_scale", "min_opacity",
        "max_opacity", "min_score", "max_score", "sort", "order", "limit"};
    StatusCode status = lex_reject_unknown(fields, keys, 11);
    if (status != ST_OK) return status;
    int64_t low_scale, high_scale, low_opacity, high_opacity, low_score, high_score, limit;
    status = lex_int(value_or(fields, "min_scale", "0"), 0, 1000, &low_scale);
    if (status != ST_OK) return status;
    status = lex_int(value_or(fields, "max_scale", "1000"), 0, 1000, &high_scale);
    if (status != ST_OK) return status;
    status = lex_int(value_or(fields, "min_opacity", "0"), 0, 10000, &low_opacity);
    if (status != ST_OK) return status;
    status = lex_int(value_or(fields, "max_opacity", "10000"), 0, 10000, &high_opacity);
    if (status != ST_OK) return status;
    status = lex_int(value_or(fields, "min_score", "0"), 0, 100000, &low_score);
    if (status != ST_OK) return status;
    status = lex_int(value_or(fields, "max_score", "100000"), 0, 100000, &high_score);
    if (status != ST_OK) return status;
    if (low_scale > high_scale || low_opacity > high_opacity || low_score > high_score) return ST_RANGE;
    char motif[12] = "", blend[12] = "", sort_key[16] = "id", order[16] = "asc";
    const char *raw = lex_get(fields, "motif");
    if (raw != NULL) {
        static const char *const choices[] = {"dot", "stripe", "wave", "grid"};
        status = lex_choice(raw, choices, 4, motif);
        if (status != ST_OK) return status;
    }
    raw = lex_get(fields, "blend");
    if (raw != NULL) {
        static const char *const choices[] = {"normal", "multiply", "screen"};
        status = lex_choice(raw, choices, 3, blend);
        if (status != ST_OK) return status;
    }
    raw = lex_get(fields, "sort");
    if (raw != NULL) {
        static const char *const choices[] = {"id", "score", "scale", "rotation", "opacity"};
        status = lex_choice(raw, choices, 5, sort_key);
        if (status != ST_OK) return status;
    }
    raw = lex_get(fields, "order");
    if (raw != NULL) {
        static const char *const choices[] = {"asc", "desc"};
        status = lex_choice(raw, choices, 2, order);
        if (status != ST_OK) return status;
    }
    status = lex_int(value_or(fields, "limit", "1000"), 1, 1000, &limit);
    if (status != ST_OK) return status;
    Pattern all[MAX_PATTERNS];
    const int total = reg_all(reg, all);
    out->count = 0;
    out->limit = (int)limit;
    for (int i = 0; i < total; i += 1) {
        const Pattern *pattern = &all[i];
        if (motif[0] != '\0' && strcmp(pattern->motif, motif) != 0) continue;
        if (blend[0] != '\0' && strcmp(pattern->blend, blend) != 0) continue;
        if (pattern->scale < low_scale || pattern->scale > high_scale) continue;
        if (pattern->opacity < low_opacity || pattern->opacity > high_opacity) continue;
        if (pattern->score < low_score || pattern->score > high_score) continue;
        out->items[out->count++] = *pattern;
    }
    insertion_sort(out->items, out->count, sort_key, strcmp(order, "desc") == 0);
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, const FieldSet *fields, Pattern out[MAX_PATTERNS], int *count)
{
    static const char *const keys[] = {"k"};
    StatusCode status = lex_reject_unknown(fields, keys, 1);
    if (status != ST_OK) return status;
    const char *raw = lex_get(fields, "k");
    if (raw == NULL) return ST_BAD_ARG;
    int64_t k = 0;
    status = lex_int(raw, 1, 100, &k);
    if (status != ST_OK) return status;
    *count = reg_all(reg, out);
    for (int i = 1; i < *count; i += 1) {
        const Pattern hold = out[i];
        int j = i - 1;
        while (j >= 0 && (out[j].score < hold.score ||
               (out[j].score == hold.score && out[j].opacity < hold.opacity) ||
               (out[j].score == hold.score && out[j].opacity == hold.opacity &&
                strcmp(out[j].id, hold.id) > 0))) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = hold;
    }
    if (k < *count) *count = (int)k;
    return ST_OK;
}
