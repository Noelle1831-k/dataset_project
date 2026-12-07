#include "app.h"

void store_init(Store *store) {
    store->jobs = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->jobs);
    store->jobs = NULL;
    store->count = 0;
    store->capacity = 0;
}

static int store_reserve(Store *store, int needed) {
    Job *grown;
    int capacity;
    if (needed <= store->capacity) {
        return 1;
    }
    capacity = store->capacity == 0 ? 8 : store->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Job *)realloc(store->jobs, (size_t)capacity * sizeof(Job));
    if (grown == NULL) {
        return 0;
    }
    store->jobs = grown;
    store->capacity = capacity;
    return 1;
}

void store_clone(Store *dst, const Store *src) {
    store_init(dst);
    if (src->count == 0) {
        return;
    }
    dst->jobs = (Job *)malloc((size_t)src->count * sizeof(Job));
    if (dst->jobs == NULL) {
        return;
    }
    memcpy(dst->jobs, src->jobs, (size_t)src->count * sizeof(Job));
    dst->count = src->count;
    dst->capacity = src->count;
}

Job *store_find(Store *store, int job_id) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (store->jobs[mid].id == job_id) {
            return &store->jobs[mid];
        }
        if (store->jobs[mid].id < job_id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return NULL;
}

int store_insert(Store *store, const Job *job) {
    int position = 0;
    int tail;
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    while (position < store->count && store->jobs[position].id < job->id) {
        position += 1;
    }
    tail = store->count - position;
    if (tail > 0) {
        memmove(&store->jobs[position + 1], &store->jobs[position],
                (size_t)tail * sizeof(Job));
    }
    store->jobs[position] = *job;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int job_id) {
    Job *found = store_find(store, job_id);
    int position;
    int tail;
    if (found == NULL) {
        return 0;
    }
    position = (int)(found - store->jobs);
    tail = store->count - position - 1;
    if (tail > 0) {
        memmove(&store->jobs[position], &store->jobs[position + 1],
                (size_t)tail * sizeof(Job));
    }
    store->count -= 1;
    return 1;
}
