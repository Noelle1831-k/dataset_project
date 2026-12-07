#include "common.h"

static const char *const SRCH_SORT_KEYS[] = {"id", "hp", "threat", "sector"};
static int srch_sort_mode = 0;
static int srch_descending = 0;

static int compare_enemies(const void *left, const void *right) {
    const Enemy *a = (const Enemy *)left;
    const Enemy *b = (const Enemy *)right;
    int primary = 0;
    if (srch_sort_mode == 1) {
        primary = (a->hp > b->hp) - (a->hp < b->hp);
    } else if (srch_sort_mode == 2) {
        primary = (a->threat > b->threat) - (a->threat < b->threat);
    } else if (srch_sort_mode == 3) {
        primary = (a->sector > b->sector) - (a->sector < b->sector);
    } else {
        primary = strcmp(a->ident, b->ident);
    }
    if (primary != 0) {
        return srch_descending ? -primary : primary;
    }
    return strcmp(a->ident, b->ident);
}

static bool srch_parse(const Lexed *lexed, int *key_mode, const char **value,
                       int *sort_mode, int *descending, int *limit) {
    const char *required[] = {"mode", "key", "value"};
    const char *optional[] = {"sort", "order", "limit"};
    if (lex_keys(lexed, required, 3, optional, 3) != NULL) {
        return false;
    }
    const char *key = lex_get(lexed, "key");
    *value = lex_get(lexed, "value");
    if (strcmp(key, "kind") == 0) {
        *key_mode = 0;
        if (!dom_kind_ok(*value)) {
            return false;
        }
    } else if (strcmp(key, "state") == 0) {
        static const char *const states[] = {"active", "down"};
        *key_mode = 1;
        if (!lex_choice(*value, states, 2)) {
            return false;
        }
    } else if (strcmp(key, "sector") == 0) {
        int64_t parsed = 0;
        *key_mode = 2;
        if (!lex_int(*value, 0, MAX_SECTOR, &parsed)) {
            return false;
        }
    } else {
        return false;
    }
    const char *sort_key = lex_get(lexed, "sort");
    if (sort_key == NULL) {
        sort_key = "id";
    }
    *sort_mode = -1;
    for (int i = 0; i < 4; ++i) {
        if (strcmp(sort_key, SRCH_SORT_KEYS[i]) == 0) {
            *sort_mode = i;
        }
    }
    if (*sort_mode < 0) {
        return false;
    }
    const char *order = lex_get(lexed, "order");
    if (order == NULL) {
        order = "asc";
    }
    if (strcmp(order, "asc") == 0) {
        *descending = 0;
    } else if (strcmp(order, "desc") == 0) {
        *descending = 1;
    } else {
        return false;
    }
    const char *limit_text = lex_get(lexed, "limit");
    if (limit_text == NULL) {
        limit_text = "20";
    }
    int64_t parsed_limit = 0;
    if (!lex_int(limit_text, 1, 50, &parsed_limit)) {
        return false;
    }
    *limit = (int)parsed_limit;
    return true;
}

bool srch_build(const Registry *registry, const Lexed *lexed, SearchResult *result) {
    int key_mode = 0;
    const char *value = NULL;
    int sort_mode = 0;
    int descending = 0;
    int limit = 20;
    result->line_count = 0;
    result->error = NULL;
    if (!srch_parse(lexed, &key_mode, &value, &sort_mode, &descending, &limit)) {
        result->error = "BAD_ARG";
        return false;
    }
    Enemy matches[ENEMY_CAP];
    int match_count = 0;
    for (int i = 0; i < registry->count; ++i) {
        const Enemy *enemy = &registry->items[i];
        bool matched = false;
        if (key_mode == 0) {
            matched = strcmp(enemy->kind, value) == 0;
        } else if (key_mode == 1) {
            matched = strcmp(dom_enemy_state(enemy), value) == 0;
        } else {
            int64_t sector = 0;
            lex_int(value, 0, MAX_SECTOR, &sector);
            matched = enemy->sector == (int)sector;
        }
        if (matched) {
            matches[match_count++] = *enemy;
        }
    }
    srch_sort_mode = sort_mode;
    srch_descending = descending;
    qsort(matches, (size_t)match_count, sizeof(Enemy), compare_enemies);
    int returned = match_count < limit ? match_count : limit;
    met_filter_header(result->lines[0], SEARCH_LINE_MAX, match_count, returned,
                      reg_total(registry));
    result->line_count = 1;
    for (int i = 0; i < returned; ++i) {
        met_enemy(result->lines[result->line_count], SEARCH_LINE_MAX, &matches[i]);
        result->line_count++;
    }
    return true;
}
