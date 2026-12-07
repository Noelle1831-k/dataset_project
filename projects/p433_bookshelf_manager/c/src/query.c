#include "app.h"

int query_collect(Store *store, const char *scope, int min_rating, int max_pages,
                  Book **out, int capacity) {
    int total = 0;
    for (int index = 0; index < store->book_count; index += 1) {
        Book *book = &store->books[index];
        if (!book->active) {
            continue;
        }
        if (strcmp(scope, "*") != 0 && strcmp(book->shelf, scope) != 0) {
            continue;
        }
        if (book->rating < min_rating || book->pages > max_pages) {
            continue;
        }
        if (total < capacity) {
            out[total] = book;
            total += 1;
        }
    }
    ranking_sort(out, total);
    return total;
}

void query_print(Book **books, int count) {
    printf("RESULT %d\n", count);
    for (int index = 0; index < count; index += 1) {
        Book *book = books[index];
        printf("BOOK %s %s %d %d %s\n", book->id, book->shelf,
               book->rating, book->pages, book->title);
    }
}
