#include "common.h"

static int by_project_id(const void *left, const void *right) {
    const Project *a = (const Project *)left;
    const Project *b = (const Project *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

Project *reg_find(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

static StatusCode ensure_capacity(Registry *registry, size_t needed) {
    if (needed <= registry->cap) {
        return ST_OK;
    }
    size_t next = registry->cap == 0 ? 8 : registry->cap * 2;
    while (next < needed) {
        next *= 2;
    }
    Project *items = (Project *)realloc(registry->items, next * sizeof(Project));
    if (items == NULL) {
        return ST_EMPTY;
    }
    registry->items = items;
    registry->cap = next;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const Project *project) {
    if (reg_find(registry, project->id) != NULL) {
        return ST_EXISTS;
    }
    StatusCode status = ensure_capacity(registry, registry->len + 1);
    if (status != ST_OK) {
        return status;
    }
    registry->items[registry->len] = *project;
    registry->len += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Project *project) {
    Project *current = reg_find(registry, project->id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    *current = *project;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) != 0) {
            continue;
        }
        if (index + 1 < registry->len) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (registry->len - index - 1) * sizeof(Project));
        }
        registry->len -= 1;
        return ST_OK;
    }
    return ST_NOT_FOUND;
}

void reg_capture(const Registry *registry, Snapshot *snapshot) {
    snapshot->items = NULL;
    snapshot->len = registry->len;
    if (registry->len == 0) {
        return;
    }
    snapshot->items = (Project *)malloc(registry->len * sizeof(Project));
    if (snapshot->items == NULL) {
        snapshot->len = 0;
        return;
    }
    memcpy(snapshot->items, registry->items, registry->len * sizeof(Project));
    if (snapshot->len > 1) {
        qsort(snapshot->items, snapshot->len, sizeof(Project), by_project_id);
    }
}

StatusCode reg_restore(Registry *registry, const Snapshot *snapshot) {
    Project *items = NULL;
    if (snapshot->len > 0) {
        items = (Project *)malloc(snapshot->len * sizeof(Project));
        if (items == NULL) {
            return ST_EMPTY;
        }
        memcpy(items, snapshot->items, snapshot->len * sizeof(Project));
    }
    free(registry->items);
    registry->items = items;
    registry->len = snapshot->len;
    registry->cap = snapshot->len;
    return ST_OK;
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->len = 0;
}
