#include "common.h"

static void dom_copy_field(char *target, size_t capacity, const char *source) {
    if (capacity == 0) {
        return;
    }
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

bool dom_init_dataset(Dataset *dataset, const char *dataset_id, const char *name) {
    memset(dataset, 0, sizeof(*dataset));
    dom_copy_field(dataset->dataset_id, MAX_ID + 1, dataset_id);
    dom_copy_field(dataset->name, MAX_NAME + 1, name);
    dataset->rows = (Observation *)calloc(MAX_ROWS, sizeof(Observation));
    if (dataset->rows == NULL) {
        return false;
    }
    dataset->count = 0;
    dataset->active = true;
    return true;
}

void dom_free_dataset(Dataset *dataset) {
    free(dataset->rows);
    memset(dataset, 0, sizeof(*dataset));
}

Observation *dom_get(Dataset *dataset, const char *key) {
    for (int i = 0; i < dataset->count; i += 1) {
        if (strcmp(dataset->rows[i].key, key) == 0) {
            return &dataset->rows[i];
        }
    }
    return NULL;
}

bool dom_put(Dataset *dataset, const Observation *observation) {
    if (dataset->count >= MAX_ROWS) {
        return false;
    }
    dataset->rows[dataset->count] = *observation;
    dataset->count += 1;
    return true;
}

bool dom_discard(Dataset *dataset, const char *key, Observation *removed) {
    for (int i = 0; i < dataset->count; i += 1) {
        if (strcmp(dataset->rows[i].key, key) == 0) {
            *removed = dataset->rows[i];
            dataset->count -= 1;
            dataset->rows[i] = dataset->rows[dataset->count];
            return true;
        }
    }
    return false;
}

void dom_build_observation(Observation *observation, const char *key,
                           int64_t value, const char *tag) {
    memset(observation, 0, sizeof(*observation));
    dom_copy_field(observation->key, MAX_ID + 1, key);
    observation->value = value;
    dom_copy_field(observation->tag, MAX_ID + 1, tag);
}

bool dom_is_filter_op(const char *op) {
    return strcmp(op, "LT") == 0 || strcmp(op, "LE") == 0 ||
           strcmp(op, "EQ") == 0 || strcmp(op, "NE") == 0 ||
           strcmp(op, "GE") == 0 || strcmp(op, "GT") == 0;
}

bool dom_alert_for(int64_t value) {
    int64_t magnitude = value < 0 ? -value : value;
    return magnitude >= ALERT_MAGNITUDE;
}
