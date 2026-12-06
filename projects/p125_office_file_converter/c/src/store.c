#include "app.h"

Store *store_create(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    return store;
}

void store_destroy(Store *store) {
    free(store);
}

Job *store_find(Store *store, const char *jid) {
    int index = 0;
    while (index < MAX_JOBS) {
        Job *job = &store->jobs[index];
        if (job->used && strcmp(job->id, jid) == 0) {
            return job;
        }
        index += 1;
    }
    return NULL;
}

Job *store_must_get(Store *store, const char *jid, const char **err) {
    Job *job = store_find(store, jid);
    if (job == NULL) {
        *err = "MISSING";
        return NULL;
    }
    return job;
}

void store_put(Store *store, const Job *job) {
    Job *slot = store_find(store, job->id);
    if (slot == NULL) {
        int index = 0;
        while (index < MAX_JOBS) {
            if (!store->jobs[index].used) {
                slot = &store->jobs[index];
                store->count += 1;
                break;
            }
            index += 1;
        }
    }
    if (slot != NULL) {
        *slot = *job;
        slot->used = 1;
    }
}

int store_drop(Store *store, const char *jid) {
    Job *job = store_find(store, jid);
    if (job == NULL) {
        return 0;
    }
    job->used = 0;
    store->count -= 1;
    return 1;
}

bool store_snapshot(Store *store, const char *jid, Job *out) {
    Job *job = store_find(store, jid);
    if (job == NULL) {
        return false;
    }
    *out = *job;
    return true;
}

void store_restore(Store *store, const char *jid, int present, const Job *snap) {
    Job *job = NULL;
    if (!present) {
        store_drop(store, jid);
        return;
    }
    job = store_find(store, jid);
    if (job != NULL) {
        *job = *snap;
        job->used = 1;
        return;
    }
    store_put(store, snap);
}

long long store_total_bytes(const Store *store) {
    long long total = 0;
    int index = 0;
    while (index < MAX_JOBS) {
        const Job *job = &store->jobs[index];
        if (job->used) {
            total += job->bytes;
        }
        index += 1;
    }
    return total;
}

int store_pending(Store *store, Job *out, int cap) {
    int index = 0;
    int count = 0;
    while (index < MAX_JOBS && count < cap) {
        Job *job = &store->jobs[index];
        if (job->used && strcmp(job->status, "PENDING") == 0) {
            out[count] = *job;
            count += 1;
        }
        index += 1;
    }
    return count;
}

int store_done(Store *store, Job *out, int cap) {
    int index = 0;
    int count = 0;
    while (index < MAX_JOBS && count < cap) {
        Job *job = &store->jobs[index];
        if (job->used && strcmp(job->status, "DONE") == 0) {
            out[count] = *job;
            count += 1;
        }
        index += 1;
    }
    return count;
}

int count_where(const Store *store, const char *status) {
    int index = 0;
    int total = 0;
    while (index < MAX_JOBS) {
        const Job *job = &store->jobs[index];
        if (job->used && strcmp(job->status, status) == 0) {
            total += 1;
        }
        index += 1;
    }
    return total;
}
