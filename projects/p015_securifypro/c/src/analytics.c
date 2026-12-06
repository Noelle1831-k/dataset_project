#include "app.h"

void source_counts_init(SourceCounts *counts) {
    counts->items = NULL;
    counts->size = 0;
    counts->capacity = 0;
}

void source_counts_free(SourceCounts *counts) {
    free(counts->items);
    source_counts_init(counts);
}

static bool ensure_counts_capacity(SourceCounts *counts) {
    SourceCount *grown = NULL;
    int next = 0;
    if (counts->size < counts->capacity) {
        return true;
    }
    next = counts->capacity == 0 ? 8 : counts->capacity * 2;
    grown = (SourceCount *)realloc(counts->items, (size_t)next * sizeof(SourceCount));
    if (grown == NULL) {
        return false;
    }
    counts->items = grown;
    counts->capacity = next;
    return true;
}

int source_count_get(const SourceCounts *counts, const char *source) {
    int index = 0;
    while (index < counts->size) {
        if (strcmp(counts->items[index].source, source) == 0) {
            return counts->items[index].count;
        }
        index += 1;
    }
    return 0;
}

void source_occurrences(const Record *records, int count, SourceCounts *counts) {
    int index = 0;
    while (index < count) {
        int found = 0;
        while (found < counts->size) {
            if (strcmp(counts->items[found].source, records[index].source) == 0) {
                counts->items[found].count += 1;
                break;
            }
            found += 1;
        }
        if (found == counts->size && ensure_counts_capacity(counts)) {
            copy_text(counts->items[counts->size].source,
                      sizeof(counts->items[counts->size].source), records[index].source);
            counts->items[counts->size].count = 1;
            counts->size += 1;
        }
        index += 1;
    }
}

static int compare_int_asc(const void *left, const void *right) {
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

int median_severity(const int *values, int count) {
    int *copy = NULL;
    int middle = 0;
    int result = 0;
    if (count <= 0) {
        return 0;
    }
    copy = (int *)malloc((size_t)count * sizeof(int));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, (size_t)count * sizeof(int));
    qsort(copy, (size_t)count, sizeof(int), compare_int_asc);
    middle = count / 2;
    if (count % 2 == 1) {
        result = copy[middle];
    } else {
        result = (copy[middle - 1] + copy[middle]) / 2;
    }
    free(copy);
    return result;
}

Stats build_stats(const Record *records, int count, int undo_depth) {
    Stats stats;
    int *severities = NULL;
    int index = 0;
    memset(&stats, 0, sizeof(stats));
    stats.undo = undo_depth;
    if (count > 0) {
        severities = (int *)malloc((size_t)count * sizeof(int));
    }
    while (index < count) {
        int severity = records[index].severity;
        int category = 0;
        stats.total += severity;
        if (severities != NULL) {
            severities[index] = severity;
        }
        while (category < CATEGORY_COUNT) {
            if (strcmp(records[index].category, CATEGORY_NAMES[category]) == 0) {
                stats.categories[category] += 1;
                break;
            }
            category += 1;
        }
        if (index == 0 || severity > stats.maximum) {
            stats.maximum = severity;
        }
        if (index == 0 || severity < stats.minimum) {
            stats.minimum = severity;
        }
        index += 1;
    }
    stats.count = count;
    if (count > 0) {
        stats.mean = stats.total * 100 / count;
    }
    if (severities != NULL) {
        stats.median = median_severity(severities, count);
    }
    free(severities);
    return stats;
}
