#include "common.h"

static unsigned int reg_hash(const char *key) {
    unsigned int value = 2166136261u;
    for (const char *cursor = key; *cursor != '\0'; ++cursor) {
        value ^= (unsigned int)(unsigned char)*cursor;
        value *= 16777619u;
    }
    return value % INDEX_CAPACITY;
}

static void reg_index_clear(IdIndex *index) {
    memset(index, 0, sizeof(*index));
}

static void reg_index_insert(IdIndex *index, const char *key, int slot) {
    unsigned int start = reg_hash(key);
    int first_free = -1;
    for (int offset = 0; offset < INDEX_CAPACITY; ++offset) {
        int position = (int)((start + (unsigned int)offset) % INDEX_CAPACITY);
        IndexSlot *entry = &index->slots[position];
        if (entry->state == 1 && strcmp(entry->key, key) == 0) {
            entry->slot = slot;
            return;
        }
        if (entry->state == 2 && first_free < 0) {
            first_free = position;
        }
        if (entry->state == 0) {
            int destination = first_free >= 0 ? first_free : position;
            IndexSlot *chosen = &index->slots[destination];
            snprintf(chosen->key, sizeof(chosen->key), "%s", key);
            chosen->slot = slot;
            chosen->state = 1;
            return;
        }
    }
}

static int reg_index_lookup(const IdIndex *index, const char *key) {
    unsigned int start = reg_hash(key);
    for (int offset = 0; offset < INDEX_CAPACITY; ++offset) {
        int position = (int)((start + (unsigned int)offset) % INDEX_CAPACITY);
        const IndexSlot *entry = &index->slots[position];
        if (entry->state == 0) {
            return -1;
        }
        if (entry->state == 1 && strcmp(entry->key, key) == 0) {
            return entry->slot;
        }
    }
    return -1;
}

static void reg_index_remove(IdIndex *index, const char *key) {
    unsigned int start = reg_hash(key);
    for (int offset = 0; offset < INDEX_CAPACITY; ++offset) {
        int position = (int)((start + (unsigned int)offset) % INDEX_CAPACITY);
        IndexSlot *entry = &index->slots[position];
        if (entry->state == 0) {
            return;
        }
        if (entry->state == 1 && strcmp(entry->key, key) == 0) {
            entry->state = 2;
            return;
        }
    }
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Profile *reg_get_profile(Registry *registry, const char *user) {
    int slot = reg_index_lookup(&registry->profile_index, user);
    if (slot < 0 || slot >= registry->profile_high) {
        return NULL;
    }
    Profile *profile = &registry->profiles[slot];
    return profile->active ? profile : NULL;
}

Exercise *reg_get_exercise(Registry *registry, const char *ex) {
    int slot = reg_index_lookup(&registry->exercise_index, ex);
    if (slot < 0 || slot >= registry->exercise_count) {
        return NULL;
    }
    return &registry->exercises[slot];
}

StatusCode reg_upsert_profile(Registry *registry, const Profile *profile) {
    Profile *existing = reg_get_profile(registry, profile->user);
    if (existing != NULL) {
        *existing = *profile;
        existing->active = true;
        return ST_OK;
    }
    if (registry->profile_high >= MAX_PROFILES) {
        return ST_EMPTY;
    }
    int slot = registry->profile_high;
    registry->profiles[slot] = *profile;
    registry->profiles[slot].active = true;
    registry->profile_high += 1;
    registry->profile_count += 1;
    reg_index_insert(&registry->profile_index, profile->user, slot);
    return ST_OK;
}

bool reg_remove_profile(Registry *registry, const char *user) {
    Profile *profile = reg_get_profile(registry, user);
    if (profile == NULL) {
        return false;
    }
    profile->active = false;
    registry->profile_count -= 1;
    reg_index_remove(&registry->profile_index, user);
    return true;
}

StatusCode reg_add_exercise(Registry *registry, const Exercise *exercise) {
    if (registry->exercise_count >= MAX_EXERCISES) {
        return ST_EMPTY;
    }
    int slot = registry->exercise_count;
    registry->exercises[slot] = *exercise;
    registry->exercise_count += 1;
    reg_index_insert(&registry->exercise_index, exercise->ex, slot);
    return ST_OK;
}

void reg_truncate_exercises(Registry *registry, int count) {
    if (count < 0 || count >= registry->exercise_count) {
        return;
    }
    registry->exercise_count = count;
    reg_index_clear(&registry->exercise_index);
    for (int slot = 0; slot < count; ++slot) {
        reg_index_insert(&registry->exercise_index, registry->exercises[slot].ex, slot);
    }
}

int reg_profile_count(const Registry *registry) {
    return registry->profile_count;
}

int reg_exercise_count(const Registry *registry) {
    return registry->exercise_count;
}

int reg_collect_profiles(const Registry *registry, Profile *out, int capacity) {
    int count = 0;
    for (int slot = 0; slot < registry->profile_high && count < capacity; ++slot) {
        if (registry->profiles[slot].active) {
            out[count] = registry->profiles[slot];
            count += 1;
        }
    }
    return count;
}
