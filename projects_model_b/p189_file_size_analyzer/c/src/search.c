#include "common.h"

static Record *sorted_copy(const Record *records, size_t count) {
    if (count == 0) return NULL;
    Record *rows = (Record *)malloc(count * sizeof(Record));
    if (rows == NULL) return NULL;
    memcpy(rows, records, count * sizeof(Record));
    qsort(rows, count, sizeof(Record), dom_compare_records);
    return rows;
}

StatusCode srch_filter(const Record *records, size_t count,
                       const char *category, int64_t low, int64_t high,
                       Record **out, size_t *out_count) {
    *out = NULL;
    *out_count = 0;
    if (count == 0) return ST_OK;
    Record *rows = (Record *)malloc(count * sizeof(Record));
    if (rows == NULL) return ST_INTERNAL;
    size_t found = 0;
    for (size_t i = 0; i < count; ++i) {
        if (strcmp(category, "*") != 0 &&
            strcmp(records[i].category, category) != 0) continue;
        if (records[i].size < low || records[i].size > high) continue;
        rows[found++] = records[i];
    }
    if (found > 1) qsort(rows, found, sizeof(Record), dom_compare_records);
    *out = rows;
    *out_count = found;
    return ST_OK;
}

StatusCode srch_leaderboard(const Record *records, size_t count, int64_t limit,
                            Record **out, size_t *out_count) {
    *out = NULL;
    *out_count = 0;
    if (count == 0) return ST_OK;
    size_t wanted = (size_t)limit;
    if (wanted > count) wanted = count;
    Record *rows = sorted_copy(records, count);
    if (rows == NULL) return ST_INTERNAL;
    *out = rows;
    *out_count = wanted;
    return ST_OK;
}
