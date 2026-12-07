#include "common.h"

void reg_init(Registry *registry) {
    registry->size = 0;
}

Song *reg_find(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->size; ++index) {
        if (strcmp(registry->songs[index].id, id) == 0) {
            return &registry->songs[index];
        }
    }
    return NULL;
}

bool reg_put(Registry *registry, const Song *song) {
    Song *existing = reg_find(registry, song->id);
    if (existing != NULL) {
        *existing = *song;
        return true;
    }
    if (registry->size >= REG_CAP) return false;
    registry->songs[registry->size] = *song;
    registry->size += 1;
    return false;
}

bool reg_remove(Registry *registry, const char *id, Song *removed) {
    int index;
    int shift;
    for (index = 0; index < registry->size; ++index) {
        if (strcmp(registry->songs[index].id, id) == 0) {
            if (removed != NULL) *removed = registry->songs[index];
            for (shift = index; shift < registry->size - 1; ++shift) {
                registry->songs[shift] = registry->songs[shift + 1];
            }
            registry->size -= 1;
            return true;
        }
    }
    return false;
}

static int reg_compare(const void *left, const void *right) {
    const Song *a = (const Song *)left;
    const Song *b = (const Song *)right;
    return strcmp(a->id, b->id);
}

int reg_collect(const Registry *registry, Song *out, int capacity) {
    int index;
    int count = registry->size < capacity ? registry->size : capacity;
    for (index = 0; index < count; ++index) out[index] = registry->songs[index];
    qsort(out, (size_t)count, sizeof(Song), reg_compare);
    return count;
}

int reg_size(const Registry *registry) {
    return registry->size;
}
