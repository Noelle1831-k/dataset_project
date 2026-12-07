#include "common.h"

static void reg_tally(Registry *reg, const char *genre, int delta) {
    for (int i = 0; i < reg->genre_len; i++) {
        if (strcmp(reg->genres[i].genre, genre) == 0) {
            reg->genres[i].count += delta;
            if (reg->genres[i].count <= 0) {
                for (int j = i; j + 1 < reg->genre_len; j++) {
                    reg->genres[j] = reg->genres[j + 1];
                }
                reg->genre_len--;
            }
            return;
        }
    }
    if (delta > 0 && reg->genre_len < GENRE_MAX_ENTRIES) {
        memcpy(reg->genres[reg->genre_len].genre, genre, strlen(genre) + 1);
        reg->genres[reg->genre_len].count = delta;
        reg->genre_len++;
    }
}

void reg_init(Registry *reg) {
    reg->books = NULL;
    reg->len = 0;
    reg->cap = 0;
    reg->genre_len = 0;
}

void reg_free(Registry *reg) {
    free(reg->books);
    reg->books = NULL;
    reg->len = 0;
    reg->cap = 0;
    reg->genre_len = 0;
}

StatusCode reg_add(Registry *reg, const Book *book) {
    if (reg_find(reg, book->bid) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->len >= BOOK_CAPACITY) {
        return ST_RANGE;
    }
    if (reg->len == reg->cap) {
        size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
        Book *grown = (Book *)realloc(reg->books, next * sizeof(Book));
        if (grown == NULL) {
            return ST_RANGE;
        }
        reg->books = grown;
        reg->cap = next;
    }
    reg->books[reg->len] = *book;
    reg->len++;
    reg_tally(reg, book->genre, 1);
    return ST_OK;
}

const Book *reg_find(const Registry *reg, const char *bid) {
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->books[i].bid, bid) == 0) {
            return &reg->books[i];
        }
    }
    return NULL;
}

StatusCode reg_require(const Registry *reg, const char *bid, Book *out) {
    const Book *found = reg_find(reg, bid);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    *out = *found;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Book *book) {
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->books[i].bid, book->bid) == 0) {
            reg_tally(reg, reg->books[i].genre, -1);
            reg->books[i] = *book;
            reg_tally(reg, book->genre, 1);
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *reg, const char *bid, Book *out) {
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->books[i].bid, bid) == 0) {
            *out = reg->books[i];
            reg_tally(reg, reg->books[i].genre, -1);
            for (size_t j = i; j + 1 < reg->len; j++) {
                reg->books[j] = reg->books[j + 1];
            }
            reg->len--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

size_t reg_count(const Registry *reg) {
    return reg->len;
}

const Book *reg_at(const Registry *reg, size_t index) {
    if (index >= reg->len) {
        return NULL;
    }
    return &reg->books[index];
}

int64_t reg_genre_count(const Registry *reg, const char *genre) {
    for (int i = 0; i < reg->genre_len; i++) {
        if (strcmp(reg->genres[i].genre, genre) == 0) {
            return reg->genres[i].count;
        }
    }
    return 0;
}
