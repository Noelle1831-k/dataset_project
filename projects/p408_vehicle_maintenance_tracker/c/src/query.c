#include "app.h"

static int due_compare(const void *left_ptr, const void *right_ptr) {
    DueRow *left = (DueRow *)left_ptr;
    DueRow *right = (DueRow *)right_ptr;
    if (left->remaining < right->remaining) {
        return -1;
    }
    if (left->remaining > right->remaining) {
        return 1;
    }
    return strcmp(left->vid, right->vid);
}

DueRow *due_list(Store *store, long long window, int *out_count) {
    int capacity = store_count(store);
    if (capacity == 0) {
        *out_count = 0;
        return NULL;
    }
    DueRow *rows = (DueRow *)malloc(sizeof(DueRow) * (size_t)capacity);
    if (rows == NULL) {
        *out_count = 0;
        return NULL;
    }
    int count = 0;
    int i = 0;
    while (i < capacity) {
        Vehicle *vehicle = store_at(store, i);
        long long remaining = vehicle->next_due - vehicle->odometer;
        if (remaining <= window) {
            rows[count].remaining = remaining;
            snprintf(rows[count].vid, sizeof(rows[count].vid), "%s",
                     vehicle->vid);
            rows[count].next_due = vehicle->next_due;
            count++;
        }
        i++;
    }
    qsort(rows, (size_t)count, sizeof(DueRow), due_compare);
    *out_count = count;
    return rows;
}

static int history_compare(const void *left_ptr, const void *right_ptr) {
    Event *left = (Event *)left_ptr;
    Event *right = (Event *)right_ptr;
    if (left->mileage > right->mileage) {
        return -1;
    }
    if (left->mileage < right->mileage) {
        return 1;
    }
    if (left->seq > right->seq) {
        return -1;
    }
    if (left->seq < right->seq) {
        return 1;
    }
    return 0;
}

Event *history_rows(const Vehicle *vehicle, int *out_count) {
    int count = vehicle->event_count;
    if (count == 0) {
        *out_count = 0;
        return NULL;
    }
    Event *rows = (Event *)malloc(sizeof(Event) * (size_t)count);
    if (rows == NULL) {
        *out_count = 0;
        return NULL;
    }
    int i = 0;
    while (i < count) {
        rows[i] = vehicle->events[i];
        i++;
    }
    qsort(rows, (size_t)count, sizeof(Event), history_compare);
    *out_count = count;
    return rows;
}
