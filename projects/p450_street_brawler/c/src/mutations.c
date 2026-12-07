#include "app.h"

static int apply_damage(World *world, Entity *entity, int damage, int combo_bonus) {
    entity->hp = entity->hp - damage;
    if (entity->hp < 0) {
        entity->hp = 0;
    }
    world->damage += damage;
    world->hits += 1;
    int flag = 0;
    if (entity->hp == 0 && entity->alive) {
        entity->alive = false;
        world->defeated += 1;
        flag = 1;
        int reward = 50 + 3 * entity->atk + 20 * entity->tier + 10 * world->level + 5 * combo_bonus;
        world->score += reward;
    }
    return flag;
}

bool spawn(World *world, const char *ident, const char *name, int hp, int atk, int tier,
           char *error, char *line) {
    if (find_entity(world, ident) != NULL) {
        snprintf(error, LINE_MAX_LEN, "DUPLICATE");
        return false;
    }
    Entity *entity = add_entity(world, ident, name, hp, atk, tier);
    if (entity == NULL) {
        snprintf(error, LINE_MAX_LEN, "STATE");
        return false;
    }
    record(world, 0, entity->slot);
    snprintf(line, LINE_MAX_LEN, "OK %s %d", ident, hp);
    return true;
}

bool strike(World *world, const char *ident, int combo, char *error, char *line) {
    Entity *entity = find_entity(world, ident);
    if (entity == NULL || !entity->alive) {
        snprintf(error, LINE_MAX_LEN, "NOTFOUND");
        return false;
    }
    record(world, 1, entity->slot);
    int base = 4 + 3 * combo + 2 * world->level - 2 * entity->tier;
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
    world->energy += 3;
    if (world->energy > ENERGY_CAP) {
        world->energy = ENERGY_CAP;
    }
    int flag = apply_damage(world, entity, damage, combo);
    snprintf(line, LINE_MAX_LEN, "HIT %s %d %d %d", ident, damage, entity->hp, flag);
    return true;
}

bool guard_move(World *world, const char *ident, int shield, char *error, char *line) {
    Entity *entity = find_entity(world, ident);
    if (entity == NULL || !entity->alive) {
        snprintf(error, LINE_MAX_LEN, "NOTFOUND");
        return false;
    }
    record(world, 2, entity->slot);
    entity->guard = shield;
    snprintf(line, LINE_MAX_LEN, "OK %s %d", ident, shield);
    return true;
}

bool special(World *world, const char *ident, const char *kind, char *error, char *line) {
    Entity *entity = find_entity(world, ident);
    if (entity == NULL || !entity->alive) {
        snprintf(error, LINE_MAX_LEN, "NOTFOUND");
        return false;
    }
    int cost = 20;
    if (strcmp(kind, "heavy") == 0) {
        cost = 30;
    } else if (strcmp(kind, "sweep") == 0) {
        cost = 15;
    }
    if (world->energy < cost) {
        snprintf(error, LINE_MAX_LEN, "STATE");
        return false;
    }
    record(world, 3, entity->slot);
    world->energy -= cost;
    int damage = 0;
    if (strcmp(kind, "flurry") == 0) {
        damage = 3 * (3 + world->level);
    } else if (strcmp(kind, "heavy") == 0) {
        damage = 20 + 4 * world->level - 2 * entity->tier;
        if (entity->guard > 0) {
            damage = damage / 2;
        }
    } else {
        if (entity->guard > 0) {
            damage = 6 + 2 * world->level + 2 * entity->guard;
            entity->guard = 0;
        } else {
            damage = 6 + 2 * world->level;
        }
    }
    int flag = apply_damage(world, entity, damage, 0);
    snprintf(line, LINE_MAX_LEN, "SP %s %s %d %d %d %d", kind, ident, damage,
             entity->hp, world->energy, flag);
    return true;
}
