#include "common.h"

static bool field_allowed(const char *key) {
    return strcmp(key, "category") == 0 || strcmp(key, "min") == 0 ||
           strcmp(key, "max") == 0 || strcmp(key, "sort") == 0 ||
           strcmp(key, "order") == 0 || strcmp(key, "top") == 0;
}

static bool id_before(const Receipt *left, const Receipt *right, bool descending) {
    int comparison = strcmp(left->id, right->id);
    return descending ? comparison > 0 : comparison < 0;
}

static bool primary_before(const Receipt *left, const Receipt *right,
                           const char *sort_key, bool descending) {
    int comparison = 0;
    if (strcmp(sort_key, "amount") == 0) {
        if (left->amount < right->amount) comparison = -1;
        if (left->amount > right->amount) comparison = 1;
    } else if (strcmp(sort_key, "date") == 0) {
        if (left->date < right->date) comparison = -1;
        if (left->date > right->date) comparison = 1;
    } else if (strcmp(sort_key, "merchant") == 0) {
        comparison = strcmp(left->merchant, right->merchant);
    }
    return descending ? comparison > 0 : comparison < 0;
}

static void stable_id_sort(Selection *selection, bool descending) {
    int index;
    for (index = 1; index < selection->count; index++) {
        const Receipt *item = selection->items[index];
        int cursor = index - 1;
        while (cursor >= 0 && id_before(item, selection->items[cursor], descending)) {
            selection->items[cursor + 1] = selection->items[cursor];
            cursor--;
        }
        selection->items[cursor + 1] = item;
    }
}

static void stable_primary_sort(Selection *selection, const char *sort_key,
                                bool descending) {
    int index;
    stable_id_sort(selection, false);
    for (index = 1; index < selection->count; index++) {
        const Receipt *item = selection->items[index];
        int cursor = index - 1;
        while (cursor >= 0 &&
               primary_before(item, selection->items[cursor], sort_key, descending)) {
            selection->items[cursor + 1] = selection->items[cursor];
            cursor--;
        }
        selection->items[cursor + 1] = item;
    }
}

StatusCode srch_filter(const Registry *registry, const TokenList *tokens, Selection *out) {
    int token_index;
    bool has_category = false;
    bool descending;
    char category[MAX_CATEGORY + 1];
    char sort_key[16] = "id";
    char order[8] = "asc";
    int64_t minimum = 0;
    int64_t maximum = INT64_C(100000000);
    int64_t limit = -1;
    StatusCode status = ST_OK;
    int index;

    for (token_index = 0; token_index < tokens->count; token_index++) {
        if (!field_allowed(tokens->items[token_index].key)) {
            return ST_BAD_ARG;
        }
    }
    if (lex_get(tokens, "category") != NULL) {
        has_category = true;
        status = lex_category(lex_get(tokens, "category"), category, sizeof(category));
        if (status != ST_OK) return status;
    }
    if (lex_get(tokens, "min") != NULL) {
        status = lex_parse_i64(lex_get(tokens, "min"), 0, INT64_C(100000000), &minimum);
        if (status != ST_OK) return status;
    }
    if (lex_get(tokens, "max") != NULL) {
        status = lex_parse_i64(lex_get(tokens, "max"), 0, INT64_C(100000000), &maximum);
        if (status != ST_OK) return status;
    }
    if (lex_get(tokens, "sort") != NULL) {
        status = lex_sort(lex_get(tokens, "sort"), sort_key, sizeof(sort_key));
        if (status != ST_OK) return status;
    }
    if (lex_get(tokens, "order") != NULL) {
        status = lex_order(lex_get(tokens, "order"), order, sizeof(order));
        if (status != ST_OK) return status;
    }
    if (lex_get(tokens, "top") != NULL) {
        status = lex_parse_i64(lex_get(tokens, "top"), 0, INT64_C(1000), &limit);
        if (status != ST_OK) return status;
    }

    out->count = 0;
    for (index = 0; index < registry->count; index++) {
        const Receipt *receipt = &registry->items[index];
        if (has_category && strcmp(receipt->category, category) != 0) {
            continue;
        }
        if (receipt->amount < minimum || receipt->amount > maximum) {
            continue;
        }
        out->items[out->count++] = receipt;
    }
    descending = strcmp(order, "desc") == 0;
    if (strcmp(sort_key, "id") == 0) {
        stable_id_sort(out, descending);
    } else {
        stable_primary_sort(out, sort_key, descending);
    }
    if (limit >= 0 && (int64_t)out->count > limit) {
        out->count = (int)limit;
    }
    return ST_OK;
}
