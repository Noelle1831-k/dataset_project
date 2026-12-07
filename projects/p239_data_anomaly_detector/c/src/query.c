#include "app.h"

int compare_pairs(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->value != b->value) {
        return a->value < b->value ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void sort_pairs(Record *pairs, int count) {
    if (count > 1) {
        qsort(pairs, (size_t)count, sizeof(Record), compare_pairs);
    }
}

int in_range(const Record *pair, int low, int high) {
    return pair->value >= low && pair->value <= high;
}

int bounds_valid(int low, int high) {
    if (low > high) {
        return 0;
    }
    if (low < VALUE_MIN || high > VALUE_MAX) {
        return 0;
    }
    return 1;
}

int scan_records(const Dataset *ds, int low, int high, Record *out) {
    int found = 0;
    int index = 0;
    while (index < ds->count) {
        Record record;
        memset(&record, 0, sizeof(record));
        memcpy(record.id, ds->ids[index], ID_BUF);
        record.value = ds->values[index];
        if (in_range(&record, low, high)) {
            out[found] = record;
            found += 1;
        }
        index += 1;
    }
    sort_pairs(out, found);
    return found;
}
