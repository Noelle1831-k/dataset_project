#include "app.h"

static void out_line(Response *response, const char *format, ...) {
    char buffer[768];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    response_add(response, buffer);
}

void command_add(Store *store, History *history, const Tokens *tokens,
                 Response *response) {
    if (tokens->count != 6) {
        response->error = "ERR SYNTAX";
        return;
    }
    if (!parse_word(tokens->items[1]) || !parse_word(tokens->items[2]) ||
        !parse_word(tokens->items[4])) {
        response->error = "ERR ARG";
        return;
    }
    long long total = 0;
    long long priority = 0;
    const char *error = parse_int(tokens->items[3], 1, 1000000, &total);
    if (error == NULL) {
        error = parse_int(tokens->items[5], 0, 100, &priority);
    }
    if (error != NULL) {
        response->error = error;
        return;
    }
    const char *id = tokens->items[1];
    if (store_get(store, id) != NULL) {
        response->error = "ERR DUP";
        return;
    }
    Snapshot snapshot = store_snapshot(store);
    Book book;
    book_init(&book, id, tokens->items[2], (int)total, tokens->items[4],
              (int)priority);
    store_add(store, &book);
    book_free(&book);
    history_record(history, snapshot);
    out_line(response, "OK ADD %s", id);
}

void command_log(Store *store, History *history, const Tokens *tokens,
                 Response *response) {
    if (tokens->count != 3) {
        response->error = "ERR SYNTAX";
        return;
    }
    if (!parse_word(tokens->items[1])) {
        response->error = "ERR ARG";
        return;
    }
    Book *book = store_get(store, tokens->items[1]);
    if (book == NULL) {
        response->error = "ERR NOT_FOUND";
        return;
    }
    long long pages = 0;
    const char *error = parse_int(tokens->items[2], 1, 1000000, &pages);
    if (error != NULL) {
        response->error = error;
        return;
    }
    if (book_status(book) == 2) {
        response->error = "ERR STATE";
        return;
    }
    Snapshot snapshot = store_snapshot(store);
    long long updated = (long long)book->pages_read + pages;
    book->pages_read = updated >= book->total ? book->total : (int)updated;
    history_record(history, snapshot);
    out_line(response, "OK LOG %s %d %s", book->id, book->pages_read,
             book_status_name(book));
}

void command_edit(Store *store, History *history, const Tokens *tokens,
                  Response *response) {
    if (tokens->count != 4) {
        response->error = "ERR SYNTAX";
        return;
    }
    if (!parse_word(tokens->items[1])) {
        response->error = "ERR ARG";
        return;
    }
    Book *book = store_get(store, tokens->items[1]);
    if (book == NULL) {
        response->error = "ERR NOT_FOUND";
        return;
    }
    const char *field = parse_field(tokens->items[2]);
    if (field == NULL) {
        response->error = "ERR ARG";
        return;
    }
    const char *text_value = NULL;
    long long number_value = 0;
    const char *error = NULL;
    if (strcmp(field, "TITLE") == 0 || strcmp(field, "GENRE") == 0) {
        if (!parse_word(tokens->items[3])) {
            error = "ERR ARG";
        } else {
            text_value = tokens->items[3];
        }
    } else if (strcmp(field, "TOTAL") == 0) {
        error = parse_int(tokens->items[3], 1, 1000000, &number_value);
    } else {
        error = parse_int(tokens->items[3], 0, 100, &number_value);
    }
    if (error != NULL) {
        response->error = error;
        return;
    }
    Snapshot snapshot = store_snapshot(store);
    char output_value[48];
    if (strcmp(field, "TITLE") == 0) {
        free(book->title);
        book->title = string_duplicate(text_value);
        snprintf(output_value, sizeof(output_value), "%s", text_value);
    } else if (strcmp(field, "GENRE") == 0) {
        free(book->genre);
        book->genre = string_duplicate(text_value);
        snprintf(output_value, sizeof(output_value), "%s", text_value);
    } else if (strcmp(field, "PRIORITY") == 0) {
        book->priority = (int)number_value;
        snprintf(output_value, sizeof(output_value), "%lld", number_value);
    } else {
        book->total = (int)number_value;
        if (book->pages_read > book->total) {
            book->pages_read = book->total;
        }
        snprintf(output_value, sizeof(output_value), "%lld", number_value);
    }
    history_record(history, snapshot);
    out_line(response, "OK EDIT %s %s %s", book->id, field, output_value);
}

void command_delete(Store *store, History *history, const Tokens *tokens,
                    Response *response) {
    if (tokens->count != 2) {
        response->error = "ERR SYNTAX";
        return;
    }
    if (!parse_word(tokens->items[1])) {
        response->error = "ERR ARG";
        return;
    }
    if (store_get(store, tokens->items[1]) == NULL) {
        response->error = "ERR NOT_FOUND";
        return;
    }
    Snapshot snapshot = store_snapshot(store);
    store_remove(store, tokens->items[1]);
    history_record(history, snapshot);
    out_line(response, "OK DEL %s", tokens->items[1]);
}
