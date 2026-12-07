#include "common.h"

static bool reg_reserve(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    size_t capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Track *items = (Track *)realloc(registry->items, capacity * sizeof(Track));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = capacity;
    return true;
}

bool reg_add(Registry *registry, const Track *track) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, track->id) == 0) {
            dom_clone(track, &registry->items[i]);
            return true;
        }
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    dom_clone(track, &registry->items[registry->count]);
    ++registry->count;
    return true;
}

Track *reg_get(Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_exists(const Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            if (i + 1 < registry->count) {
                registry->items[i] = registry->items[registry->count - 1];
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->items = NULL;
    snapshot->count = registry->count;
    if (registry->count == 0) {
        return true;
    }
    snapshot->items = (Track *)malloc(registry->count * sizeof(Track));
    if (snapshot->items == NULL) {
        snapshot->count = 0;
        return false;
    }
    for (size_t i = 0; i < registry->count; ++i) {
        dom_clone(&registry->items[i], &snapshot->items[i]);
    }
    return true;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    reg_free(registry);
    if (snapshot->count == 0) {
        return;
    }
    if (!reg_reserve(registry, snapshot->count)) {
        return;
    }
    for (size_t i = 0; i < snapshot->count; ++i) {
        dom_clone(&snapshot->items[i], &registry->items[i]);
    }
    registry->count = snapshot->count;
}

Aggregate reg_aggregate(const Registry *registry) {
    Aggregate totals = {0, 0, 0, 0, 0, 0, 127, 0};
    for (size_t i = 0; i < registry->count; ++i) {
        const Track *track = &registry->items[i];
        ++totals.tracks;
        totals.notes += track->note_count;
        totals.harmony += track->harmony_count;
        totals.tension += track->tension;
        totals.score += track->score;
        totals.total_interval += track->total_interval;
        for (int j = 0; j < track->harmony_count; ++j) {
            if (track->harmony[j] < totals.min_note) {
                totals.min_note = track->harmony[j];
            }
            if (track->harmony[j] > totals.max_note) {
                totals.max_note = track->harmony[j];
            }
        }
    }
    return totals;
}
