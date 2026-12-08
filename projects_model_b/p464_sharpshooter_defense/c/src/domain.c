#include "common.h"

static const RifleProfile RIFLES[3] = {
    {18, 12, 55},
    {30, 8, 75},
    {42, 5, 92}
};

const RifleProfile *dom_rifle(const char *rifle) {
    if (strcmp(rifle, "AWM") == 0) {
        return &RIFLES[1];
    }
    if (strcmp(rifle, "BARRETT") == 0) {
        return &RIFLES[2];
    }
    return &RIFLES[0];
}

void dom_build_sniper(Sniper *out, const char *ident, int lane,
                      const char *rifle, int skill) {
    const RifleProfile *profile = dom_rifle(rifle);
    memset(out, 0, sizeof(Sniper));
    snprintf(out->ident, MAX_ID, "%s", ident);
    out->lane = lane;
    snprintf(out->rifle, MAX_RIFLE, "%s", rifle);
    out->skill = skill;
    out->ammo = profile->magazine;
    out->damage = profile->damage + (profile->damage * skill) / 100;
    out->range_limit = profile->range;
    out->score = 0;
    out->kills = 0;
    out->shots = 0;
}

void dom_build_enemy(Enemy *out, const char *ident, int lane, int hp,
                     int speed, int reward) {
    memset(out, 0, sizeof(Enemy));
    snprintf(out->ident, MAX_ID, "%s", ident);
    out->lane = lane;
    out->hp = hp;
    out->max_hp = hp;
    out->speed = speed;
    out->reward = reward;
    out->progress = 0;
    out->active = true;
}

int64_t dom_breach_damage(const Enemy *enemy) {
    return 5 + enemy->hp / 10;
}

HitResult dom_apply_hit(Enemy *enemy, int64_t damage) {
    HitResult result;
    int64_t remaining = enemy->hp - damage;
    if (remaining <= 0) {
        enemy->hp = 0;
        enemy->active = false;
        result.remaining = 0;
        result.killed = true;
        return result;
    }
    enemy->hp = (int)remaining;
    result.remaining = enemy->hp;
    result.killed = false;
    return result;
}
