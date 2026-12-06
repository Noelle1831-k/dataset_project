#include "app.h"

int score_book(const Book *book) {
    int total = book->rating * 2;
    if (book->year >= 2000) {
        total += (book->year - 2000) * 5;
    }
    if (book->pages >= 300) {
        total += 20;
    } else {
        total += book->pages / 15;
    }
    return total;
}

int book_before(const Book *left, const Book *right) {
    int leftScore = score_book(left);
    int rightScore = score_book(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return strcmp(left->id, right->id) < 0;
}

static int compare_books(const void *left, const void *right) {
    const Book *first = (const Book *)left;
    const Book *second = (const Book *)right;
    if (book_before(first, second)) {
        return -1;
    }
    if (book_before(second, first)) {
        return 1;
    }
    return 0;
}

void rank_books(Book *books, int count) {
    if (count > 1) {
        qsort(books, (size_t)count, sizeof(Book), compare_books);
    }
}

int top_books(const Book *books, int count, int limit, Book *out) {
    int index = 0;
    int bound = limit;
    if (bound > count) {
        bound = count;
    }
    if (bound < 0) {
        bound = 0;
    }
    while (index < count) {
        out[index] = books[index];
        index += 1;
    }
    rank_books(out, count);
    return bound;
}
