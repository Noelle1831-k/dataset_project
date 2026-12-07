#include "app.h"

void make_book(Book *book, int id, int year, int score, const char *title,
               const char *author, const char *summary) {
    book->id = id;
    book->year = year;
    book->score = score;
    snprintf(book->title, sizeof(book->title), "%s", title);
    snprintf(book->author, sizeof(book->author), "%s", author);
    snprintf(book->summary, sizeof(book->summary), "%s", summary);
}

int find_index(const Store *state, int book_id) {
    for (int i = 0; i < state->book_count; ++i) {
        if (state->books[i].id == book_id) {
            return i;
        }
    }
    return -1;
}

Book *find_book(Store *state, int book_id) {
    int index = find_index(state, book_id);
    if (index < 0) {
        return NULL;
    }
    return &state->books[index];
}

bool add_book(Store *state, const Book *book) {
    if (state->book_count >= BOOK_CAP) {
        return false;
    }
    state->books[state->book_count] = *book;
    state->book_count += 1;
    return true;
}

Book remove_index(Store *state, int index) {
    Book removed = state->books[index];
    for (int i = index; i + 1 < state->book_count; ++i) {
        state->books[i] = state->books[i + 1];
    }
    state->book_count -= 1;
    return removed;
}

bool is_reading(const Store *state, int book_id) {
    for (int i = 0; i < state->reading_count; ++i) {
        if (state->reading[i] == book_id) {
            return true;
        }
    }
    return false;
}

bool add_reading(Store *state, int book_id) {
    if (is_reading(state, book_id)) {
        return false;
    }
    if (state->reading_count >= BOOK_CAP) {
        return false;
    }
    state->reading[state->reading_count] = book_id;
    state->reading_count += 1;
    return true;
}

bool remove_reading(Store *state, int book_id) {
    for (int i = 0; i < state->reading_count; ++i) {
        if (state->reading[i] == book_id) {
            for (int j = i; j + 1 < state->reading_count; ++j) {
                state->reading[j] = state->reading[j + 1];
            }
            state->reading_count -= 1;
            return true;
        }
    }
    return false;
}
