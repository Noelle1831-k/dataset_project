#include "common.h"

static int status_index(const char *status) {
    for (int i = 0; i < 3; ++i) {
        if (strcmp(status, kStatuses[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
    for (int i = 0; i < 3; ++i) {
        registry->status_counts[i] = 0;
    }
}

void reg_free(Registry *registry) {
    for (int i = 0; i < registry->count; ++i) {
        patient_free(registry->items[i]);
        free(registry->items[i]);
    }
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

Patient *reg_get(Registry *registry, const char *pid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i]->pid, pid) == 0) {
            return registry->items[i];
        }
    }
    return NULL;
}

StatusCode reg_require(Registry *registry, const char *pid, Patient **out) {
    Patient *patient = reg_get(registry, pid);
    if (patient == NULL) {
        return ST_NOT_FOUND;
    }
    *out = patient;
    return ST_OK;
}

static StatusCode reg_push(Registry *registry, Patient *patient) {
    if (registry->count >= registry->cap) {
        int next_cap = registry->cap == 0 ? 8 : registry->cap * 2;
        Patient **grown = realloc(registry->items, sizeof(Patient *) * (size_t)next_cap);
        if (grown == NULL) {
            return ST_EMPTY;
        }
        registry->items = grown;
        registry->cap = next_cap;
    }
    registry->items[registry->count] = patient;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_insert(Registry *registry, const Patient *patient) {
    if (reg_get(registry, patient->pid) != NULL) {
        return ST_DUP_ID;
    }
    Patient *copy = malloc(sizeof(Patient));
    if (copy == NULL) {
        return ST_EMPTY;
    }
    *copy = patient_clone(patient);
    StatusCode status = reg_push(registry, copy);
    if (status != ST_OK) {
        patient_free(copy);
        free(copy);
        return status;
    }
    int slot = status_index(copy->status);
    if (slot >= 0) {
        registry->status_counts[slot] += 1;
    }
    return ST_OK;
}

StatusCode reg_restore(Registry *registry, const Patient *snapshot) {
    Patient *existing = reg_get(registry, snapshot->pid);
    if (existing != NULL) {
        patient_free(existing);
        *existing = patient_clone(snapshot);
        return ST_OK;
    }
    Patient *copy = malloc(sizeof(Patient));
    if (copy == NULL) {
        return ST_EMPTY;
    }
    *copy = patient_clone(snapshot);
    StatusCode status = reg_push(registry, copy);
    if (status != ST_OK) {
        patient_free(copy);
        free(copy);
    }
    return status;
}

void reg_remove(Registry *registry, const char *pid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i]->pid, pid) == 0) {
            patient_free(registry->items[i]);
            free(registry->items[i]);
            for (int j = i; j + 1 < registry->count; ++j) {
                registry->items[j] = registry->items[j + 1];
            }
            registry->count -= 1;
            return;
        }
    }
}

void reg_retally(Registry *registry) {
    for (int i = 0; i < 3; ++i) {
        registry->status_counts[i] = 0;
    }
    for (int i = 0; i < registry->count; ++i) {
        int slot = status_index(registry->items[i]->status);
        if (slot >= 0) {
            registry->status_counts[slot] += 1;
        }
    }
}

Patient **reg_scan(Registry *registry, int *count) {
    *count = registry->count;
    if (registry->count == 0) {
        return NULL;
    }
    Patient **rows = malloc(sizeof(Patient *) * (size_t)registry->count);
    if (rows == NULL) {
        *count = 0;
        return NULL;
    }
    for (int i = 0; i < registry->count; ++i) {
        rows[i] = registry->items[i];
    }
    return rows;
}

int64_t reg_count_for(Registry *registry, const char *status) {
    int slot = status_index(status);
    return slot >= 0 ? registry->status_counts[slot] : 0;
}
