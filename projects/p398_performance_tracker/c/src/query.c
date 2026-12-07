#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Athlete *first = (const Athlete *)left;
    const Athlete *second = (const Athlete *)right;
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

int query_list(const Store *store, int metric, int minimum, int filtered,
               Athlete *out, int max_records) {
    int count = 0;
    int index = 0;
    while (index < store->count && count < max_records) {
        const Athlete *athlete = &store->athletes[index];
        if (!filtered || metric_value(athlete, metric) >= minimum) {
            out[count] = *athlete;
            count += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Athlete), compare_id);
    return count;
}

int query_by_name(const Store *store, const char *prefix, Athlete *out,
                  int max_records) {
    int count = 0;
    int index = 0;
    size_t prefix_length = strlen(prefix);
    while (index < store->count && count < max_records) {
        const Athlete *athlete = &store->athletes[index];
        if (strncmp(athlete->name, prefix, prefix_length) == 0) {
            out[count] = *athlete;
            count += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Athlete), compare_id);
    return count;
}

int query_page(const Athlete *records, int count, int offset, int limit,
               Athlete *out, int max_records) {
    if (offset < 0 || offset >= count || limit <= 0) {
        return 0;
    }
    int finish = offset + limit;
    if (finish > count) {
        finish = count;
    }
    int written = 0;
    int index = offset;
    while (index < finish && written < max_records) {
        out[written] = records[index];
        written += 1;
        index += 1;
    }
    return written;
}
