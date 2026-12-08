#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->observations = 0;
    registry->revision = 0;
    registry->next_seq = 1;
}

void reg_free(Registry *registry) {
    for (size_t index = 0; index < registry->count; index += 1) {
        dom_free(&registry->datasets[index]);
    }
    registry->count = 0;
}

size_t reg_size(const Registry *registry) {
    return registry->count;
}

bool reg_has(const Registry *registry, const char *ds_id) {
    for (size_t index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->datasets[index].ds_id, ds_id) == 0) {
            return true;
        }
    }
    return false;
}

DomDataset *reg_find(Registry *registry, const char *ds_id) {
    for (size_t index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->datasets[index].ds_id, ds_id) == 0) {
            return &registry->datasets[index];
        }
    }
    return NULL;
}

DomDataset *reg_create(Registry *registry, const char *ds_id, const char *label) {
    if (registry->count >= DOM_MAX_DATASETS) {
        return NULL;
    }
    DomDataset *dataset = &registry->datasets[registry->count];
    dom_init(dataset);
    snprintf(dataset->ds_id, sizeof(dataset->ds_id), "%s", ds_id);
    snprintf(dataset->label, sizeof(dataset->label), "%s", label);
    dataset->created = registry->next_seq;
    registry->next_seq += 1;
    registry->count += 1;
    return dataset;
}

bool reg_add_value(Registry *registry, DomDataset *dataset, int64_t value) {
    if (!dom_push(dataset, value)) {
        return false;
    }
    registry->observations += 1;
    return true;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    snapshot->observations = registry->observations;
    snapshot->revision = registry->revision;
    snapshot->next_seq = registry->next_seq;
    for (size_t index = 0; index < registry->count; index += 1) {
        dom_copy(&snapshot->datasets[index], &registry->datasets[index]);
    }
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    for (size_t index = 0; index < registry->count; index += 1) {
        dom_free(&registry->datasets[index]);
    }
    for (size_t index = 0; index < snapshot->count; index += 1) {
        dom_copy(&registry->datasets[index], &snapshot->datasets[index]);
    }
    registry->count = snapshot->count;
    registry->observations = snapshot->observations;
    registry->revision = snapshot->revision;
    registry->next_seq = snapshot->next_seq;
}

void reg_free_snapshot(Snapshot *snapshot) {
    for (size_t index = 0; index < snapshot->count; index += 1) {
        dom_free(&snapshot->datasets[index]);
    }
    snapshot->count = 0;
}

void reg_mark_mutation(Registry *registry) {
    registry->revision += 1;
}
