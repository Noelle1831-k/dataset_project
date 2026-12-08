#include "common.h"

void dom_fresh_state(i64 level, i64 hp, i64 ammo, i64 score, RunState *state) {
    memset(state, 0, sizeof(*state));
    state->initialized = true;
    state->level = level;
    state->hp = hp;
    state->max_hp = hp;
    state->ammo = ammo;
    state->score = score;
}

int dom_spawn(i64 level, Enemy *out, int *count) {
    int total = 3 + (level >= 5 ? 1 : 0) + (level >= 10 ? 1 : 0);
    int index = 0;
    for (index = 1; index <= total; index++) {
        Enemy *enemy = &out[index - 1];
        const char *kind = "grunt";
        i64 max_hp = 30 + level * 4;
        i64 bounty = 20 + level;
        memset(enemy, 0, sizeof(*enemy));
        enemy->eid = index;
        if (index == total && level % 5 == 0) {
            kind = "boss";
            max_hp = 180 + level * 15;
            bounty = 120 + level * 5;
        } else if ((index + level) % 3 == 0) {
            kind = "elite";
            max_hp = 55 + level * 6;
            bounty = 45 + level * 2;
        }
        snprintf(enemy->kind, sizeof(enemy->kind), "%s", kind);
        snprintf(enemy->status, sizeof(enemy->status), "alive");
        enemy->hp = max_hp;
        enemy->max_hp = max_hp;
        enemy->bounty = bounty;
        enemy->x = (level * 2 + index * 3) % 8;
        enemy->y = (level + index * 5) % 8;
    }
    *count = total;
    return total;
}

i64 dom_clamp(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool dom_direction(const char *name, i64 *dx, i64 *dy) {
    if (strcmp(name, "north") == 0) {
        *dx = 0;
        *dy = 1;
        return true;
    }
    if (strcmp(name, "south") == 0) {
        *dx = 0;
        *dy = -1;
        return true;
    }
    if (strcmp(name, "east") == 0) {
        *dx = 1;
        *dy = 0;
        return true;
    }
    if (strcmp(name, "west") == 0) {
        *dx = -1;
        *dy = 0;
        return true;
    }
    return false;
}

bool dom_weapon(const char *name, i64 *base, i64 *cost) {
    if (strcmp(name, "pistol") == 0) {
        *base = 10;
        *cost = 1;
        return true;
    }
    if (strcmp(name, "rifle") == 0) {
        *base = 25;
        *cost = 3;
        return true;
    }
    if (strcmp(name, "cannon") == 0) {
        *base = 60;
        *cost = 5;
        return true;
    }
    return false;
}

bool dom_is_ability(const char *name) {
    return strcmp(name, "damage") == 0 || strcmp(name, "armor") == 0 || strcmp(name, "magazine") == 0;
}

i64 dom_upgrade_level(const RunState *state, const char *ability) {
    if (strcmp(ability, "damage") == 0) {
        return state->damage_level;
    }
    if (strcmp(ability, "armor") == 0) {
        return state->armor_level;
    }
    return state->mag_level;
}

i64 dom_upgrade_cost(const char *ability, i64 level) {
    i64 base = 0;
    i64 step = 0;
    if (strcmp(ability, "damage") == 0) {
        base = 50;
        step = 40;
    } else if (strcmp(ability, "armor") == 0) {
        base = 40;
        step = 30;
    } else {
        base = 30;
        step = 20;
    }
    return base + step * level;
}

bool dom_apply_upgrade(RunState *state, const char *ability, i64 *new_level) {
    i64 current = dom_upgrade_level(state, ability);
    if (current >= 5) {
        return false;
    }
    if (strcmp(ability, "damage") == 0) {
        state->damage_level = current + 1;
    } else if (strcmp(ability, "armor") == 0) {
        state->armor_level = current + 1;
    } else {
        state->mag_level = current + 1;
        state->ammo += 10;
    }
    *new_level = current + 1;
    return true;
}
