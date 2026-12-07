#include "common.h"

static bool is_text_field(const char *field) {
    return strcmp(field, "title") == 0 || strcmp(field, "author") == 0 ||
           strcmp(field, "genre") == 0;
}

static size_t text_limit(const char *field) {
    if (strcmp(field, "title") == 0) {
        return MAX_TITLE_LEN;
    }
    if (strcmp(field, "author") == 0) {
        return MAX_AUTHOR_LEN;
    }
    return MAX_GENRE_LEN;
}

static bool decode_number(const char *field, const char *text, Book *book,
                          StatusCode *status) {
    int64_t low = 0;
    int64_t high = 0;
    if (strcmp(field, "id") == 0) {
        low = 1;
        high = 1000000;
    } else if (strcmp(field, "year") == 0) {
        high = 9999;
    } else if (strcmp(field, "words") == 0) {
        high = 10000000;
    } else {
        high = 10000;
    }
    int64_t number = 0;
    if (!lex_decode_int(text, low, high, &number, status)) {
        return false;
    }
    if (strcmp(field, "id") == 0) {
        book->id = number;
    } else if (strcmp(field, "year") == 0) {
        book->year = number;
    } else if (strcmp(field, "words") == 0) {
        book->words = number;
    } else {
        book->rating = number;
    }
    return true;
}

static bool assign_text(Book *book, const char *field, const char *value,
                        StatusCode *status) {
    if (!lex_valid_text(value, text_limit(field))) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (strcmp(field, "title") == 0) {
        memcpy(book->title, value, strlen(value) + 1);
    } else if (strcmp(field, "author") == 0) {
        memcpy(book->author, value, strlen(value) + 1);
    } else {
        memcpy(book->genre, value, strlen(value) + 1);
    }
    return true;
}

bool dom_build_book(const Pair *pairs, int count, Book *book, StatusCode *status) {
    static const char *fields[] = {"id", "title", "author", "year",
                                   "genre", "words", "rating"};
    if (count != 7) {
        *status = ST_BAD_ARG;
        return false;
    }
    for (size_t index = 0; index < 7; index += 1) {
        if (lex_pair_find(pairs, count, fields[index]) < 0) {
            *status = ST_BAD_ARG;
            return false;
        }
    }
    Book built;
    memset(&built, 0, sizeof(built));
    for (size_t index = 0; index < 7; index += 1) {
        const char *field = fields[index];
        int found = lex_pair_find(pairs, count, field);
        const char *value = pairs[found].value;
        if (is_text_field(field)) {
            if (!assign_text(&built, field, value, status)) {
                return false;
            }
        } else if (!decode_number(field, value, &built, status)) {
            return false;
        }
    }
    *book = built;
    return true;
}

bool dom_update_book(const Book *book, const Pair *pairs, int count,
                     Book *result, StatusCode *status) {
    static const char *mutable_fields[] = {"title", "author", "year",
                                           "genre", "words", "rating"};
    if (count < 2 || lex_pair_find(pairs, count, "id") < 0) {
        *status = ST_BAD_ARG;
        return false;
    }
    for (int index = 0; index < count; index += 1) {
        bool allowed = strcmp(pairs[index].key, "id") == 0;
        for (size_t field = 0; field < 6; field += 1) {
            if (strcmp(pairs[index].key, mutable_fields[field]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            *status = ST_BAD_ARG;
            return false;
        }
    }
    Book changed = *book;
    for (int index = 0; index < count; index += 1) {
        const char *field = pairs[index].key;
        if (strcmp(field, "id") == 0) {
            continue;
        }
        if (is_text_field(field)) {
            if (!assign_text(&changed, field, pairs[index].value, status)) {
                return false;
            }
        } else if (!decode_number(field, pairs[index].value, &changed, status)) {
            return false;
        }
    }
    *result = changed;
    return true;
}

bool dom_valid_sort(const char *value) {
    return strcmp(value, "rating") == 0 || strcmp(value, "year") == 0 ||
           strcmp(value, "words") == 0 || strcmp(value, "title") == 0 ||
           strcmp(value, "id") == 0;
}

bool dom_valid_order(const char *value) {
    return strcmp(value, "asc") == 0 || strcmp(value, "desc") == 0;
}
