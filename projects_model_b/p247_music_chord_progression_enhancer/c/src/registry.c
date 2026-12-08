#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const char *id, char root, QualityCode quality, int beats) {
    if (registry->count >= MAX_CHORDS || reg_find(registry, id) >= 0) {
        return ST_BAD_ARG;
    }
    dom_make_chord(&registry->items[registry->count], id, root, quality, beats, registry->count);
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_update(Registry *registry, int index, char root, QualityCode quality, int beats) {
    if (index < 0 || index >= registry->count) {
        return ST_NOT_FOUND;
    }
    int seq = registry->items[index].seq;
    char id[17];
    snprintf(id, sizeof(id), "%s", registry->items[index].id);
    dom_make_chord(&registry->items[index], id, root, quality, beats, seq);
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, int index) {
    if (index < 0 || index >= registry->count) {
        return ST_NOT_FOUND;
    }
    int moved = registry->count - index - 1;
    if (moved > 0) {
        memmove(&registry->items[index], &registry->items[index + 1],
                (size_t)moved * sizeof(Chord));
    }
    registry->count -= 1;
    for (int position = 0; position < registry->count; position += 1) {
        registry->items[position].seq = position;
    }
    return ST_OK;
}

char reg_prev_root(const Registry *registry, int index) {
    if (index <= 0 || index >= registry->count) {
        return '\0';
    }
    return registry->items[index - 1].root;
}

StatusCode reg_snapshot(const Registry *registry, ChordList *out) {
    out->count = registry->count;
    out->data = NULL;
    if (registry->count == 0) {
        return ST_OK;
    }
    out->data = malloc((size_t)registry->count * sizeof(Chord));
    if (out->data == NULL) {
        return ST_BAD_ARG;
    }
    memcpy(out->data, registry->items, (size_t)registry->count * sizeof(Chord));
    return ST_OK;
}

StatusCode reg_restore(Registry *registry, const ChordList *state) {
    if (state->count > MAX_CHORDS || (state->count > 0 && state->data == NULL)) {
        return ST_BAD_ARG;
    }
    if (state->count > 0) {
        memcpy(registry->items, state->data, (size_t)state->count * sizeof(Chord));
    }
    registry->count = state->count;
    return ST_OK;
}
