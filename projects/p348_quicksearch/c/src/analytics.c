#include "app.h"

static int compare_scores(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return left - right;
}

static void best_author(const Store *state, char *dest) {
    char authors[BOOK_CAP][AUTHOR_MAX + 1];
    int counts[BOOK_CAP];
    int totals[BOOK_CAP];
    int groups = 0;
    for (int i = 0; i < state->book_count; ++i) {
        const Book *book = &state->books[i];
        int found = -1;
        for (int j = 0; j < groups; ++j) {
            if (strcmp(authors[j], book->author) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            found = groups;
            snprintf(authors[found], AUTHOR_MAX + 1, "%s", book->author);
            counts[found] = 0;
            totals[found] = 0;
            groups += 1;
        }
        counts[found] += 1;
        totals[found] += book->score;
    }
    if (groups == 0) {
        snprintf(dest, AUTHOR_MAX + 1, "-");
        return;
    }
    int best = 0;
    for (int i = 1; i < groups; ++i) {
        if (counts[i] > counts[best]) {
            best = i;
        } else if (counts[i] == counts[best] && totals[i] > totals[best]) {
            best = i;
        } else if (counts[i] == counts[best] && totals[i] == totals[best] &&
                   strcmp(authors[i], authors[best]) < 0) {
            best = i;
        }
    }
    snprintf(dest, AUTHOR_MAX + 1, "%s", authors[best]);
}

void format_stats(const Store *state, char *dest) {
    int count = state->book_count;
    int reading = state->reading_count;
    int total = 0;
    int scores[BOOK_CAP];
    for (int i = 0; i < count; ++i) {
        scores[i] = state->books[i].score;
        total += scores[i];
    }
    int mean = count > 0 ? total / count : 0;
    qsort(scores, (size_t)count, sizeof(int), compare_scores);
    int median = count > 0 ? scores[(count - 1) / 2] : 0;
    char author[AUTHOR_MAX + 1];
    best_author(state, author);
    snprintf(dest, 512,
             "STATS books=%d reading=%d total_score=%d mean_score=%d median_score=%d top_author=%s",
             count, reading, total, mean, median, author);
}
