#include "app.h"

void world_init(World *world) {
    world->initialized = false;
    world->level = 0;
    world->max_hp = 0;
    world->energy = 0;
    world->score = 0;
    world->damage = 0;
    world->hits = 0;
    world->defeated = 0;
    world->entity_count = 0;
    world->journal_count = 0;
    for (int i = 0; i < MAX_ENTITIES; i += 1) {
        world->entities[i].used = false;
        world->entities[i].alive = false;
    }
}

void world_reset(World *world, int level, int max_hp, int energy) {
    world_init(world);
    world->initialized = true;
    world->level = level;
    world->max_hp = max_hp;
    world->energy = energy;
}

int free_slot(World *world) {
    for (int slot = 0; slot < MAX_ENTITIES; slot += 1) {
        if (slot >= world->entity_count) {
            return slot;
        }
        if (!world->entities[slot].used) {
            return slot;
        }
    }
    return -1;
}

Entity *find_entity(World *world, const char *ident) {
    for (int i = 0; i < world->entity_count; i += 1) {
        Entity *entity = &world->entities[i];
        if (entity->used && strcmp(entity->ident, ident) == 0) {
            return entity;
        }
    }
    return NULL;
}

Entity *add_entity(World *world, const char *ident, const char *name,
                   int hp, int atk, int tier) {
    int slot = free_slot(world);
    if (slot < 0) {
        return NULL;
    }
    Entity *entity = &world->entities[slot];
    entity->slot = slot;
    snprintf(entity->ident, sizeof(entity->ident), "%s", ident);
    snprintf(entity->name, sizeof(entity->name), "%s", name);
    entity->max_hp = hp;
    entity->hp = hp;
    entity->atk = atk;
    entity->tier = tier;
    entity->guard = 0;
    entity->used = true;
    entity->alive = true;
    if (slot == world->entity_count) {
        world->entity_count += 1;
    }
    return entity;
}

int alive_entities(World *world, Entity **out, int capacity) {
    int count = 0;
    for (int i = 0; i < world->entity_count; i += 1) {
        Entity *entity = &world->entities[i];
        if (entity->used && entity->alive) {
            if (count < capacity) {
                out[count] = entity;
                count += 1;
            }
        }
    }
    return count;
}

int threat_of(const Entity *entity) {
    return entity->hp + 3 * entity->atk + 15 * entity->tier + 2 * entity->guard;
}
