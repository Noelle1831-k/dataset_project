#include "common.h"

static const char *FILTER_KEYS[] = {
    "id", "min_len", "max_len", "generated", "min_score",
    "has_symbols", "ambiguous"
};
static const int FILTER_KEY_COUNT = 7;

StatusCode srch_filter(const Registry *registry, const ParsedLine *parsed,
                       RecipeList *matches) {
    StatusCode status = lex_reject_unknown(parsed, FILTER_KEYS, FILTER_KEY_COUNT);
    if (status != ST_OK) {
        return status;
    }
    char wanted_id[MAX_ID_LEN + 1];
    status = lex_parse_id(parsed, "id", false, wanted_id);
    if (status != ST_OK) {
        return status;
    }
    int64_t min_len = 0, max_len = 0, min_score = 0;
    status = lex_parse_int(parsed, "min_len", 0, 128, false, 0, &min_len);
    if (status != ST_OK) return status;
    status = lex_parse_int(parsed, "max_len", 0, 128, false, 128, &max_len);
    if (status != ST_OK) return status;
    status = lex_parse_int(parsed, "min_score", 0, 1000000000, false, 0,
                           &min_score);
    if (status != ST_OK) return status;
    int generated = -1, has_symbols = -1, ambiguous = -1;
    status = lex_parse_bool(parsed, "generated", false, -1, &generated);
    if (status == ST_OK) {
        status = lex_parse_bool(parsed, "has_symbols", false, -1, &has_symbols);
    }
    if (status == ST_OK) {
        status = lex_parse_bool(parsed, "ambiguous", false, -1, &ambiguous);
    }
    if (status != ST_OK) {
        return status;
    }
    if (min_len > max_len) {
        return ST_RANGE;
    }
    RecipeList all;
    reg_all(registry, &all);
    matches->count = 0;
    for (int i = 0; i < all.count; ++i) {
        const Recipe *recipe = &all.items[i];
        if (wanted_id[0] != '\0' && strcmp(recipe->rid, wanted_id) != 0) {
            continue;
        }
        if (recipe->length < min_len || recipe->length > max_len) {
            continue;
        }
        if (generated >= 0 && (recipe->generated ? 1 : 0) != generated) {
            continue;
        }
        if (min_score > 0 && recipe->score < min_score) {
            continue;
        }
        if (has_symbols >= 0 && recipe->symbols != has_symbols) {
            continue;
        }
        if (ambiguous >= 0 && recipe->ambiguous != ambiguous) {
            continue;
        }
        matches->items[matches->count] = *recipe;
        matches->count += 1;
    }
    return ST_OK;
}

static int compare_rank(const void *left, const void *right) {
    const Recipe *a = (const Recipe *)left;
    const Recipe *b = (const Recipe *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->length != b->length) {
        return a->length > b->length ? -1 : 1;
    }
    return strcmp(a->rid, b->rid);
}

StatusCode srch_rank(const Registry *registry, int limit, RecipeList *ordered) {
    reg_all(registry, ordered);
    if (ordered->count == 0) {
        return ST_EMPTY;
    }
    qsort(ordered->items, (size_t)ordered->count, sizeof(Recipe), compare_rank);
    if (ordered->count > limit) {
        ordered->count = limit;
    }
    return ST_OK;
}

void srch_scan_ids(const Registry *registry, const char *prefix,
                   char ids[][MAX_ID_LEN + 1], int *count) {
    *count = 0;
    RecipeList all;
    reg_all(registry, &all);
    size_t prefix_len = strlen(prefix);
    for (int i = 0; i < all.count; ++i) {
        if (strncmp(all.items[i].rid, prefix, prefix_len) == 0) {
            snprintf(ids[*count], MAX_ID_LEN + 1, "%s", all.items[i].rid);
            *count += 1;
        }
    }
}
