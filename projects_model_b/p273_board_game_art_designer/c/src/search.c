#include "common.h"

static bool allowed(const Fields *fields, const char *const *keys, size_t count) {
    for (size_t i = 0; i < fields->count; ++i) {
        bool found = false;
        for (size_t j = 0; j < count; ++j) if (strcmp(fields->items[i].key, keys[j]) == 0) found = true;
        if (!found) return false;
    }
    return true;
}

static StatusCode prepare(const Fields *fields, const char *const *keys, size_t count,
                          char *kind, char *status) {
    if (!allowed(fields, keys, count)) return ST_BAD_ARG;
    kind[0] = '\0';
    status[0] = '\0';
    const char *raw = lex_field(fields, "kind");
    if (raw != NULL) {
        lex_upper(raw, kind, LABEL_MAX);
        if (!dom_is_kind(kind)) return ST_BAD_ARG;
    }
    raw = lex_field(fields, "status");
    if (raw != NULL) {
        lex_upper(raw, status, LABEL_MAX);
        if (!dom_is_status(status)) return ST_BAD_ARG;
    }
    return ST_OK;
}

static bool selected(const Asset *asset, const char *kind, const char *status, int64_t low, int64_t high) {
    if (kind[0] != '\0' && strcmp(asset->kind, kind) != 0) return false;
    if (status[0] != '\0' && strcmp(asset->status, status) != 0) return false;
    return asset->score >= low && asset->score <= high;
}

static int sort_field = 0;
static int sort_desc = 0;

static int compare_filter(const void *left, const void *right) {
    const Asset *a = (const Asset *)left;
    const Asset *b = (const Asset *)right;
    int64_t av = sort_field == 1 ? a->score : a->complexity;
    int64_t bv = sort_field == 1 ? b->score : b->complexity;
    if (sort_field != 0 && av != bv) return sort_desc ? (bv > av) - (bv < av) : (av > bv) - (av < bv);
    return strcmp(a->id, b->id);
}

static int compare_board(const void *left, const void *right) {
    const Asset *a = (const Asset *)left;
    const Asset *b = (const Asset *)right;
    if (a->score != b->score) return a->score < b->score ? 1 : -1;
    if (a->complexity != b->complexity) return a->complexity < b->complexity ? 1 : -1;
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(const Registry *registry, const Fields *fields, StrList *out) {
    static const char *const keys[] = {"kind", "status", "min_score", "max_score", "sort", "order"};
    char kind[LABEL_MAX], status[LABEL_MAX];
    StatusCode code = prepare(fields, keys, 6, kind, status);
    if (code != ST_OK) return code;
    int64_t low = 0, high = 1000;
    const char *raw = lex_field(fields, "min_score");
    if (raw != NULL && !lex_decode_int(raw, &low)) return ST_BAD_ARG;
    raw = lex_field(fields, "max_score");
    if (raw != NULL && !lex_decode_int(raw, &high)) return ST_BAD_ARG;
    if (low < 0 || high > 1000 || low > high) return ST_BAD_ARG;
    char key[20] = "ID";
    raw = lex_field(fields, "sort");
    if (raw != NULL) lex_upper(raw, key, sizeof(key));
    char order[8] = "ASC";
    raw = lex_field(fields, "order");
    if (raw != NULL) lex_upper(raw, order, sizeof(order));
    sort_field = (strcmp(key, "SCORE") == 0) ? 1 : (strcmp(key, "COMPLEXITY") == 0) ? 2 : 0;
    if (strcmp(key, "ID") != 0 && sort_field == 0) return ST_BAD_ARG;
    if (strcmp(order, "ASC") != 0 && strcmp(order, "DESC") != 0) return ST_BAD_ARG;
    sort_desc = strcmp(order, "DESC") == 0 && sort_field != 0;
    size_t count = 0;
    Asset *assets = reg_all_sorted(registry, &count);
    size_t chosen = 0;
    for (size_t i = 0; i < count; ++i) {
        if (selected(&assets[i], kind, status, low, high)) assets[chosen++] = assets[i];
    }
    if (sort_field == 0) qsort(assets, chosen, sizeof(Asset), compare_filter);
    else qsort(assets, chosen, sizeof(Asset), compare_filter);
    char line[256];
    snprintf(line, sizeof(line), "FILTER count=%zu", chosen);
    if (!sl_push(out, line)) { free(assets); return ST_BAD_ARG; }
    for (size_t i = 0; i < chosen; ++i) {
        met_format_asset(&assets[i], line, sizeof(line));
        if (!sl_push(out, line)) { free(assets); return ST_BAD_ARG; }
    }
    free(assets);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Fields *fields, StrList *out) {
    static const char *const keys[] = {"n", "kind", "status"};
    char kind[LABEL_MAX], status[LABEL_MAX];
    StatusCode code = prepare(fields, keys, 3, kind, status);
    if (code != ST_OK) return code;
    int64_t n = 3;
    const char *raw = lex_field(fields, "n");
    if (raw != NULL && !lex_decode_int(raw, &n)) return ST_BAD_ARG;
    if (n < 1 || n > 20) return ST_BAD_ARG;
    size_t count = 0;
    Asset *assets = reg_all_sorted(registry, &count);
    size_t chosen = 0;
    for (size_t i = 0; i < count; ++i) {
        if (selected(&assets[i], kind, status, 0, 1000)) assets[chosen++] = assets[i];
    }
    qsort(assets, chosen, sizeof(Asset), compare_board);
    size_t take = chosen < (size_t)n ? chosen : (size_t)n;
    char line[256];
    snprintf(line, sizeof(line), "LEADERBOARD count=%zu", take);
    if (!sl_push(out, line)) { free(assets); return ST_BAD_ARG; }
    for (size_t i = 0; i < take; ++i) {
        met_format_rank((int64_t)i + 1, &assets[i], line, sizeof(line));
        if (!sl_push(out, line)) { free(assets); return ST_BAD_ARG; }
    }
    free(assets);
    return ST_OK;
}
