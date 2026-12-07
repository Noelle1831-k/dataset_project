#include "common.h"

static const char *check_text(const FieldSet *fields, const char *key,
                              size_t limit, char *output) {
    const Field *field = fld_get_const(fields, key);
    if (field == NULL || !lex_valid_word(field->value, limit)) {
        return "ERR ARG";
    }
    memcpy(output, field->value, strlen(field->value) + 1);
    return NULL;
}

static bool known_register_key(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "title") == 0 ||
           strcmp(key, "author") == 0 || strcmp(key, "year") == 0 ||
           strcmp(key, "shelf") == 0 || strcmp(key, "rating") == 0 ||
           strcmp(key, "note") == 0;
}

const char *dom_build_book(const FieldSet *fields, Book *book) {
    int index;
    NumResult year;
    NumResult rating;
    const Field *note;
    const char *keys[] = {"id", "title", "author", "year", "shelf", "rating"};
    for (index = 0; index < 6; ++index) {
        if (fld_get_const(fields, keys[index]) == NULL) {
            return "ERR ARG";
        }
    }
    for (index = 0; index < fields->count; ++index) {
        if (!known_register_key(fields->items[index].key)) {
            return "ERR ARG";
        }
    }
    if (check_text(fields, "id", BOOK_ID_MAX, book->id) != NULL) return "ERR ARG";
    if (check_text(fields, "title", BOOK_TEXT_MAX, book->title) != NULL) return "ERR ARG";
    if (check_text(fields, "author", BOOK_TEXT_MAX, book->author) != NULL) return "ERR ARG";
    if (check_text(fields, "shelf", BOOK_SHELF_MAX, book->shelf) != NULL) return "ERR ARG";
    note = fld_get_const(fields, "note");
    if (note == NULL) {
        strcpy(book->note, "-");
    } else if (check_text(fields, "note", BOOK_NOTE_MAX, book->note) != NULL) {
        return "ERR ARG";
    }
    year = lex_parse_int(fld_get_const(fields, "year")->value, YEAR_MIN, YEAR_MAX);
    if (year.status != ST_OK) return year.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
    rating = lex_parse_int(fld_get_const(fields, "rating")->value, RATING_MIN, RATING_MAX);
    if (rating.status != ST_OK) return rating.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
    book->year = year.value;
    book->rating = rating.value;
    return NULL;
}

const char *dom_build_update(const Book *book, const FieldSet *fields, Book *changed) {
    int index;
    NumResult number;
    const Field *field;
    *changed = *book;
    for (index = 0; index < fields->count; ++index) {
        const char *key = fields->items[index].key;
        if (strcmp(key, "id") != 0 && strcmp(key, "rating") != 0 &&
            strcmp(key, "shelf") != 0 && strcmp(key, "note") != 0) {
            return "ERR ARG";
        }
    }
    if (fld_get_const(fields, "rating") == NULL &&
        fld_get_const(fields, "shelf") == NULL &&
        fld_get_const(fields, "note") == NULL) {
        return "ERR ARG";
    }
    field = fld_get_const(fields, "rating");
    if (field != NULL) {
        number = lex_parse_int(field->value, RATING_MIN, RATING_MAX);
        if (number.status != ST_OK) return number.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
        changed->rating = number.value;
    }
    field = fld_get_const(fields, "shelf");
    if (field != NULL) {
        if (!lex_valid_word(field->value, BOOK_SHELF_MAX)) return "ERR ARG";
        strcpy(changed->shelf, field->value);
    }
    field = fld_get_const(fields, "note");
    if (field != NULL) {
        if (!lex_valid_word(field->value, BOOK_NOTE_MAX)) return "ERR ARG";
        strcpy(changed->note, field->value);
    }
    return NULL;
}
