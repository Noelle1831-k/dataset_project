#include "app.h"

int aggregate_rows(Store *store, const char *region, RepRow *rows, int max_rows) {
    int count = 0;
    for (int i = 0; i < store->size; i += 1) {
        Record *rec = &store->items[i];
        if (region != NULL && strcmp(rec->region, region) != 0) {
            continue;
        }
        int found = -1;
        for (int j = 0; j < count; j += 1) {
            if (strcmp(rows[j].rep, rec->rep) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            if (count >= max_rows) {
                continue;
            }
            snprintf(rows[count].rep, NAME_LEN, "%s", rec->rep);
            rows[count].total = (long long)rec->amount;
            rows[count].units = (long long)rec->units;
            rows[count].count = 1;
            count += 1;
        } else {
            rows[found].total += (long long)rec->amount;
            rows[found].units += (long long)rec->units;
            rows[found].count += 1;
        }
    }
    return count;
}

int compare_rows(const void *left, const void *right) {
    const RepRow *a = (const RepRow *)left;
    const RepRow *b = (const RepRow *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->units != b->units) {
        return a->units > b->units ? -1 : 1;
    }
    return strcmp(a->rep, b->rep);
}

void cmd_rank(Store *store, int argc, char *argv[]) {
    need_range(argc, 2, 3);
    int k = parse_limit(argv[1]);
    const char *region = NULL;
    if (argc == 3) {
        region = parse_region(argv[2]);
    }
    RepRow rows[MAX_RECORDS];
    int count = aggregate_rows(store, region, rows, MAX_RECORDS);
    qsort(rows, (size_t)count, sizeof(RepRow), compare_rows);
    if (k < count) {
        count = k;
    }
    printf("RANK %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("POS %d %s %lld %lld\n", i + 1, rows[i].rep, rows[i].total, rows[i].units);
    }
}
