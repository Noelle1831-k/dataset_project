#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_has(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

Study *reg_get(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Study *study) {
    if (registry->count >= MAX_STUDIES || reg_has(registry, study->ident)) {
        return false;
    }
    registry->items[registry->count] = *study;
    registry->count++;
    return true;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            registry->items[index] = registry->items[registry->count - 1];
            registry->count--;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return (size_t)registry->count;
}

static int compare_studies(const void *left, const void *right) {
    const Study *a = (const Study *)left;
    const Study *b = (const Study *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

int reg_studies(const Registry *registry, Study *out, int capacity) {
    int count = registry->count < capacity ? registry->count : capacity;
    for (int index = 0; index < count; index++) {
        out[index] = registry->items[index];
    }
    qsort(out, (size_t)count, sizeof(Study), compare_studies);
    return count;
}

void reg_modality_counts(const Registry *registry, int64_t out[4]) {
    for (int index = 0; index < 4; index++) {
        out[index] = 0;
    }
    for (int index = 0; index < registry->count; index++) {
        for (int mod = 0; mod < 4; mod++) {
            if (strcmp(registry->items[index].modality, DOM_MODALITIES[mod]) == 0) {
                out[mod]++;
            }
        }
    }
}
