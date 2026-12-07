#include "app.h"

void search_matches(Store *state, const char *term, MatchList *matches) {
    char needle[TOKEN_LEN];
    ascii_lower(term, needle);
    matches->count = 0;
    for (int i = 0; i < state->book_count; ++i) {
        int relevance = book_relevance(&state->books[i], needle);
        if (relevance > 0) {
            Match *entry = &matches->items[matches->count];
            entry->book = state->books[i];
            entry->relevance = relevance;
            matches->count += 1;
        }
    }
}

void year_range(Store *state, int low, int high, BookList *selected) {
    selected->count = 0;
    for (int i = 0; i < state->book_count; ++i) {
        const Book *book = &state->books[i];
        if (book->year >= low && book->year <= high) {
            selected->items[selected->count] = *book;
            selected->count += 1;
        }
    }
}
