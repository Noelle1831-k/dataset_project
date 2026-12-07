#include "common.h"

int dom_valid_id(const char *text) {
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return 0;
    }
    if (!((text[0] >= 'A' && text[0] <= 'Z') || (text[0] >= 'a' && text[0] <= 'z'))) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = text[index];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
              || (ch >= '0' && ch <= '9') || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int64_t dom_weapon_factor(const char *weapon) {
    if (strcmp(weapon, "mk2") == 0) {
        return 13;
    }
    if (strcmp(weapon, "mk3") == 0) {
        return 16;
    }
    return 10;
}

World dom_build_world(const char *callsign, const char *weapon, int64_t hull,
                      int64_t shield, int64_t energy, int64_t credits) {
    World world;
    memset(&world, 0, sizeof(world));
    strcpy(world.callsign, callsign);
    strcpy(world.weapon, weapon);
    world.hull = hull;
    world.shield = shield;
    world.energy = energy;
    world.credits = credits;
    world.tick = 0;
    world.score = 0;
    world.gameover = false;
    return world;
}

DomEnemy dom_build_enemy(const char *id, int64_t hull, int64_t threat, int64_t bounty) {
    DomEnemy enemy;
    memset(&enemy, 0, sizeof(enemy));
    strcpy(enemy.id, id);
    enemy.hull = hull;
    enemy.max_hull = hull;
    enemy.threat = threat;
    enemy.bounty = bounty;
    return enemy;
}

const char *dom_state(const DomEnemy *enemy) {
    return enemy->hull > 0 ? "alive" : "destroyed";
}

void dom_absorb(int64_t shield, int64_t hull, int64_t damage,
                int64_t *out_shield, int64_t *out_hull) {
    if (damage <= shield) {
        *out_shield = shield - damage;
        *out_hull = hull;
        return;
    }
    *out_shield = 0;
    *out_hull = hull - (damage - shield);
    if (*out_hull < 0) {
        *out_hull = 0;
    }
}
