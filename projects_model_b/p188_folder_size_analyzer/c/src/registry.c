#include "common.h"

Folder *reg_lookup(Registry *registry, const char *fid) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].fid, fid) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

const Folder *reg_lookup_const(const Registry *registry, const char *fid) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].fid, fid) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Folder *folder) {
    if (registry->count >= MAX_FOLDERS) {
        return ST_CAPACITY;
    }
    registry->items[registry->count] = *folder;
    registry->count += 1;
    return ST_OK;
}

void reg_remove(Registry *registry, const char *fid) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].fid, fid) == 0) {
            if (i < registry->count - 1) {
                memmove(&registry->items[i], &registry->items[i + 1],
                        sizeof(Folder) * (size_t)(registry->count - i - 1));
            }
            registry->count -= 1;
            return;
        }
    }
}

void reg_update(Registry *registry, const char *fid, int64_t size, int64_t files) {
    Folder *folder = reg_lookup(registry, fid);
    if (folder != NULL) {
        folder->size = size;
        folder->files = files;
    }
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_entries(const Registry *registry, const char *parent, Folder *out, int limit) {
    int i;
    int used = 0;
    for (i = 0; i < registry->count && used < limit; ++i) {
        if (parent == NULL || strcmp(registry->items[i].parent, parent) == 0) {
            out[used] = registry->items[i];
            used += 1;
        }
    }
    return used;
}

void reg_child_stats(const Registry *registry, const char *parent,
                     int *children, int64_t *bytes) {
    int i;
    *children = 0;
    *bytes = 0;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].parent, parent) == 0) {
            *children += 1;
            *bytes += registry->items[i].size;
        }
    }
}

int64_t reg_total_bytes(const Registry *registry) {
    int64_t total = 0;
    int i;
    for (i = 0; i < registry->count; ++i) {
        total += registry->items[i].size;
    }
    return total;
}

int64_t reg_total_files(const Registry *registry) {
    int64_t total = 0;
    int i;
    for (i = 0; i < registry->count; ++i) {
        total += registry->items[i].files;
    }
    return total;
}
