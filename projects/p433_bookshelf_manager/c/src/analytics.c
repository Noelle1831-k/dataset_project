#include "app.h"

static int int_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void analytics_format(Store *store, const char *scope, char *out, int capacity) {
    Book *books[MAX_BOOKS];
    int count = query_collect(store, scope, 0, 10000, books, MAX_BOOKS);
    if (count == 0) {
        snprintf(out, (size_t)capacity, "REPORT %s 0 0 0 0 0 - -", scope);
        return;
    }
    int total_pages = 0;
    int total_rating = 0;
    int high = 0;
    int ratings[MAX_BOOKS];
    for (int index = 0; index < count; index += 1) {
        Book *book = books[index];
        total_pages += book->pages;
        total_rating += book->rating;
        ratings[index] = book->rating;
        if (book->rating >= 80) {
            high += 1;
        }
    }
    qsort(ratings, (size_t)count, sizeof(int), int_compare);
    int median = 0;
    if (count % 2 == 1) {
        median = ratings[count / 2];
    } else {
        int lower = ratings[count / 2 - 1];
        int upper = ratings[count / 2];
        median = (lower + upper) / 2;
    }
    int average = total_rating / count;
    Book *best = ranking_top(books, count);
    snprintf(out, (size_t)capacity,
             "REPORT %s %d %d %d %d %d %s %s",
             scope, count, total_pages, average, median, high,
             best->id, best->title);
}
