#include "common.h"

static bool allowed_keys(const ParsedLine *line, const char *const *allowed, int count) {
    for (int i = 0; i < line->npairs; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) if (strcmp(line->keys[i], allowed[j]) == 0) found = true;
        if (!found) return false;
    }
    return true;
}

static StatusCode read_bound(const ParsedLine *line, const char *key, int64_t low,
        int64_t high, bool *given, int64_t *value) {
    *given = false;
    const char *raw = lex_value(line, key);
    if (raw == NULL) return ST_OK;
    int64_t parsed = 0;
    if (!lex_decode_int(raw, &parsed)) return ST_BAD_ARG;
    if (parsed < low || parsed > high) return ST_RANGE;
    *given = true;
    *value = parsed;
    return ST_OK;
}

static bool row_less(const Territory *left, const Territory *right, int mode) {
    if (mode == 1 && dom_score(left) != dom_score(right)) return dom_score(left) < dom_score(right);
    if (mode == 2 && left->troops != right->troops) return left->troops < right->troops;
    return strcmp(left->id, right->id) < 0;
}

static bool rank_less(const Territory *left, const Territory *right) {
    if (dom_score(left) != dom_score(right)) return dom_score(left) > dom_score(right);
    if (left->troops != right->troops) return left->troops > right->troops;
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_filter(const Registry *reg, const ParsedLine *line,
        const Territory **rows, int *count) {
    static const char *const allowed[] = {"faction", "terrain", "min_troops", "max_supply", "min_score", "sort", "limit"};
    if (!allowed_keys(line, allowed, 7)) return ST_BAD_ARG;
    if (lex_has(line, "terrain")) {
        Terrain check;
        if (!dom_terrain_parse(lex_value(line, "terrain"), &check)) return ST_BAD_ARG;
    }
    bool has_min_troops, has_max_supply, has_min_score, has_limit;
    int64_t min_troops = 0, max_supply = 0, min_score = 0, limit = 0;
    StatusCode status = read_bound(line, "min_troops", 0, 9999, &has_min_troops, &min_troops);
    if (status == ST_OK) status = read_bound(line, "max_supply", 0, 9999, &has_max_supply, &max_supply);
    if (status == ST_OK) status = read_bound(line, "min_score", 0, 100000, &has_min_score, &min_score);
    if (status == ST_OK) status = read_bound(line, "limit", 1, 64, &has_limit, &limit);
    if (status != ST_OK) return status;
    if (!has_limit) limit = 64;
    const char *sort_key = lex_value(line, "sort");
    int mode = 0;
    if (sort_key != NULL) {
        if (strcmp(sort_key, "score") == 0) mode = 1;
        else if (strcmp(sort_key, "troops") == 0) mode = 2;
        else if (strcmp(sort_key, "id") != 0) return ST_BAD_ARG;
    }
    int n = 0;
    for (int i = 0; i < reg->count; i++) {
        const Territory *item = &reg->items[i];
        const char *faction = lex_value(line, "faction");
        const char *terrain = lex_value(line, "terrain");
        if (faction != NULL && strcmp(item->faction, faction) != 0) continue;
        if (terrain != NULL && strcmp(dom_terrain_name(item->terrain), terrain) != 0) continue;
        if (has_min_troops && item->troops < min_troops) continue;
        if (has_max_supply && item->supply > max_supply) continue;
        if (has_min_score && dom_score(item) < min_score) continue;
        rows[n++] = item;
    }
    for (int i = 1; i < n; i++) {
        const Territory *key = rows[i];
        int j = i - 1;
        while (j >= 0 && row_less(key, rows[j], mode)) { rows[j + 1] = rows[j]; j--; }
        rows[j + 1] = key;
    }
    *count = n > limit ? (int)limit : n;
    return ST_OK;
}

StatusCode srch_rank(const Registry *reg, const ParsedLine *line,
        const Territory **rows, int *count) {
    static const char *const allowed[] = {"limit"};
    if (!allowed_keys(line, allowed, 1)) return ST_BAD_ARG;
    bool has_limit;
    int64_t limit = 0;
    StatusCode status = read_bound(line, "limit", 1, 64, &has_limit, &limit);
    if (status != ST_OK) return status;
    if (!has_limit) limit = 3;
    int n = 0;
    for (int i = 0; i < reg->count; i++) rows[n++] = &reg->items[i];
    for (int i = 1; i < n; i++) {
        const Territory *key = rows[i];
        int j = i - 1;
        while (j >= 0 && rank_less(key, rows[j])) { rows[j + 1] = rows[j]; j--; }
        rows[j + 1] = key;
    }
    *count = n > limit ? (int)limit : n;
    return ST_OK;
}
