#include "common.h"

static const char *const SEARCH_KEYS[] = {
    "q", "genre", "year_min", "year_max", "rating_min", "rating_max",
    "pages_min", "pages_max", "status", "sort", "limit"
};
static const int SEARCH_KEY_COUNT = 11;
static const char *const SORT_KEYS[] = {
    "rating_desc", "rating_asc", "year_desc", "year_asc", "title_asc", "pages_asc"
};
static const int SORT_KEY_COUNT = 6;
static const char *const STATUS_KEYS[] = {"available", "borrowed", "wishlist", "lost"};
static const int STATUS_KEY_COUNT = 4;
static const char *g_mode = "rating_desc";

static int cmp_i64(int64_t left, int64_t right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int title_cmp(const Book *left, const Book *right) {
    char a[121];
    char b[121];
    memcpy(a, left->title, strlen(left->title) + 1);
    memcpy(b, right->title, strlen(right->title) + 1);
    lex_lower(a);
    lex_lower(b);
    return strcmp(a, b);
}

static int cmp_books(const void *pa, const void *pb) {
    const Book *a = (const Book *)pa;
    const Book *b = (const Book *)pb;
    int cmp = 0;
    if (strcmp(g_mode, "rating_asc") == 0) {
        cmp = cmp_i64(a->rating, b->rating);
    } else if (strcmp(g_mode, "year_desc") == 0) {
        cmp = cmp_i64(b->year, a->year);
    } else if (strcmp(g_mode, "year_asc") == 0) {
        cmp = cmp_i64(a->year, b->year);
    } else if (strcmp(g_mode, "pages_asc") == 0) {
        cmp = cmp_i64(a->pages, b->pages);
    } else if (strcmp(g_mode, "rating_desc") == 0) {
        cmp = cmp_i64(b->rating, a->rating);
    }
    if (cmp == 0) {
        cmp = title_cmp(a, b);
    }
    if (cmp == 0) {
        cmp = strcmp(a->bid, b->bid);
    }
    return cmp;
}

static bool query_status(const char *value, char *dest, size_t cap) {
    char buffer[64];
    size_t len = strlen(value);
    if (len >= sizeof(buffer)) {
        return false;
    }
    memcpy(buffer, value, len + 1);
    lex_trim(buffer);
    lex_lower(buffer);
    if (!lex_in_list(buffer, STATUS_KEYS, STATUS_KEY_COUNT) || strlen(buffer) >= cap) {
        return false;
    }
    memcpy(dest, buffer, strlen(buffer) + 1);
    return true;
}

StatusCode srch_parse_query(TokenList *tokens, Query *query) {
    memset(query, 0, sizeof(*query));
    memcpy(query->sort, "rating_desc", sizeof("rating_desc"));
    query->limit = 50;
    char *keys[LEX_MAX_TOKENS];
    char *values[LEX_MAX_TOKENS];
    int count = tokens->count;
    for (int i = 0; i < count; i++) {
        if (!lex_kv(tokens->items[i], &keys[i], &values[i])) {
            return ST_SYNTAX;
        }
        if (!lex_in_list(keys[i], SEARCH_KEYS, SEARCH_KEY_COUNT)) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < i; j++) {
            if (strcmp(keys[i], keys[j]) == 0) {
                return ST_BAD_ARG;
            }
        }
    }
    for (int i = 0; i < count; i++) {
        if (strcmp(keys[i], "q") == 0) {
            char buffer[256];
            size_t len = strlen(values[i]);
            if (len >= sizeof(buffer)) {
                return ST_BAD_ARG;
            }
            memcpy(buffer, values[i], len + 1);
            lex_trim(buffer);
            if (buffer[0] == '\0' || strlen(buffer) > 120) {
                return ST_BAD_ARG;
            }
            lex_lower(buffer);
            memcpy(query->q, buffer, strlen(buffer) + 1);
            query->has_q = true;
        } else if (strcmp(keys[i], "genre") == 0) {
            char buffer[128];
            size_t len = strlen(values[i]);
            if (len >= sizeof(buffer)) {
                return ST_BAD_ARG;
            }
            memcpy(buffer, values[i], len + 1);
            lex_trim(buffer);
            lex_lower(buffer);
            if (buffer[0] == '\0' || strlen(buffer) >= sizeof(query->genre)) {
                return ST_BAD_ARG;
            }
            memcpy(query->genre, buffer, strlen(buffer) + 1);
            query->has_genre = true;
        } else if (strcmp(keys[i], "status") == 0) {
            if (!query_status(values[i], query->status, sizeof(query->status))) {
                return ST_BAD_ARG;
            }
            query->has_status = true;
        } else if (strcmp(keys[i], "sort") == 0) {
            char buffer[64];
            size_t len = strlen(values[i]);
            if (len >= sizeof(buffer)) {
                return ST_BAD_ARG;
            }
            memcpy(buffer, values[i], len + 1);
            lex_trim(buffer);
            lex_lower(buffer);
            if (!lex_in_list(buffer, SORT_KEYS, SORT_KEY_COUNT)) {
                return ST_BAD_ARG;
            }
            memcpy(query->sort, buffer, strlen(buffer) + 1);
        } else if (strcmp(keys[i], "limit") == 0) {
            StatusCode code = lex_i64(values[i], 1, 1000, &query->limit);
            if (code != ST_OK) {
                return code;
            }
        } else if (strcmp(keys[i], "year_min") == 0) {
            StatusCode code = lex_i64(values[i], 0, 9999, &query->year_min);
            if (code != ST_OK) {
                return code;
            }
            query->has_year_min = true;
        } else if (strcmp(keys[i], "year_max") == 0) {
            StatusCode code = lex_i64(values[i], 0, 9999, &query->year_max);
            if (code != ST_OK) {
                return code;
            }
            query->has_year_max = true;
        } else if (strcmp(keys[i], "rating_min") == 0) {
            StatusCode code = lex_i64(values[i], 0, 1000, &query->rating_min);
            if (code != ST_OK) {
                return code;
            }
            query->has_rating_min = true;
        } else if (strcmp(keys[i], "rating_max") == 0) {
            StatusCode code = lex_i64(values[i], 0, 1000, &query->rating_max);
            if (code != ST_OK) {
                return code;
            }
            query->has_rating_max = true;
        } else if (strcmp(keys[i], "pages_min") == 0) {
            StatusCode code = lex_i64(values[i], 0, 100000, &query->pages_min);
            if (code != ST_OK) {
                return code;
            }
            query->has_pages_min = true;
        } else if (strcmp(keys[i], "pages_max") == 0) {
            StatusCode code = lex_i64(values[i], 0, 100000, &query->pages_max);
            if (code != ST_OK) {
                return code;
            }
            query->has_pages_max = true;
        }
    }
    if (query->has_year_min && query->has_year_max && query->year_min > query->year_max) {
        return ST_RANGE;
    }
    if (query->has_rating_min && query->has_rating_max && query->rating_min > query->rating_max) {
        return ST_RANGE;
    }
    if (query->has_pages_min && query->has_pages_max && query->pages_min > query->pages_max) {
        return ST_RANGE;
    }
    return ST_OK;
}

