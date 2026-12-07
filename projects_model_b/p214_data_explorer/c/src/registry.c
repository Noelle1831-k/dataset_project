#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

bool reg_create(Registry *registry, const char *dataset_id, const char *name) {
    if (reg_get(registry, dataset_id) != NULL || registry->count >= MAX_DATASETS) {
        return false;
    }
    for (int i = 0; i < MAX_DATASETS; i += 1) {
        if (!registry->datasets[i].active) {
            if (!dom_init_dataset(&registry->datasets[i], dataset_id, name)) {
                return false;
            }
            registry->count += 1;
            registry->created_total += 1;
            return true;
        }
    }
    return false;
}

Dataset *reg_get(Registry *registry, const char *dataset_id) {
    for (int i = 0; i < MAX_DATASETS; i += 1) {
        Dataset *dataset = &registry->datasets[i];
        if (dataset->active && strcmp(dataset->dataset_id, dataset_id) == 0) {
            return dataset;
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *dataset_id) {
    Dataset *dataset = reg_get(registry, dataset_id);
    if (dataset == NULL) {
        return false;
    }
    dom_free_dataset(dataset);
    registry->count -= 1;
    registry->removed_total += 1;
    return true;
}

int reg_dataset_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_observation_count(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < MAX_DATASETS; i += 1) {
        if (registry->datasets[i].active) {
            total += registry->datasets[i].count;
        }
    }
    return total;
}

void reg_destroy(Registry *registry) {
    for (int i = 0; i < MAX_DATASETS; i += 1) {
        if (registry->datasets[i].active) {
            dom_free_dataset(&registry->datasets[i]);
        }
    }
    memset(registry, 0, sizeof(*registry));
}
