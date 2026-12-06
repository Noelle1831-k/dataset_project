#include "app.h"

bool is_better(const Book *left, const Book *right) {
    long long left_progress = book_progress_bps(left);
    long long right_progress = book_progress_bps(right);
    if (left_progress != right_progress) {
        return left_progress > right_progress;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    return strcmp(left->id, right->id) < 0;
}

static int compare_rank(const void *left, const void *right) {
    const Book *a = *(const Book *const *)left;
    const Book *b = *(const Book *const *)right;
    if (is_better(a, b)) {
        return -1;
    }
    if (is_better(b, a)) {
        return 1;
    }
    return 0;
}

void rank_books(Book **books, int count, int limit, Response *response) {
    qsort(books, (size_t)count, sizeof(Book *), compare_rank);
    int position = 1;
    int index = 0;
    while (index < count) {
        if (position > limit) {
            break;
        }
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "RANK %d %s %lld %d", position,
                 books[index]->id, book_progress_bps(books[index]),
                 books[index]->priority);
        response_add(response, buffer);
        position += 1;
        index += 1;
    }
}
