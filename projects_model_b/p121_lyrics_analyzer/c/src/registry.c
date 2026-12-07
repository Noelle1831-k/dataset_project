#include "common.h"

Registry *reg_create(void) {
    Registry *reg = (Registry *)calloc(1, sizeof *reg);
    if (reg == NULL) {
        return NULL;
    }
    reg->cap = 8;
    reg->songs = (Song *)calloc(reg->cap, sizeof(Song));
    if (reg->songs == NULL) {
        free(reg);
        return NULL;
    }
    return reg;
}

void reg_free(Registry *reg) {
    size_t i;
    if (reg == NULL) {
        return;
    }
    for (i = 0; i < reg->count; i++) {
        dom_song_free(&reg->songs[i]);
    }
    free(reg->songs);
    free(reg);
}

static bool reg_grow(Registry *reg) {
    size_t next = reg->cap * 2;
    Song *grown = (Song *)realloc(reg->songs, next * sizeof(Song));
    if (grown == NULL) {
        return false;
    }
    memset(grown + reg->cap, 0, (next - reg->cap) * sizeof(Song));
    reg->songs = grown;
    reg->cap = next;
    return true;
}

bool reg_add(Registry *reg, const Song *song) {
    if (reg_find(reg, song->id) != NULL) {
        return false;
    }
    if (reg->count == reg->cap && !reg_grow(reg)) {
        return false;
    }
    if (!dom_song_copy(&reg->songs[reg->count], song)) {
        return false;
    }
    reg->count++;
    return true;
}

Song *reg_find(Registry *reg, const char *sid) {
    size_t i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->songs[i].id, sid) == 0) {
            return &reg->songs[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *reg, const char *sid) {
    size_t i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->songs[i].id, sid) == 0) {
            dom_song_free(&reg->songs[i]);
            if (i + 1 < reg->count) {
                memmove(&reg->songs[i], &reg->songs[i + 1],
                        (reg->count - i - 1) * sizeof(Song));
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

Registry *reg_snapshot(const Registry *reg) {
    Registry *clone = reg_create();
    size_t i;
    if (clone == NULL) {
        return NULL;
    }
    for (i = 0; i < reg->count; i++) {
        if (!reg_add(clone, &reg->songs[i])) {
            reg_free(clone);
            return NULL;
        }
    }
    return clone;
}

void reg_restore(Registry *dst, Registry *src) {
    size_t i;
    for (i = 0; i < dst->count; i++) {
        dom_song_free(&dst->songs[i]);
    }
    free(dst->songs);
    dst->songs = src->songs;
    dst->count = src->count;
    dst->cap = src->cap;
    src->songs = NULL;
    src->count = 0;
    src->cap = 0;
}
