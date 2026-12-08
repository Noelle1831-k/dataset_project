#include "common.h"

static bool reg_ensure(Registry *registry) {
    if (registry->count < registry->capacity) {
        return true;
    }
    size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    Job *grown = realloc(registry->jobs, next * sizeof(Job));
    if (grown == NULL) {
        return false;
    }
    registry->jobs = grown;
    registry->capacity = next;
    return true;
}

static int reg_id_compare(const void *left, const void *right) {
    const Job *a = (const Job *)left;
    const Job *b = (const Job *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->jobs = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->jobs);
    registry->jobs = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_add(Registry *registry, const Job *job) {
    if (reg_has(registry, job->id) || !reg_ensure(registry)) {
        return false;
    }
    registry->jobs[registry->count++] = *job;
    return true;
}

Job *reg_get(Registry *registry, const char *job_id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->jobs[index].id, job_id) == 0) {
            return &registry->jobs[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *registry, const char *job_id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->jobs[index].id, job_id) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, const char *job_id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->jobs[index].id, job_id) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->jobs[index], &registry->jobs[index + 1],
                        (registry->count - index - 1) * sizeof(Job));
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_put(Registry *registry, const Job *job) {
    Job *existing = reg_get(registry, job->id);
    if (existing != NULL) {
        *existing = *job;
    } else if (reg_ensure(registry)) {
        registry->jobs[registry->count++] = *job;
    }
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Job *reg_values(const Registry *registry, size_t *out_count) {
    *out_count = registry->count;
    if (registry->count == 0) {
        return NULL;
    }
    Job *copy = malloc(registry->count * sizeof(Job));
    if (copy == NULL) {
        *out_count = 0;
        return NULL;
    }
    memcpy(copy, registry->jobs, registry->count * sizeof(Job));
    qsort(copy, registry->count, sizeof(Job), reg_id_compare);
    return copy;
}

Snapshot reg_snapshot(const Registry *registry, const char *job_id) {
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->jobs[index].id, job_id) == 0) {
            snapshot.exists = true;
            snapshot.job = registry->jobs[index];
            break;
        }
    }
    return snapshot;
}

void reg_restore(Registry *registry, const char *job_id, const Snapshot *snapshot) {
    if (!snapshot->exists) {
        reg_remove(registry, job_id);
    } else {
        reg_put(registry, &snapshot->job);
    }
}

void reg_totals(const Registry *registry, int64_t *total, int64_t *translated) {
    *total = 0;
    *translated = 0;
    for (size_t index = 0; index < registry->count; index++) {
        *total += registry->jobs[index].total;
        *translated += registry->jobs[index].translated;
    }
}

void reg_status_counts(const Registry *registry, int64_t counts[6]) {
    for (int index = 0; index < 6; index++) {
        counts[index] = 0;
    }
    for (size_t index = 0; index < registry->count; index++) {
        int status = dom_status_index(registry->jobs[index].status);
        if (status >= 0) {
            counts[status]++;
        }
    }
}
