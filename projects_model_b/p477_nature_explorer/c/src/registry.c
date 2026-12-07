#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    for (int i = 0; i < MAX_SPECIES; i++) {
        reg->buckets[i].slots = NULL;
        reg->buckets[i].count = 0;
        reg->buckets[i].capacity = 0;
    }
}

int reg_species_used(const Registry *reg) {
    return reg->species_used;
}

int reg_species_index(const Registry *reg, const char *sid) {
    for (int i = 0; i < reg->species_slots; i++) {
        if (reg->species[i].used && strcmp(reg->species[i].sid, sid) == 0) {
            return i;
        }
    }
    return -1;
}

const Species *reg_species_at(const Registry *reg, int index) {
    if (index < 0 || index >= MAX_SPECIES || !reg->species[index].used) {
        return NULL;
    }
    return &reg->species[index];
}

static void bucket_release(Bucket *bucket) {
    free(bucket->slots);
    bucket->slots = NULL;
    bucket->count = 0;
    bucket->capacity = 0;
}

static bool bucket_append(Bucket *bucket, int slot) {
    if (bucket->count >= bucket->capacity) {
        int next = bucket->capacity == 0 ? 4 : bucket->capacity * 2;
        int *grown = (int *)realloc(bucket->slots, sizeof(int) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        bucket->slots = grown;
        bucket->capacity = next;
    }
    bucket->slots[bucket->count] = slot;
    bucket->count++;
    return true;
}

static void bucket_remove(Bucket *bucket, int slot) {
    for (int i = 0; i < bucket->count; i++) {
        if (bucket->slots[i] == slot) {
            memmove(&bucket->slots[i], &bucket->slots[i + 1],
                    sizeof(int) * (size_t)(bucket->count - i - 1));
            bucket->count--;
            return;
        }
    }
}

StatusCode reg_add_species(Registry *reg, const Species *entry) {
    if (reg->species_used >= MAX_SPECIES ||
        reg_species_index(reg, entry->sid) >= 0) {
        return ST_LIMIT;
    }
    int slot = -1;
    for (int i = 0; i < MAX_SPECIES; i++) {
        if (!reg->species[i].used) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return ST_LIMIT;
    }
    bucket_release(&reg->buckets[slot]);
    reg->species[slot] = *entry;
    reg->species[slot].used = true;
    reg->species_used++;
    if (slot + 1 > reg->species_slots) {
        reg->species_slots = slot + 1;
    }
    return ST_OK;
}

bool reg_drop_species(Registry *reg, const char *sid) {
    int slot = reg_species_index(reg, sid);
    if (slot < 0) {
        return false;
    }
    bucket_release(&reg->buckets[slot]);
    reg->species[slot].used = false;
    reg->species_used--;
    return true;
}

const Observation *reg_find_obs(const Registry *reg, const char *oid) {
    for (int i = 0; i < reg->observation_slots; i++) {
        if (reg->observations[i].used &&
            strcmp(reg->observations[i].oid, oid) == 0) {
            return &reg->observations[i];
        }
    }
    return NULL;
}

StatusCode reg_add_obs(Registry *reg, const Observation *entry) {
    int species_slot = reg_species_index(reg, entry->sid);
    if (species_slot < 0 || reg->observation_used >= MAX_OBS ||
        reg_find_obs(reg, entry->oid) != NULL) {
        return ST_LIMIT;
    }
    int slot = -1;
    for (int i = 0; i < MAX_OBS; i++) {
        if (!reg->observations[i].used) {
            slot = i;
            break;
        }
    }
    if (slot < 0 || !bucket_append(&reg->buckets[species_slot], slot)) {
        return ST_LIMIT;
    }
    reg->observations[slot] = *entry;
    reg->observations[slot].used = true;
    reg->observation_used++;
    if (slot + 1 > reg->observation_slots) {
        reg->observation_slots = slot + 1;
    }
    return ST_OK;
}

bool reg_drop_obs(Registry *reg, const char *oid) {
    int slot = -1;
    for (int i = 0; i < reg->observation_slots; i++) {
        if (reg->observations[i].used &&
            strcmp(reg->observations[i].oid, oid) == 0) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return false;
    }
    int species_slot = reg_species_index(reg, reg->observations[slot].sid);
    if (species_slot >= 0) {
        bucket_remove(&reg->buckets[species_slot], slot);
    }
    reg->observations[slot].used = false;
    reg->observation_used--;
    return true;
}

bool reg_update_obs(Registry *reg, const Observation *entry) {
    for (int i = 0; i < reg->observation_slots; i++) {
        if (reg->observations[i].used &&
            strcmp(reg->observations[i].oid, entry->oid) == 0) {
            Observation kept = reg->observations[i];
            reg->observations[i] = *entry;
            reg->observations[i].used = true;
            reg->observations[i].sid[0] = kept.sid[0];
            return true;
        }
    }
    return false;
}

int reg_obs_slots(const Registry *reg) {
    return reg->observation_slots;
}

const Observation *reg_obs_at(const Registry *reg, int slot) {
    if (slot < 0 || slot >= MAX_OBS || !reg->observations[slot].used) {
        return NULL;
    }
    return &reg->observations[slot];
}

const int *reg_bucket_slots(const Registry *reg, int species_index, int *count) {
    *count = 0;
    if (species_index < 0 || species_index >= MAX_SPECIES ||
        !reg->species[species_index].used) {
        return NULL;
    }
    *count = reg->buckets[species_index].count;
    return reg->buckets[species_index].slots;
}
