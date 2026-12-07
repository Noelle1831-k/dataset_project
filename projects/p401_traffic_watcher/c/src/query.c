#include "app.h"

int valid_filter(const char *value) {
    return strcmp(value, "ANY") == 0 || valid_status(value);
}

int select_segments(const Store *store, const char *wanted,
                    Segment *out[], int capacity) {
    int count = 0;
    for (int i = 0; i < store->count && count < capacity; i += 1) {
        Segment *segment = (Segment *)&store->items[i];
        if (strcmp(wanted, "ANY") == 0
            || strcmp(segment->status, wanted) == 0) {
            out[count] = segment;
            count += 1;
        }
    }
    for (int i = 1; i < count; i += 1) {
        Segment *held = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out[j]->id, held->id) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = held;
    }
    return count;
}

int count_by_status(const Store *store, const char *status) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].status, status) == 0) {
            count += 1;
        }
    }
    return count;
}
