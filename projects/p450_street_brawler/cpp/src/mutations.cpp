#include "app.hpp"

static int applyDamage(World &world, Entity &entity, int damage, int comboBonus) {
    entity.hp = entity.hp - damage;
    if (entity.hp < 0) {
        entity.hp = 0;
    }
    world.damage += damage;
    world.hits += 1;
    int flag = 0;
    if (entity.hp == 0 && entity.alive) {
        entity.alive = false;
        world.defeated += 1;
        flag = 1;
        int reward = 50 + 3 * entity.atk + 20 * entity.tier + 10 * world.level + 5 * comboBonus;
        world.score += reward;
    }
    return flag;
}

bool spawn(World &world, const std::string &ident, const std::string &name,
           int hp, int atk, int tier, std::string &error, std::string &line) {
    if (findEntity(world, ident) != NULL) {
        error = "DUPLICATE";
        return false;
    }
    Entity *entity = addEntity(world, ident, name, hp, atk, tier);
    if (entity == NULL) {
        error = "STATE";
        return false;
    }
    record(world, 0, entity->slot);
    line = "OK " + ident + " " + std::to_string(hp);
    return true;
}

bool strike(World &world, const std::string &ident, int combo,
            std::string &error, std::string &line) {
    Entity *entity = findEntity(world, ident);
    if (entity == NULL || !entity->alive) {
        error = "NOTFOUND";
        return false;
    }
    record(world, 1, entity->slot);
    int base = 4 + 3 * combo + 2 * world.level - 2 * entity->tier;
    if (base < 1) {
        base = 1;
    }
    int damage = base;
    if (entity->guard > 0) {
        damage = base / 2;
        entity->guard = entity->guard - 2 * combo;
        if (entity->guard < 0) {
            entity->guard = 0;
        }
    }
    world.energy += 3;
    if (world.energy > ENERGY_CAP) {
        world.energy = ENERGY_CAP;
    }
    int flag = applyDamage(world, *entity, damage, combo);
    line = "HIT " + ident + " " + std::to_string(damage) + " " +
           std::to_string(entity->hp) + " " + std::to_string(flag);
    return true;
}

bool guardMove(World &world, const std::string &ident, int shield,
               std::string &error, std::string &line) {
    Entity *entity = findEntity(world, ident);
    if (entity == NULL || !entity->alive) {
        error = "NOTFOUND";
        return false;
    }
    record(world, 2, entity->slot);
    entity->guard = shield;
    line = "OK " + ident + " " + std::to_string(shield);
    return true;
}

bool special(World &world, const std::string &ident, const std::string &kind,
             std::string &error, std::string &line) {
    Entity *entity = findEntity(world, ident);
    if (entity == NULL || !entity->alive) {
        error = "NOTFOUND";
        return false;
    }
    int cost = 20;
    if (kind == "heavy") {
        cost = 30;
    } else if (kind == "sweep") {
        cost = 15;
    }
    if (world.energy < cost) {
        error = "STATE";
        return false;
    }
    record(world, 3, entity->slot);
    world.energy -= cost;
    int damage = 0;
    if (kind == "flurry") {
        damage = 3 * (3 + world.level);
    } else if (kind == "heavy") {
        damage = 20 + 4 * world.level - 2 * entity->tier;
        if (entity->guard > 0) {
            damage = damage / 2;
        }
    } else {
        if (entity->guard > 0) {
            damage = 6 + 2 * world.level + 2 * entity->guard;
            entity->guard = 0;
        } else {
            damage = 6 + 2 * world.level;
        }
    }
    int flag = applyDamage(world, *entity, damage, 0);
    line = "SP " + kind + " " + ident + " " + std::to_string(damage) + " " +
           std::to_string(entity->hp) + " " + std::to_string(world.energy) + " " +
           std::to_string(flag);
    return true;
}
