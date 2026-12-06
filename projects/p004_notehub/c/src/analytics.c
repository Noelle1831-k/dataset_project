#include "app.h"

static int score_compare(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    return a->score - b->score;
}

int score_median(const Store *store) {
    Note *values;
    int median;
    if (store->count == 0) {
        return 0;
    }
    values = (Note *)malloc(sizeof(Note) * (size_t)store->count);
    if (values == NULL) {
        return 0;
    }
    store_copy_all(store, values, store->count);
    qsort(values, (size_t)store->count, sizeof(Note), score_compare);
    if (store->count % 2 == 1) {
        median = values[store->count / 2].score;
    } else {
        median = (values[store->count / 2 - 1].score +
                  values[store->count / 2].score) / 2;
    }
    free(values);
    return median;
}

void summarize(const Store *store, char *out, size_t cap) {
    long long total_lines = 0;
    long long total_score = 0;
    int maximum = 0;
    int minimum = 0;
    int average = 0;
    int median;
    int counts[LANGUAGE_COUNT];
    int index = 0;
    int used;
    if (store->count > 0) {
        maximum = store->items[0].score;
        minimum = store->items[0].score;
    }
    while (index < store->count) {
        Note *note = &store->items[index];
        total_lines += note->lines;
        total_score += note->score;
        if (note->score > maximum) {
            maximum = note->score;
        }
        if (note->score < minimum) {
            minimum = note->score;
        }
        index += 1;
    }
    if (store->count > 0) {
        average = (int)(total_score / store->count);
    }
    median = score_median(store);
    used = snprintf(out, cap, "OK STATS %d %lld %d %d %d %d",
                    store->count, total_lines, average, median,
                    maximum, minimum);
    store_language_counts(store, counts);
    used += snprintf(out + used, cap - (size_t)used, "\nLANGS");
    index = 0;
    while (index < LANGUAGE_COUNT) {
        used += snprintf(out + used, cap - (size_t)used, " %d", counts[index]);
        index += 1;
    }
}
