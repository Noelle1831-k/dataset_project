#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->capacity = MAX_SONGS;
}

static int find_index(const Registry *registry, const char *sid) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->songs[i].sid, sid) == 0) return i;
    }
    return -1;
}

const Song *reg_get(const Registry *registry, const char *sid) {
    int index = find_index(registry, sid);
    return index < 0 ? NULL : &registry->songs[index];
}

bool reg_has(const Registry *registry, const char *sid) {
    return find_index(registry, sid) >= 0;
}

void reg_put(Registry *registry, const Song *song) {
    int index = find_index(registry, song->sid);
    if (index >= 0) {
        registry->songs[index] = *song;
        return;
    }
    if (registry->count >= registry->capacity) return;
    registry->songs[registry->count] = *song;
    registry->count++;
}

bool reg_remove(Registry *registry, const char *sid) {
    int index = find_index(registry, sid);
    if (index < 0) return false;
    for (int i = index; i + 1 < registry->count; i++) {
        registry->songs[i] = registry->songs[i + 1];
    }
    registry->count--;
    return true;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

bool reg_full(const Registry *registry) {
    return registry->count >= registry->capacity;
}

static int compare_song_ptr(const void *left, const void *right) {
    const Song *a = *(const Song *const *)left;
    const Song *b = *(const Song *const *)right;
    return strcmp(a->sid, b->sid);
}

int reg_ordered(const Registry *registry, const Song **out, int cap) {
    int count = registry->count < cap ? registry->count : cap;
    for (int i = 0; i < count; i++) out[i] = &registry->songs[i];
    qsort(out, (size_t)count, sizeof(const Song *), compare_song_ptr);
    return count;
}

int reg_genre_count(const Registry *registry, const char *genre) {
    int total = 0;
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->songs[i].genre, genre) == 0) total++;
    }
    return total;
}
