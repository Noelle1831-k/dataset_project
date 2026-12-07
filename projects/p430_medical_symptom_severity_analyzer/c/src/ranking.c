#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->severity != b->severity) {
        return a->severity > b->severity ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration > b->duration ? -1 : 1;
    }
    if (a->day != b->day) {
        return a->day < b->day ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

static int rank_all(Store *store, const char *sym, Record *out, int max_records) {
    int count = store_matching(store, sym, out, max_records);
    qsort(out, (size_t)count, sizeof(Record), compare_rank);
    return count;
}

int rank_records(Store *store, int limit, const char *sym, Record *out,
                 int max_records) {
    Record rows[MAX_RECORDS];
    int total = rank_all(store, sym, rows, MAX_RECORDS);
    int target = limit < total ? limit : total;
    if (target > max_records) {
        target = max_records;
    }
    int index = 0;
    while (index < target) {
        out[index] = rows[index];
        index += 1;
    }
    return target;
}