bool srch_matches(const Book *book, const Query *query) {
    if (query->has_q) {
        char haystack[1024];
        char kw[256];
        kw[0] = '\0';
        size_t used = 0;
        for (int i = 0; i < book->keyword_count; i++) {
            if (i > 0) {
                kw[used] = ' ';
                used++;
            }
            size_t len = strlen(book->keywords[i]);
            memcpy(kw + used, book->keywords[i], len);
            used += len;
            kw[used] = '\0';
        }
        snprintf(haystack, sizeof(haystack), "%s %s %s", book->title, book->author, kw);
        lex_lower(haystack);
        if (strstr(haystack, query->q) == NULL) {
            return false;
        }
    }
    if (query->has_genre && strcmp(book->genre, query->genre) != 0) return false;
    if (query->has_status && strcmp(book->status, query->status) != 0) return false;
    if (query->has_year_min && book->year < query->year_min) return false;
    if (query->has_year_max && book->year > query->year_max) return false;
    if (query->has_rating_min && book->rating < query->rating_min) return false;
    if (query->has_rating_max && book->rating > query->rating_max) return false;
    if (query->has_pages_min && book->pages < query->pages_min) return false;
    if (query->has_pages_max && book->pages > query->pages_max) return false;
    return true;
}

StatusCode srch_run(Registry *reg, TokenList *tokens, LineBuf *out) {
    Query query;
    StatusCode code = srch_parse_query(tokens, &query);
    if (code != ST_OK) {
        return code;
    }
    size_t total = reg_count(reg);
    Book *hits = (Book *)malloc((total == 0 ? 1 : total) * sizeof(Book));
    if (hits == NULL) {
        return ST_RANGE;
    }
    size_t count = 0;
    for (size_t i = 0; i < total; i++) {
        const Book *book = reg_at(reg, i);
        if (book != NULL && srch_matches(book, &query)) {
            hits[count] = *book;
            count++;
        }
    }
    g_mode = query.sort;
    qsort(hits, count, sizeof(Book), cmp_books);
    size_t returned = count < (size_t)query.limit ? count : (size_t)query.limit;
    lines_pushf(out, "OK %" PRIi64, (int64_t)returned);
    char rendered[RENDER_MAX_LEN];
    for (size_t i = 0; i < returned; i++) {
        dom_render(&hits[i], rendered, sizeof(rendered));
        lines_push(out, rendered);
    }
    free(hits);
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, TokenList *tokens, LineBuf *out) {
    char *keys[LEX_MAX_TOKENS];
    char *values[LEX_MAX_TOKENS];
    int count = tokens->count;
    bool has_k = false;
    bool has_genre = false;
    char genre[41];
    int64_t size = 0;
    for (int i = 0; i < count; i++) {
        if (!lex_kv(tokens->items[i], &keys[i], &values[i])) {
            return ST_SYNTAX;
        }
        if (strcmp(keys[i], "k") == 0) {
            if (has_k) {
                return ST_BAD_ARG;
            }
            StatusCode code = lex_i64(values[i], 1, 100, &size);
            if (code != ST_OK) {
                return code;
            }
            has_k = true;
        } else if (strcmp(keys[i], "genre") == 0) {
            if (has_genre) {
                return ST_BAD_ARG;
            }
            char buffer[128];
            size_t len = strlen(values[i]);
            if (len >= sizeof(buffer)) {
                return ST_BAD_ARG;
            }
            memcpy(buffer, values[i], len + 1);
            lex_trim(buffer);
            lex_lower(buffer);
            if (buffer[0] == '\0' || strlen(buffer) >= sizeof(genre)) {
                return ST_BAD_ARG;
            }
            memcpy(genre, buffer, strlen(buffer) + 1);
            has_genre = true;
        } else {
            return ST_BAD_ARG;
        }
    }
    if (!has_k) {
        return ST_BAD_ARG;
    }
    size_t total = reg_count(reg);
    Book *pool = (Book *)malloc((total == 0 ? 1 : total) * sizeof(Book));
    if (pool == NULL) {
        return ST_RANGE;
    }
    size_t pool_len = 0;
    for (size_t i = 0; i < total; i++) {
        const Book *book = reg_at(reg, i);
        if (book != NULL && (!has_genre || strcmp(book->genre, genre) == 0)) {
            pool[pool_len] = *book;
            pool_len++;
        }
    }
    if (pool_len == 0) {
        free(pool);
        return ST_EMPTY;
    }
    g_mode = "rating_desc";
    qsort(pool, pool_len, sizeof(Book), cmp_books);
    size_t returned = pool_len < (size_t)size ? pool_len : (size_t)size;
    lines_pushf(out, "OK %" PRIi64, (int64_t)returned);
    for (size_t i = 0; i < returned; i++) {
        lines_pushf(out, "%" PRIi64 "|%s|%" PRIi64 "|%s", (int64_t)(i + 1),
                    pool[i].bid, pool[i].rating, pool[i].title);
    }
    free(pool);
    return ST_OK;
}
