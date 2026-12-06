#include "app.h"

static int compare_logs(const void *left_raw, const void *right_raw) {
    const Log *left = (const Log *)left_raw;
    const Log *right = (const Log *)right_raw;
    if (left->day != right->day) {
        return right->day - left->day;
    }
    int by_id = strcmp(left->eid, right->eid);
    if (by_id != 0) {
        return by_id;
    }
    if (left->minutes < right->minutes) {
        return -1;
    }
    if (left->minutes > right->minutes) {
        return 1;
    }
    return 0;
}

const char *query_category_of(Store *store, const char *eid) {
    Exercise *exercise = store_find_exercise(store, eid);
    if (exercise == NULL) {
        return "";
    }
    return exercise->category;
}

int query_list(Store *store, const char *uid, const char *category, Log *out, int capacity, int *total) {
    int count = 0;
    *total = 0;
    int index = 0;
    while (index < store->log_count) {
        Log *log = &store->logs[index];
        if (strcmp(log->uid, uid) == 0) {
            const char *actual = query_category_of(store, log->eid);
            if (strcmp(category, "all") == 0 || strcmp(category, actual) == 0) {
                if (count < capacity) {
                    out[count] = *log;
                    count += 1;
                }
                *total += log->minutes;
            }
        }
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Log), compare_logs);
    return count;
}

int query_collect_for_user(Store *store, const char *uid, Log *out, int capacity) {
    int count = 0;
    int index = 0;
    while (index < store->log_count) {
        if (strcmp(store->logs[index].uid, uid) == 0) {
            if (count < capacity) {
                out[count] = store->logs[index];
                count += 1;
            }
        }
        index += 1;
    }
    return count;
}
