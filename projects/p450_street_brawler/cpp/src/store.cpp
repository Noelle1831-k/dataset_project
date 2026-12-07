#include "app.hpp"

World newWorld() {
    World world;
    world.initialized = false;
    world.level = 0;
    world.maxHp = 0;
    world.energy = 0;
    world.score = 0;
    world.damage = 0;
    world.hits = 0;
    world.defeated = 0;
    world.entities.clear();
    world.journal.clear();
    return world;
}

void resetWorld(World &world, int level, int maxHp, int energy) {
    world.initialized = true;
    world.level = level;
    world.maxHp = maxHp;
    world.energy = energy;
    world.score = 0;
    world.damage = 0;
    world.hits = 0;
    world.defeated = 0;
    world.entities.clear();
    world.journal.clear();
}

int freeSlot(World &world) {
    for (int slot = 0; slot < MAX_ENTITIES; slot += 1) {
        if (slot >= static_cast<int>(world.entities.size())) {
            return slot;
        }
        if (!world.entities[static_cast<size_t>(slot)].used) {
            return slot;
        }
    }
    return -1;
}

Entity *findEntity(World &world, const std::string &ident) {
    for (size_t i = 0; i < world.entities.size(); i += 1) {
        Entity &entity = world.entities[i];
        if (entity.used && entity.ident == ident) {
            return &entity;
        }
    }
    return NULL;
}

Entity *addEntity(World &world, const std::string &ident, const std::string &name,
                  int hp, int atk, int tier) {
    int slot = freeSlot(world);
    if (slot < 0) {
        return NULL;
    }
    Entity entity;
    entity.slot = slot;
    entity.ident = ident;
    entity.name = name;
    entity.maxHp = hp;
    entity.hp = hp;
    entity.atk = atk;
    entity.tier = tier;
    entity.guard = 0;
    entity.used = true;
    entity.alive = true;
    if (slot == static_cast<int>(world.entities.size())) {
        world.entities.push_back(entity);
        return &world.entities.back();
    }
    world.entities[static_cast<size_t>(slot)] = entity;
    return &world.entities[static_cast<size_t>(slot)];
}

std::vector<Entity *> aliveEntities(World &world) {
    std::vector<Entity *> result;
    for (size_t i = 0; i < world.entities.size(); i += 1) {
        Entity &entity = world.entities[i];
        if (entity.used && entity.alive) {
            result.push_back(&entity);
        }
    }
    return result;
}

int threatOf(const Entity &entity) {
    return entity.hp + 3 * entity.atk + 15 * entity.tier + 2 * entity.guard;
}
