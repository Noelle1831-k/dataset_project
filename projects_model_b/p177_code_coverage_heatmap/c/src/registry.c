#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    memset(registry->records, 0, sizeof(registry->records));
}

int reg_find_index(const Registry *registry, const char *file_id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->records[index].file_id, file_id) == 0) {
            return index;
        }
    }
    return -1;
}

const FileRecord *reg_get(const Registry *registry, const char *file_id) {
    int index = reg_find_index(registry, file_id);
    if (index < 0) {
        return NULL;
    }
    return &registry->records[index];
}

bool reg_add(Registry *registry, const FileRecord *record) {
    if (registry->count >= REG_CAPACITY || reg_find_index(registry, record->file_id) >= 0) {
        return false;
    }
    registry->records[registry->count] = *record;
    registry->count++;
    return true;
}

bool reg_update(Registry *registry, const FileRecord *record) {
    int index = reg_find_index(registry, record->file_id);
    if (index < 0) {
        return false;
    }
    registry->records[index] = *record;
    return true;
}

bool reg_remove(Registry *registry, const char *file_id) {
    int index = reg_find_index(registry, file_id);
    if (index < 0) {
        return false;
    }
    registry->count--;
    if (index != registry->count) {
        registry->records[index] = registry->records[registry->count];
    }
    return true;
}

int reg_snapshot(const Registry *registry, FileRecord *output, int capacity) {
    int count = registry->count;
    if (count > capacity) {
        count = capacity;
    }
    for (int index = 0; index < count; index++) {
        output[index] = registry->records[index];
    }
    return count;
}

void reg_line_totals(const Registry *registry, int64_t *total, int64_t *covered) {
    *total = 0;
    *covered = 0;
    for (int index = 0; index < registry->count; index++) {
        *total += registry->records[index].total;
        *covered += registry->records[index].covered;
    }
}
