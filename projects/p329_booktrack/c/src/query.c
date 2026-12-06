#include "app.h"

static int compare_ids(const void *left, const void *right) {
    const Book *a = *(const Book *const *)left;
    const Book *b = *(const Book *const *)right;
    return strcmp(a->id, b->id);
}

static Book **select_books(const Store *store, const char *status,
                           const char *genre, int *selected_count) {
    Book **selected = NULL;
    if (store->count > 0) {
        selected = (Book **)malloc(sizeof(Book *) * (size_t)store->count);
    }
    int count = 0;
    int index = 0;
    while (index < store->count && selected != NULL) {
        Book *book = &store->books[index];
        if (strcmp(status, "all") == 0 ||
            strcmp(book_status_name(book), status) == 0) {
            if (genre == NULL || strcmp(book->genre, genre) == 0) {
                selected[count] = book;
                count += 1;
            }
        }
        index += 1;
    }
    *selected_count = count;
    return selected;
}

static void format_book(Book *book, char *buffer, size_t size) {
    snprintf(buffer, size, "BOOK %s %s %s %d %d %d %s", book->id,
             book->title, book->genre, book->pages_read, book->total,
             book->priority, book_status_name(book));
}

void command_list(const Store *store, const Tokens *tokens,
                  Response *response) {
    const char *status = "all";
    const char *genre = NULL;
    long long top = 0;
    if (tokens->count >= 2) {
        const char *mode = tokens->items[1];
        if (string_equals_ci(mode, "STATUS") && tokens->count == 3) {
            status = parse_status(tokens->items[2]);
            if (status == NULL) {
                response->error = "ERR ARG";
                return;
            }
        } else if (string_equals_ci(mode, "GENRE") && tokens->count == 3) {
            if (!parse_word(tokens->items[2])) {
                response->error = "ERR ARG";
                return;
            }
            genre = tokens->items[2];
        } else if (string_equals_ci(mode, "TOP") && tokens->count == 3) {
            const char *error = parse_int(tokens->items[2], 1, 1000, &top);
            if (error != NULL) {
                response->error = error;
                return;
            }
        } else {
            response->error = "ERR SYNTAX";
            return;
        }
    }
    int count = 0;
    Book **books = select_books(store, status, genre, &count);
    if (books == NULL && store->count > 0) {
        response->error = "ERR SYNTAX";
        return;
    }
    if (top > 0) {
        rank_books(books, count, (int)top, response);
    } else {
        qsort(books, (size_t)count, sizeof(Book *), compare_ids);
        int index = 0;
        while (index < count) {
            char buffer[768];
            format_book(books[index], buffer, sizeof(buffer));
            response_add(response, buffer);
            index += 1;
        }
    }
    free(books);
}
