#include "app.h"

static bool validate_book_args(const TokenList *tokens, Book *book,
                               const char **error) {
    if (tokens->count != 7) {
        *error = "ERR ARGS";
        return false;
    }
    int book_id = 0;
    int year = 0;
    int score = 0;
    if (!parse_integer(tokens->values[1], &book_id) ||
        !parse_integer(tokens->values[2], &year) ||
        !parse_integer(tokens->values[3], &score)) {
        *error = "ERR INT";
        return false;
    }
    if (book_id < 1 || book_id > 999999 || year < 0 || year > 2100 ||
        score < 0 || score > 10000) {
        *error = "ERR RANGE";
        return false;
    }
    char title[TITLE_MAX + 1];
    char author[AUTHOR_MAX + 1];
    char summary[SUMMARY_MAX + 1];
    if (!text_field(tokens->values[4], TITLE_MAX, title) ||
        !text_field(tokens->values[5], AUTHOR_MAX, author) ||
        !text_field(tokens->values[6], SUMMARY_MAX, summary)) {
        *error = "ERR FIELD";
        return false;
    }
    make_book(book, book_id, year, score, title, author, summary);
    return true;
}

void add_book_command(Store *state, const TokenList *tokens, char **out,
                      int *out_count) {
    Book book;
    const char *error = NULL;
    if (!validate_book_args(tokens, &book, &error)) {
        out[(*out_count)++] = (char *)error;
        return;
    }
    if (find_book(state, book.id) != NULL) {
        out[(*out_count)++] = "ERR EXISTS";
        return;
    }
    if (!add_book(state, &book)) {
        out[(*out_count)++] = "ERR CAPACITY";
        return;
    }
    record_simple(state, "ADD", book.id);
    char *line = malloc(32);
    if (line != NULL) {
        snprintf(line, 32, "OK ADD %d", book.id);
    }
    out[(*out_count)++] = line;
}

void update_book_command(Store *state, const TokenList *tokens, char **out,
                         int *out_count) {
    Book book;
    const char *error = NULL;
    if (!validate_book_args(tokens, &book, &error)) {
        out[(*out_count)++] = (char *)error;
        return;
    }
    int index = find_index(state, book.id);
    if (index < 0) {
        out[(*out_count)++] = "ERR NOT_FOUND";
        return;
    }
    Book old_book = state->books[index];
    state->books[index] = book;
    record_book(state, "UPDATE", &old_book, false);
    char *line = malloc(32);
    if (line != NULL) {
        snprintf(line, 32, "OK UPDATE %d", book.id);
    }
    out[(*out_count)++] = line;
}

void delete_book_command(Store *state, const TokenList *tokens, char **out,
                         int *out_count) {
    if (tokens->count != 2) {
        out[(*out_count)++] = "ERR ARGS";
        return;
    }
    int book_id = 0;
    if (!parse_integer(tokens->values[1], &book_id)) {
        out[(*out_count)++] = "ERR INT";
        return;
    }
    if (book_id < 1 || book_id > 999999) {
        out[(*out_count)++] = "ERR RANGE";
        return;
    }
    int index = find_index(state, book_id);
    if (index < 0) {
        out[(*out_count)++] = "ERR NOT_FOUND";
        return;
    }
    Book old_book = state->books[index];
    bool was_read = is_reading(state, book_id);
    remove_index(state, index);
    if (was_read) {
        remove_reading(state, book_id);
    }
    record_book(state, "DEL", &old_book, was_read);
    char *line = malloc(32);
    if (line != NULL) {
        snprintf(line, 32, "OK DEL %d", book_id);
    }
    out[(*out_count)++] = line;
}

void read_book_command(Store *state, const TokenList *tokens, char **out,
                       int *out_count) {
    if (tokens->count != 2) {
        out[(*out_count)++] = "ERR ARGS";
        return;
    }
    int book_id = 0;
    if (!parse_integer(tokens->values[1], &book_id)) {
        out[(*out_count)++] = "ERR INT";
        return;
    }
    if (find_book(state, book_id) == NULL) {
        out[(*out_count)++] = "ERR NOT_FOUND";
        return;
    }
    if (is_reading(state, book_id)) {
        out[(*out_count)++] = "ERR DUP_READ";
        return;
    }
    add_reading(state, book_id);
    record_simple(state, "READ", book_id);
    char *line = malloc(32);
    if (line != NULL) {
        snprintf(line, 32, "OK READ %d", book_id);
    }
    out[(*out_count)++] = line;
}

void drop_book_command(Store *state, const TokenList *tokens, char **out,
                       int *out_count) {
    if (tokens->count != 2) {
        out[(*out_count)++] = "ERR ARGS";
        return;
    }
    int book_id = 0;
    if (!parse_integer(tokens->values[1], &book_id)) {
        out[(*out_count)++] = "ERR INT";
        return;
    }
    if (!remove_reading(state, book_id)) {
        out[(*out_count)++] = "ERR NOT_READ";
        return;
    }
    record_simple(state, "DROP", book_id);
    char *line = malloc(32);
    if (line != NULL) {
        snprintf(line, 32, "OK DROP %d", book_id);
    }
    out[(*out_count)++] = line;
}
