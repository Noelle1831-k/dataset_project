#include "common.h"

static const char *const FIELD_KEYS[] = {
    "title", "author", "year", "genre", "keywords", "rating", "pages", "status"
};
static const int FIELD_KEY_COUNT = 8;
static const char *const STATUS_KEYS[] = {"available", "borrowed", "wishlist", "lost"};
static const int STATUS_KEY_COUNT = 4;

static StatusCode dom_text_field(const char *value, char *dest, size_t cap) {
    char buffer[256];
    size_t len = strlen(value);
    if (len >= sizeof(buffer)) {
        return ST_BAD_ARG;
    }
    memcpy(buffer, value, len + 1);
    lex_trim(buffer);
    if (buffer[0] == '\0' || strchr(buffer, '|') != NULL || strlen(buffer) > cap - 1) {
        return ST_BAD_ARG;
    }
    memcpy(dest, buffer, strlen(buffer) + 1);
    return ST_OK;
}

static StatusCode dom_genre_field(const char *value, char *dest, size_t cap) {
    char buffer[128];
    size_t len = strlen(value);
    if (len >= sizeof(buffer)) {
        return ST_BAD_ARG;
    }
    memcpy(buffer, value, len + 1);
    lex_trim(buffer);
    lex_lower(buffer);
    if (buffer[0] == '\0' || strlen(buffer) > cap - 1) {
        return ST_BAD_ARG;
    }
    memcpy(dest, buffer, strlen(buffer) + 1);
    return ST_OK;
}

static StatusCode dom_status_field(const char *value, char *dest, size_t cap) {
    char buffer[64];
    size_t len = strlen(value);
    if (len >= sizeof(buffer)) {
        return ST_BAD_ARG;
    }
    memcpy(buffer, value, len + 1);
    lex_trim(buffer);
    lex_lower(buffer);
    if (!lex_in_list(buffer, STATUS_KEYS, STATUS_KEY_COUNT) || strlen(buffer) > cap - 1) {
        return ST_BAD_ARG;
    }
    memcpy(dest, buffer, strlen(buffer) + 1);
    return ST_OK;
}

StatusCode dom_book_from_fields(const TokenList *fields, Book *out) {
    if (fields->count != 8) {
        return ST_SYNTAX;
    }
    if (!lex_valid_id(fields->items[0])) {
        return ST_BAD_ARG;
    }
    Book book;
    memset(&book, 0, sizeof(book));
    memcpy(book.bid, fields->items[0], strlen(fields->items[0]) + 1);
    StatusCode code = dom_text_field(fields->items[1], book.title, sizeof(book.title));
    if (code != ST_OK) {
        return code;
    }
    code = dom_text_field(fields->items[2], book.author, sizeof(book.author));
    if (code != ST_OK) {
        return code;
    }
    code = lex_i64(fields->items[3], 1000, 2100, &book.year);
    if (code != ST_OK) {
        return code;
    }
    code = dom_genre_field(fields->items[4], book.genre, sizeof(book.genre));
    if (code != ST_OK) {
        return code;
    }
    lex_keywords(fields->items[5], &book);
    code = lex_i64(fields->items[6], 0, 1000, &book.rating);
    if (code != ST_OK) {
        return code;
    }
    code = lex_i64(fields->items[7], 1, 100000, &book.pages);
    if (code != ST_OK) {
        return code;
    }
    memcpy(book.status, "available", sizeof("available"));
    *out = book;
    return ST_OK;
}

StatusCode dom_check_patch_keys(TokenList *tokens) {
    if (tokens->count == 0) {
        return ST_BAD_ARG;
    }
    char seen[LEX_MAX_TOKENS][41];
    int seen_count = 0;
    for (int i = 0; i < tokens->count; i++) {
        char work[160];
        size_t len = strlen(tokens->items[i]);
        if (len >= sizeof(work)) {
            return ST_BAD_ARG;
        }
        memcpy(work, tokens->items[i], len + 1);
        char *eq = strchr(work, '=');
        if (eq == NULL) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        char *key = work;
        lex_trim(key);
        lex_lower(key);
        if (!lex_in_list(key, FIELD_KEYS, FIELD_KEY_COUNT)) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < seen_count; j++) {
            if (strcmp(seen[j], key) == 0) {
                return ST_BAD_ARG;
            }
        }
        if (seen_count < LEX_MAX_TOKENS) {
            memcpy(seen[seen_count], key, strlen(key) + 1);
            seen_count++;
        }
    }
    return ST_OK;
}

StatusCode dom_apply_patch(Book *book, TokenList *tokens) {
    char *keys[LEX_MAX_TOKENS];
    char *values[LEX_MAX_TOKENS];
    int count = tokens->count;
    if (count == 0) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < count; i++) {
        if (!lex_kv(tokens->items[i], &keys[i], &values[i])) {
            return ST_SYNTAX;
        }
        if (!lex_in_list(keys[i], FIELD_KEYS, FIELD_KEY_COUNT)) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < i; j++) {
            if (strcmp(keys[i], keys[j]) == 0) {
                return ST_BAD_ARG;
            }
        }
    }
    Book next = *book;
    for (int i = 0; i < count; i++) {
        StatusCode code = ST_BAD_ARG;
        if (strcmp(keys[i], "title") == 0) {
            code = dom_text_field(values[i], next.title, sizeof(next.title));
        } else if (strcmp(keys[i], "author") == 0) {
            code = dom_text_field(values[i], next.author, sizeof(next.author));
        } else if (strcmp(keys[i], "year") == 0) {
            code = lex_i64(values[i], 1000, 2100, &next.year);
        } else if (strcmp(keys[i], "genre") == 0) {
            code = dom_genre_field(values[i], next.genre, sizeof(next.genre));
        } else if (strcmp(keys[i], "keywords") == 0) {
            lex_keywords(values[i], &next);
            code = ST_OK;
        } else if (strcmp(keys[i], "rating") == 0) {
            code = lex_i64(values[i], 0, 1000, &next.rating);
        } else if (strcmp(keys[i], "pages") == 0) {
            code = lex_i64(values[i], 1, 100000, &next.pages);
        } else if (strcmp(keys[i], "status") == 0) {
            code = dom_status_field(values[i], next.status, sizeof(next.status));
        }
        if (code != ST_OK) {
            return code;
        }
    }
    *book = next;
    return ST_OK;
}

void dom_render(const Book *book, char *out, size_t cap) {
    char kw[RENDER_MAX_LEN];
    kw[0] = '\0';
    size_t used = 0;
    for (int i = 0; i < book->keyword_count; i++) {
        if (i > 0) {
            kw[used] = ';';
            used++;
        }
        size_t len = strlen(book->keywords[i]);
        memcpy(kw + used, book->keywords[i], len);
        used += len;
        kw[used] = '\0';
    }
    if (used == 0) {
        memcpy(kw, "-", 2);
    }
    snprintf(out, cap, "%s|%s|%s|%" PRIi64 "|%s|%s|%" PRIi64 "|%" PRIi64 "|%s",
             book->bid, book->title, book->author, book->year, book->genre, kw,
             book->rating, book->pages, book->status);
}
