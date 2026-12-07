#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        dom_source_free(&registry->items[index]);
    }
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

DomSource *reg_find(Registry *registry, const char *id) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

static StatusCode reg_reserve(Registry *registry) {
    DomSource *grown = NULL;
    int next_cap = registry->cap == 0 ? 8 : registry->cap * 2;
    if (registry->count < registry->cap) {
        return ST_OK;
    }
    grown = (DomSource *)realloc(registry->items, sizeof(DomSource) * (size_t)next_cap);
    if (grown == NULL) {
        return ST_DOMAIN;
    }
    registry->items = grown;
    registry->cap = next_cap;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const DomSource *source) {
    StatusCode status = reg_reserve(registry);
    DomSource copy;
    if (status != ST_OK) {
        return status;
    }
    status = dom_clone_source(source, &copy);
    if (status != ST_OK) {
        return status;
    }
    registry->items[registry->count] = copy;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const DomSource *source) {
    int index = 0;
    DomSource copy;
    StatusCode status = ST_OK;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, source->id) == 0) {
            status = dom_clone_source(source, &copy);
            if (status != ST_OK) {
                return status;
            }
            dom_source_free(&registry->items[index]);
            registry->items[index] = copy;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

bool reg_remove(Registry *registry, const char *id) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            int move = 0;
            dom_source_free(&registry->items[index]);
            for (move = index; move + 1 < registry->count; move += 1) {
                registry->items[move] = registry->items[move + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int64_t reg_bump(Registry *registry) {
    registry->version += 1;
    return registry->version;
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *out) {
    int index = 0;
    memset(out, 0, sizeof(*out));
    out->version = registry->version;
    if (registry->count == 0) {
        return ST_OK;
    }
    out->records = (DomSource *)calloc((size_t)registry->count, sizeof(DomSource));
    if (out->records == NULL) {
        return ST_DOMAIN;
    }
    for (index = 0; index < registry->count; index += 1) {
        StatusCode status = dom_clone_source(&registry->items[index], &out->records[index]);
        if (status != ST_OK) {
            out->count = index;
            snap_free(out);
            return status;
        }
        out->count += 1;
    }
    return ST_OK;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    int index = 0;
    reg_free(registry);
    registry->version = snapshot->version;
    if (snapshot->count == 0) {
        return;
    }
    registry->items = (DomSource *)calloc((size_t)snapshot->count, sizeof(DomSource));
    if (registry->items == NULL) {
        return;
    }
    registry->cap = snapshot->count;
    for (index = 0; index < snapshot->count; index += 1) {
        if (dom_clone_source(&snapshot->records[index], &registry->items[index]) != ST_OK) {
            registry->count = index;
            reg_free(registry);
            return;
        }
        registry->count += 1;
    }
}

void snap_free(Snapshot *snapshot) {
    int index = 0;
    for (index = 0; index < snapshot->count; index += 1) {
        dom_source_free(&snapshot->records[index]);
    }
    free(snapshot->records);
    snapshot->records = NULL;
    snapshot->count = 0;
    snapshot->version = 0;
}
