#include "app.h"

int lower_bound_day(const Record *rows, int count, int target) {
    int low = 0;
    int high = count;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (rows[mid].day < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

int filter_range(Store *store, const char *sym, int start_day, int end_day,
                 Record *out, int max_records) {
    Record ordered[MAX_RECORDS];
    int total = store_sorted(store, ordered, MAX_RECORDS);
    int count = 0;
    int index = lower_bound_day(ordered, total, start_day);
    while (index < total) {
        const Record *rec = &ordered[index];
        if (rec->day > end_day) {
            break;
        }
        if (strcmp(sym, "*") == 0 || strcmp(rec->sym, sym) == 0) {
            if (count >= max_records) {
                break;
            }
            out[count] = *rec;
            count += 1;
        }
        index += 1;
    }
    return count;
}
