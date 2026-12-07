#include "common.h"

#define ARRAY_LEN(array) (sizeof(array) / sizeof((array)[0]))
static const char *const SEARCH_KEYS[] = {
    "category", "min_price", "max_price", "min_rating", "sort", "limit"
};
static const char *const LEADER_KEYS[] = {"category", "k"};
static const char *const SORT_VALUES[] = {"price", "rating", "name", "id"};
static SortMode srch_sort_mode = SORT_ID;

static bool srch_seen(const char seen[][LEX_TOKEN_CAP], size_t count, const char *key) {
    for (size_t index = 0; index < count; index++) {
        if (strcmp(seen[index], key) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode srch_parse(const Tokens *tokens, size_t start, SearchQuery *query) {
    char seen[8][LEX_TOKEN_CAP];
    size_t seen_count = 0;
    query->has_category = false;
    query->min_price = 0;
    query->max_price = 100000000;
    query->min_rating = 0;
    query->sort = SORT_ID;
    query->limit = 100;
    for (size_t index = start; index < tokens->count; index++) {
        char key[LEX_TOKEN_CAP];
        char value[LEX_TOKEN_CAP];
        StatusCode status = lex_parse_option(tokens->items[index], SEARCH_KEYS,
                                             ARRAY_LEN(SEARCH_KEYS), key, sizeof(key),
                                             value, sizeof(value));
        if (status != ST_OK) return status;
        if (srch_seen(seen, seen_count, key)) return ST_SYNTAX;
        memcpy(seen[seen_count], key, strlen(key) + 1);
        seen_count++;
        if (strcmp(key, "category") == 0) {
            status = lex_parse_word(value, 24, query->category, sizeof(query->category));
            if (status != ST_OK) return status;
            query->has_category = true;
        } else if (strcmp(key, "min_price") == 0) {
            status = lex_parse_int(value, 0, 100000000, &query->min_price);
            if (status != ST_OK) return status;
        } else if (strcmp(key, "max_price") == 0) {
            status = lex_parse_int(value, 0, 100000000, &query->max_price);
            if (status != ST_OK) return status;
        } else if (strcmp(key, "min_rating") == 0) {
            status = lex_parse_int(value, 0, 50000, &query->min_rating);
            if (status != ST_OK) return status;
        } else if (strcmp(key, "sort") == 0) {
            char mode[LEX_TOKEN_CAP];
            status = lex_parse_enum(value, SORT_VALUES, ARRAY_LEN(SORT_VALUES),
                                    mode, sizeof(mode));
            if (status != ST_OK) return status;
            if (strcmp(mode, "price") == 0) query->sort = SORT_PRICE;
            else if (strcmp(mode, "rating") == 0) query->sort = SORT_RATING;
            else if (strcmp(mode, "name") == 0) query->sort = SORT_NAME;
            else query->sort = SORT_ID;
        } else {
            status = lex_parse_int(value, 1, 100, &query->limit);
            if (status != ST_OK) return status;
        }
    }
    return query->min_price > query->max_price ? ST_BAD_ARG : ST_OK;
}

static bool srch_matches(const Product *item, const SearchQuery *query) {
    if (query->has_category && strcmp(item->category, query->category) != 0) return false;
    if (item->price < query->min_price || item->price > query->max_price) return false;
    if (item->rating < query->min_rating) return false;
    return true;
}

static int srch_cmp_price(const void *left, const void *right) {
    const Product *a = left;
    const Product *b = right;
    if (a->price != b->price) return (a->price > b->price) - (a->price < b->price);
    if (a->rating != b->rating) return (a->rating < b->rating) - (a->rating > b->rating);
    int names = strcmp(a->name, b->name);
    if (names != 0) return names;
    return strcmp(a->pid, b->pid);
}

static int srch_cmp_rating(const void *left, const void *right) {
    const Product *a = left;
    const Product *b = right;
    if (a->rating != b->rating) return (a->rating < b->rating) - (a->rating > b->rating);
    if (a->price != b->price) return (a->price > b->price) - (a->price < b->price);
    int names = strcmp(a->name, b->name);
    if (names != 0) return names;
    return strcmp(a->pid, b->pid);
}

static int srch_cmp_name(const void *left, const void *right) {
    const Product *a = left;
    const Product *b = right;
    int names = strcmp(a->name, b->name);
    if (names != 0) return names;
    return strcmp(a->pid, b->pid);
}

static int srch_cmp_id(const void *left, const void *right) {
    const Product *a = left;
    const Product *b = right;
    return strcmp(a->pid, b->pid);
}

static int srch_cmp_dispatch(const void *left, const void *right) {
    if (srch_sort_mode == SORT_PRICE) return srch_cmp_price(left, right);
    if (srch_sort_mode == SORT_RATING) return srch_cmp_rating(left, right);
    if (srch_sort_mode == SORT_NAME) return srch_cmp_name(left, right);
    return srch_cmp_id(left, right);
}

static void srch_render_item(const Product *item, TextBuf *out) {
    met_buf_line(out, "ITEM id=%s name=%s category=%s price=%" PRId64
                 " stock=%" PRId64 " rating=%" PRId64,
                 item->pid, item->name, item->category,
                 item->price, item->stock, item->rating);
}

StatusCode srch_search(const Registry *reg, const Tokens *tokens, size_t start,
                       TextBuf *out) {
    SearchQuery query;
    StatusCode status = srch_parse(tokens, start, &query);
    if (status != ST_OK) return status;
    Product hits[REG_CAP];
    size_t count = 0;
    for (size_t index = 0; index < reg->count; index++) {
        if (srch_matches(&reg->items[index], &query)) {
            hits[count++] = reg->items[index];
        }
    }
    srch_sort_mode = query.sort;
    qsort(hits, count, sizeof(Product), srch_cmp_dispatch);
    if ((int64_t)count > query.limit) count = (size_t)query.limit;
    met_buf_line(out, "COUNT %zu", count);
    for (size_t index = 0; index < count; index++) {
        srch_render_item(&hits[index], out);
    }
    return ST_OK;
}

static int srch_cmp_leader(const void *left, const void *right) {
    const Product *a = left;
    const Product *b = right;
    if (a->rating != b->rating) return (a->rating < b->rating) - (a->rating > b->rating);
    if (a->price != b->price) return (a->price > b->price) - (a->price < b->price);
    int names = strcmp(a->name, b->name);
    if (names != 0) return names;
    return strcmp(a->pid, b->pid);
}

StatusCode srch_leaderboard(const Registry *reg, const Tokens *tokens, size_t start,
                            TextBuf *out) {
    bool has_category = false;
    char category[25] = "";
    int64_t limit = 5;
    char seen[4][LEX_TOKEN_CAP];
    size_t seen_count = 0;
    for (size_t index = start; index < tokens->count; index++) {
        char key[LEX_TOKEN_CAP];
        char value[LEX_TOKEN_CAP];
        StatusCode status = lex_parse_option(tokens->items[index], LEADER_KEYS,
                                             ARRAY_LEN(LEADER_KEYS), key, sizeof(key),
                                             value, sizeof(value));
        if (status != ST_OK) return status;
        if (srch_seen(seen, seen_count, key)) return ST_SYNTAX;
        memcpy(seen[seen_count], key, strlen(key) + 1);
        seen_count++;
        if (strcmp(key, "category") == 0) {
            status = lex_parse_word(value, 24, category, sizeof(category));
            if (status != ST_OK) return status;
            has_category = true;
        } else {
            status = lex_parse_int(value, 1, 100, &limit);
            if (status != ST_OK) return status;
        }
    }
    Product hits[REG_CAP];
    size_t count = 0;
    for (size_t index = 0; index < reg->count; index++) {
        if (!has_category || strcmp(reg->items[index].category, category) == 0) {
            hits[count++] = reg->items[index];
        }
    }
    qsort(hits, count, sizeof(Product), srch_cmp_leader);
    if ((int64_t)count > limit) count = (size_t)limit;
    met_buf_line(out, "LEADERBOARD %zu", count);
    for (size_t index = 0; index < count; index++) {
        met_buf_line(out, "RANK=%zu id=%s rating=%" PRId64 " price=%" PRId64,
                     index + 1, hits[index].pid, hits[index].rating, hits[index].price);
    }
    return ST_OK;
}
