#include "common.h"

static int compare_characters(const void *left, const void *right) {
    const Character *a = (const Character *)left;
    const Character *b = (const Character *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

bool reg_add(Registry *registry, const Character *character) {
    if (registry->count >= MAX_CHARS) return false;
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, character->id) == 0) return false;
    }
    registry->items[registry->count] = *character;
    registry->count += 1;
    registry->created_total += 1;
    return true;
}

Character *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) != 0) continue;
        memmove(&registry->items[index], &registry->items[index + 1],
                (size_t)(registry->count - index - 1) * sizeof(Character));
        registry->count -= 1;
        registry->removed_total += 1;
        return true;
    }
    return false;
}

int reg_count(const Registry *registry) { return registry->count; }

int reg_all(const Registry *registry, Character *out, int capacity) {
    int count = registry->count < capacity ? registry->count : capacity;
    for (int index = 0; index < count; ++index) out[index] = registry->items[index];
    qsort(out, (size_t)count, sizeof(Character), compare_characters);
    return count;
}

Snapshot *snapshot_create(const Registry *registry) {
    Snapshot *snapshot = (Snapshot *)malloc(sizeof(Snapshot));
    if (snapshot == NULL) return NULL;
    snapshot->count = registry->count;
    snapshot->items = NULL;
    if (registry->count > 0) {
        snapshot->items = (Character *)malloc((size_t)registry->count * sizeof(Character));
        if (snapshot->items == NULL) {
            free(snapshot);
            return NULL;
        }
        memcpy(snapshot->items, registry->items,
               (size_t)registry->count * sizeof(Character));
    }
    return snapshot;
}

void snapshot_free(Snapshot *snapshot) {
    if (snapshot == NULL) return;
    free(snapshot->items);
    free(snapshot);
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    if (snapshot == NULL) {
        registry->count = 0;
        return;
    }
    int count = snapshot->count < MAX_CHARS ? snapshot->count : MAX_CHARS;
    memcpy(registry->items, snapshot->items, (size_t)count * sizeof(Character));
    registry->count = count;
}
