#include "common.h"

void dom_init(DomDataset *dataset) {
    dataset->ds_id[0] = '\0';
    dataset->label[0] = '\0';
    dataset->values = NULL;
    dataset->count = 0;
    dataset->capacity = 0;
    dataset->created = 0;
}

void dom_free(DomDataset *dataset) {
    free(dataset->values);
    dataset->values = NULL;
    dataset->count = 0;
    dataset->capacity = 0;
}

void dom_copy(DomDataset *dst, const DomDataset *src) {
    memcpy(dst->ds_id, src->ds_id, sizeof(dst->ds_id));
    memcpy(dst->label, src->label, sizeof(dst->label));
    dst->created = src->created;
    dst->count = src->count;
    dst->capacity = src->count;
    dst->values = NULL;
    if (src->count > 0) {
        dst->values = (int64_t *)malloc(src->count * sizeof(int64_t));
        if (dst->values == NULL) {
            dst->count = 0;
            dst->capacity = 0;
            return;
        }
        memcpy(dst->values, src->values, src->count * sizeof(int64_t));
    }
}

bool dom_push(DomDataset *dataset, int64_t value) {
    if (dataset->count >= DOM_MAX_OBSERVATIONS) {
        return false;
    }
    if (dataset->count == dataset->capacity) {
        size_t next = dataset->capacity == 0 ? 4 : dataset->capacity * 2;
        int64_t *grown = (int64_t *)realloc(dataset->values, next * sizeof(int64_t));
        if (grown == NULL) {
            return false;
        }
        dataset->values = grown;
        dataset->capacity = next;
    }
    dataset->values[dataset->count] = value;
    dataset->count += 1;
    return true;
}

size_t dom_distinct(const DomDataset *dataset) {
    size_t distinct = 0;
    for (size_t index = 0; index < dataset->count; index += 1) {
        bool seen = false;
        for (size_t prior = 0; prior < index; prior += 1) {
            if (dataset->values[prior] == dataset->values[index]) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            distinct += 1;
        }
    }
    return distinct;
}

int64_t dom_trunc_div(int64_t num, int64_t den) {
    if (den <= 0) {
        return 0;
    }
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}
