#include "app.h"

static int book_before(const Book *left, const Book *right) {
    if (left->rating != right->rating) {
        return left->rating > right->rating ? -1 : 1;
    }
    int title_order = strcmp(left->title, right->title);
    if (title_order != 0) {
        return title_order;
    }
    return strcmp(left->id, right->id);
}

static int pointer_compare(const void *left, const void *right) {
    const Book *a = *(Book *const *)left;
    const Book *b = *(Book *const *)right;
    return book_before(a, b);
}

void ranking_sort(Book **books, int count) {
    qsort(books, (size_t)count, sizeof(Book *), pointer_compare);
}

Book *ranking_top(Book **books, int count) {
    if (count <= 0) {
        return NULL;
    }
    Book *best = books[0];
    int index = 1;
    while (index < count) {
        if (book_before(books[index], best) < 0) {
            best = books[index];
        }
        index += 1;
    }
    return best;
}
