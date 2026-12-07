#include "common.h"

void lb_init(LineBuffer *buffer) {
    buffer->rows = NULL;
    buffer->count = 0;
    buffer->capacity = 0;
    buffer->ok = true;
    buffer->error = NULL;
}

bool lb_add(LineBuffer *buffer, const char *text) {
    char *copy;
    if (buffer->count == buffer->capacity) {
        size_t capacity = buffer->capacity == 0 ? 8 : buffer->capacity * 2;
        char **grown = (char **)realloc(buffer->rows, capacity * sizeof(char *));
        if (grown == NULL) return false;
        buffer->rows = grown;
        buffer->capacity = capacity;
    }
    copy = (char *)malloc(strlen(text) + 1);
    if (copy == NULL) return false;
    strcpy(copy, text);
    buffer->rows[buffer->count++] = copy;
    return true;
}

bool lb_addf(LineBuffer *buffer, const char *format, ...) {
    char rendered[LINE_CAP];
    va_list args;
    va_start(args, format);
    vsnprintf(rendered, sizeof(rendered), format, args);
    va_end(args);
    return lb_add(buffer, rendered);
}

void lb_free(LineBuffer *buffer) {
    size_t index;
    for (index = 0; index < buffer->count; ++index) {
        free(buffer->rows[index]);
    }
    free(buffer->rows);
    buffer->rows = NULL;
    buffer->count = 0;
    buffer->capacity = 0;
}

static int64_t scaled_average(const int64_t *values, size_t count) {
    size_t index;
    int64_t total = 0;
    if (count == 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total * 100 / (int64_t)count;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

static int64_t scaled_median(int64_t *values, size_t count) {
    size_t middle;
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), compare_i64);
    middle = count / 2;
    if (count % 2 == 1) return values[middle] * 100;
    return (values[middle - 1] + values[middle]) * 100 / 2;
}

static int64_t nearest_rank(int64_t *values, size_t count, int64_t percent) {
    int64_t rank;
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), compare_i64);
    rank = (percent * (int64_t)count + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > (int64_t)count) rank = (int64_t)count;
    return values[(size_t)(rank - 1)] * 100;
}

static int compare_name(const void *left, const void *right) {
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

const char *met_report(Registry *registry, Counters counters, LineBuffer *out) {
    size_t count;
    size_t index;
    Book *books = reg_all(registry, &count);
    int64_t *ratings = count == 0 ? NULL : (int64_t *)malloc(count * sizeof(int64_t));
    const char **names = count == 0 ? NULL : (const char **)malloc(count * sizeof(const char *));
    size_t name_count = 0;
    int64_t low = 0;
    if (count > 0 && (ratings == NULL || names == NULL)) {
        free(books);
        free(ratings);
        free(names);
        return "ERR RANGE";
    }
    for (index = 0; index < count; ++index) {
        size_t earlier;
        bool seen = false;
        ratings[index] = books[index].rating;
        if (books[index].rating < 3) ++low;
        for (earlier = 0; earlier < name_count; ++earlier) {
            if (strcmp(names[earlier], books[index].shelf) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) names[name_count++] = books[index].shelf;
    }
    qsort(names, name_count, sizeof(const char *), compare_name);
    lb_add(out, "REPORT");
    lb_addf(out, "books=%zu", count);
    lb_addf(out, "shelves=%zu", name_count);
    lb_addf(out, "mutations=%" PRId64, counters.mutations);
    lb_addf(out, "history=%" PRId64, counters.history);
    lb_addf(out, "rated=%zu", count);
    lb_addf(out, "avg_rating_x100=%" PRId64, scaled_average(ratings, count));
    lb_addf(out, "median_rating_x100=%" PRId64, scaled_median(ratings, count));
    lb_addf(out, "p90_rating_x100=%" PRId64, nearest_rank(ratings, count, 90));
    lb_addf(out, "low_rated=%" PRId64, low);
    for (index = 0; index < name_count; ++index) {
        size_t book_index;
        size_t members = 0;
        int64_t total = 0;
        for (book_index = 0; book_index < count; ++book_index) {
            if (strcmp(books[book_index].shelf, names[index]) == 0) {
                total += books[book_index].rating;
                ++members;
            }
        }
        lb_addf(out, "SHELF name=%s count=%zu avg_rating_x100=%" PRId64,
                names[index], members, members == 0 ? 0 : total * 100 / (int64_t)members);
    }
    free(books);
    free(ratings);
    free(names);
    return NULL;
}
