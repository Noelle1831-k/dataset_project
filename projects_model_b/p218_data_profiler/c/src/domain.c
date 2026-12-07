#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_LIMIT: return "LIMIT";
    case ST_EXISTS: return "EXISTS";
    case ST_NO_HISTORY: return "NO_HISTORY";
    default: return "UNKNOWN_CMD";
    }
}

static bool reserve_values(Dataset *dataset, int needed) {
    if (needed <= dataset->capacity) {
        return true;
    }
    int capacity = dataset->capacity == 0 ? 4 : dataset->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    int64_t *values = (int64_t *)realloc(dataset->values, (size_t)capacity * sizeof(int64_t));
    if (values == NULL) {
        return false;
    }
    dataset->values = values;
    unsigned char *missing = (unsigned char *)realloc(
        dataset->missing, (size_t)capacity * sizeof(unsigned char));
    if (missing == NULL) {
        return false;
    }
    dataset->missing = missing;
    dataset->capacity = capacity;
    return true;
}

Dataset *dom_create(const char *ident, const char *name, const char *group) {
    Dataset *dataset = (Dataset *)calloc(1, sizeof(Dataset));
    if (dataset == NULL) {
        return NULL;
    }
    memcpy(dataset->ident, ident, strlen(ident) + 1);
    memcpy(dataset->name, name, strlen(name) + 1);
    memcpy(dataset->group, group == NULL || group[0] == '\0' ? "default" : group,
        strlen(group == NULL || group[0] == '\0' ? "default" : group) + 1);
    return dataset;
}

Dataset *dom_clone(const Dataset *source) {
    Dataset *copy = dom_create(source->ident, source->name, source->group);
    if (copy == NULL) {
        return NULL;
    }
    if (source->count > 0 && !reserve_values(copy, source->count)) {
        dom_free(copy);
        return NULL;
    }
    if (source->count > 0) {
        memcpy(copy->values, source->values, (size_t)source->count * sizeof(int64_t));
        memcpy(copy->missing, source->missing, (size_t)source->count * sizeof(unsigned char));
    }
    copy->count = source->count;
    return copy;
}

void dom_free(Dataset *dataset) {
    if (dataset == NULL) {
        return;
    }
    free(dataset->values);
    free(dataset->missing);
    free(dataset);
}

StatusCode dom_append(Dataset *dataset, bool missing, int64_t value) {
    if (dataset->count >= P218_MAX_SAMPLES) {
        return ST_LIMIT;
    }
    if (!reserve_values(dataset, dataset->count + 1)) {
        return ST_LIMIT;
    }
    dataset->values[dataset->count] = value;
    dataset->missing[dataset->count] = missing ? 1U : 0U;
    dataset->count += 1;
    return ST_OK;
}

StatusCode dom_replace(Dataset *dataset, int64_t index, bool missing, int64_t value) {
    if (index < 1 || index > (int64_t)dataset->count) {
        return ST_NOT_FOUND;
    }
    size_t slot = (size_t)(index - 1);
    dataset->values[slot] = value;
    dataset->missing[slot] = missing ? 1U : 0U;
    return ST_OK;
}

int dom_present_count(const Dataset *dataset) {
    int present = 0;
    for (int index = 0; index < dataset->count; ++index) {
        if (dataset->missing[index] == 0U) {
            present += 1;
        }
    }
    return present;
}

int dom_present_values(const Dataset *dataset, int64_t *out) {
    int present = 0;
    for (int index = 0; index < dataset->count; ++index) {
        if (dataset->missing[index] == 0U) {
            out[present++] = dataset->values[index];
        }
    }
    return present;
}
