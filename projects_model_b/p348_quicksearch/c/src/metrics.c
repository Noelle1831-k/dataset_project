#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void met_evaluate(const Book *books, int count, Stats *stats) {
    memset(stats, 0, sizeof(*stats));
    stats->count = count;
    if (count == 0) {
        return;
    }
    int64_t total = 0;
    int64_t maximum = books[0].rating;
    int64_t minimum = books[0].rating;
    int64_t years[REG_MAX_BOOKS];
    int64_t words[REG_MAX_BOOKS];
    for (int index = 0; index < count; index += 1) {
        total += books[index].rating;
        if (books[index].rating > maximum) {
            maximum = books[index].rating;
        }
        if (books[index].rating < minimum) {
            minimum = books[index].rating;
        }
        years[index] = books[index].year;
        words[index] = books[index].words;
    }
    stats->mean_rating = total / stats->count;
    qsort(years, (size_t)count, sizeof(int64_t), compare_i64);
    qsort(words, (size_t)count, sizeof(int64_t), compare_i64);
    stats->median_year = years[(count - 1) / 2];
    int64_t rank = (90 * (int64_t)count + 99) / 100;
    int64_t p90_index = rank - 1;
    if (p90_index < 0) {
        p90_index = 0;
    }
    stats->p90_words = words[p90_index];
    stats->spread = maximum - minimum;
}

void met_render_book(char *buffer, size_t capacity, const Book *book,
                     int64_t score) {
    snprintf(buffer, capacity, "RESULT %" PRId64 " %" PRId64 " %s %s %" PRId64
             " %s %" PRId64 " %" PRId64,
             book->id, score, book->title, book->author, book->year,
             book->genre, book->words, book->rating);
}

void met_render_stats(char *buffer, size_t capacity, const Stats *stats) {
    snprintf(buffer, capacity,
             "STATS count=%" PRId64 " mean_rating=%" PRId64
             " median_year=%" PRId64 " p90_words=%" PRId64
             " spread=%" PRId64,
             stats->count, stats->mean_rating, stats->median_year,
             stats->p90_words, stats->spread);
}

void met_render_header(char *buffer, size_t capacity, const char *kind,
                       int64_t count) {
    snprintf(buffer, capacity, "%s %" PRId64, kind, count);
}
