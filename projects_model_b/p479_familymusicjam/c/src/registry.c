#include "common.h"

static int reg_index_of(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i += 1) {
        if (strcmp(registry->tracks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

static bool reg_grow(Registry *registry) {
    const int capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
    Track *grown = (Track *)realloc(registry->tracks, (size_t)capacity * sizeof(Track));
    if (grown == NULL) {
        return false;
    }
    registry->tracks = grown;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->tracks = NULL;
    registry->count = 0;
    registry->capacity = 0;
    for (int i = 0; i < 5; i += 1) {
        registry->instrument_counts[i] = 0;
    }
}

void reg_free(Registry *registry) {
    free(registry->tracks);
    reg_init(registry);
}

bool reg_has(const Registry *registry, const char *id) {
    return reg_index_of(registry, id) >= 0;
}

const Track *reg_find(const Registry *registry, const char *id) {
    const int index = reg_index_of(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->tracks[index];
}

Track *reg_find_mut(Registry *registry, const char *id) {
    const int index = reg_index_of(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->tracks[index];
}

bool reg_insert(Registry *registry, const Track *track) {
    if (reg_has(registry, track->id)) {
        return false;
    }
    if (registry->count >= registry->capacity && !reg_grow(registry)) {
        return false;
    }
    registry->tracks[registry->count] = *track;
    registry->count += 1;
    const int index = dom_instrument_index(track->instrument);
    if (index >= 0) {
        registry->instrument_counts[index] += 1;
    }
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    const int index = reg_index_of(registry, id);
    if (index < 0) {
        return false;
    }
    const int instrument = dom_instrument_index(registry->tracks[index].instrument);
    for (int i = index; i + 1 < registry->count; i += 1) {
        registry->tracks[i] = registry->tracks[i + 1];
    }
    registry->count -= 1;
    if (instrument >= 0) {
        registry->instrument_counts[instrument] -= 1;
    }
    return true;
}

int reg_distinct_instruments(const Registry *registry) {
    int seen = 0;
    for (int i = 0; i < 5; i += 1) {
        if (registry->instrument_counts[i] > 0) {
            seen += 1;
        }
    }
    return seen;
}

bool reg_snapshot(const Registry *registry, Snapshot *out) {
    out->count = registry->count;
    out->tracks = NULL;
    if (registry->count == 0) {
        return true;
    }
    out->tracks = (Track *)malloc((size_t)registry->count * sizeof(Track));
    if (out->tracks == NULL) {
        out->count = 0;
        return false;
    }
    memcpy(out->tracks, registry->tracks, (size_t)registry->count * sizeof(Track));
    return true;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    free(registry->tracks);
    reg_init(registry);
    if (snapshot->count == 0) {
        return;
    }
    registry->tracks = (Track *)malloc((size_t)snapshot->count * sizeof(Track));
    if (registry->tracks == NULL) {
        return;
    }
    memcpy(registry->tracks, snapshot->tracks, (size_t)snapshot->count * sizeof(Track));
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    for (int i = 0; i < registry->count; i += 1) {
        const int index = dom_instrument_index(registry->tracks[i].instrument);
        if (index >= 0) {
            registry->instrument_counts[index] += 1;
        }
    }
}
