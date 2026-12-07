#include "common.h"

void reg_init(Registry *registry) { registry->count = 0; }

int reg_add(Registry *registry, const Record *record) {
    if (reg_find(registry, record->id) != NULL || registry->count >= MAX_RECORDS) return 0;
    registry->items[registry->count++] = *record;
    return 1;
}

Record *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

int reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            registry->items[index] = registry->items[registry->count - 1];
            registry->count--;
            return 1;
        }
    }
    return 0;
}

static int record_id_cmp(const void *left, const void *right) {
    return strcmp(((const Record *)left)->id, ((const Record *)right)->id);
}

int reg_sorted(const Registry *registry, Record *output) {
    for (int index = 0; index < registry->count; index++) output[index] = registry->items[index];
    qsort(output, (size_t)registry->count, sizeof(Record), record_id_cmp);
    return registry->count;
}

int64_t reg_status_count(const Registry *registry, const char *status) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].status, status) == 0) total++;
    }
    return total;
}

Snapshot reg_snapshot(const Registry *registry) {
    Snapshot snapshot;
    snapshot.count = registry->count;
    snapshot.items = NULL;
    if (snapshot.count > 0) {
        snapshot.items = (Record *)malloc(sizeof(Record) * (size_t)snapshot.count);
        if (snapshot.items != NULL) memcpy(snapshot.items, registry->items, sizeof(Record) * (size_t)snapshot.count);
        else snapshot.count = 0;
    }
    return snapshot;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    if (snapshot->count > 0) memcpy(registry->items, snapshot->items, sizeof(Record) * (size_t)snapshot->count);
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}
