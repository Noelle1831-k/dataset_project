#include "app.h"

typedef struct {
    char genre[41];
    long long score;
} GenreScore;

static int compare_ints(const void *left, const void *right) {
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

static long long median_total(int *values, int count) {
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return ((long long)values[middle - 1] + values[middle]) / 2;
}

static void recommendation(const Store *store, char *best_genre,
                           size_t size, long long *best_score) {
    snprintf(best_genre, size, "NONE");
    *best_score = 0;
    if (store->count == 0) {
        return;
    }
    GenreScore *scores = (GenreScore *)malloc(
        sizeof(GenreScore) * (size_t)store->count
    );
    if (scores == NULL) {
        return;
    }
    int score_count = 0;
    int index = 0;
    while (index < store->count) {
        const Book *book = &store->books[index];
        long long score = (long long)book->pages_read * 2 + book->priority + 10;
        if (book_status(book) == 2) {
            score += 300;
        } else if (book_status(book) == 1) {
            score += 120;
        }
        int found = -1;
        int scan = 0;
        while (scan < score_count) {
            if (strcmp(scores[scan].genre, book->genre) == 0) {
                found = scan;
                break;
            }
            scan += 1;
        }
        if (found >= 0) {
            scores[found].score += score;
        } else {
            snprintf(scores[score_count].genre, sizeof(scores[score_count].genre),
                     "%s", book->genre);
            scores[score_count].score = score;
            score_count += 1;
        }
        index += 1;
    }
    index = 0;
    while (index < score_count) {
        if (scores[index].score > *best_score ||
            (scores[index].score == *best_score &&
             strcmp(scores[index].genre, best_genre) < 0)) {
            snprintf(best_genre, size, "%s", scores[index].genre);
            *best_score = scores[index].score;
        }
        index += 1;
    }
    free(scores);
}

void command_stats(Store *store, History *history, const Tokens *tokens,
                   Response *response) {
    if (tokens->count == 3 && string_equals_ci(tokens->items[1], "GOAL")) {
        long long goal = 0;
        const char *error = parse_int(tokens->items[2], 0, 10000000, &goal);
        if (error != NULL) {
            response->error = error;
            return;
        }
        Snapshot snapshot = store_snapshot(store);
        store->goal = goal;
        history_record(history, snapshot);
    } else if (tokens->count != 1) {
        response->error = "ERR SYNTAX";
        return;
    }
    long long counts[3] = {0, 0, 0};
    long long pages_read = 0;
    long long pages_total = 0;
    int *totals = NULL;
    if (store->count > 0) {
        totals = (int *)malloc(sizeof(int) * (size_t)store->count);
    }
    int index = 0;
    while (index < store->count) {
        Book *book = &store->books[index];
        counts[book_status(book)] += 1;
        pages_read += book->pages_read;
        pages_total += book->total;
        if (totals != NULL) {
            totals[index] = book->total;
        }
        index += 1;
    }
    long long completion = pages_total == 0 ? 0 : (pages_read * 10000) / pages_total;
    long long goal_bps = store->goal == 0 ? 0 : (pages_read * 10000) / store->goal;
    long long count = store->count;
    long long avg_total = count == 0 ? 0 : pages_total / count;
    long long avg_progress = count == 0 ? 0 : pages_read / count;
    long long median = median_total(totals, store->count);
    char best_genre[41];
    long long best_score = 0;
    recommendation(store, best_genre, sizeof(best_genre), &best_score);
    char buffer[512];
    snprintf(buffer, sizeof(buffer),
             "STATS books=%lld unread=%lld reading=%lld read=%lld "
             "pages_read=%lld pages_total=%lld completion_bps=%lld goal=%lld "
             "goal_bps=%lld",
             count, counts[0], counts[1], counts[2], pages_read, pages_total,
             completion, store->goal, goal_bps);
    response_add(response, buffer);
    snprintf(buffer, sizeof(buffer),
             "METRIC avg_total=%lld median_total=%lld avg_progress=%lld",
             avg_total, median, avg_progress);
    response_add(response, buffer);
    snprintf(buffer, sizeof(buffer), "RECOMMEND genre=%s score=%lld",
             best_genre, best_score);
    response_add(response, buffer);
    free(totals);
}
