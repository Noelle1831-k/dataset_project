#include "common.hpp"

using namespace std;
using namespace engine;

RifleProfile engine::rifleProfile(const string& rifle) {
    if (rifle == "M24") {
        return RifleProfile{18, 12, 55};
    }
    if (rifle == "AWM") {
        return RifleProfile{30, 8, 75};
    }
    return RifleProfile{42, 5, 92};
}

Sniper engine::buildSniper(const string& ident, int lane,
                           const string& rifle, int skill) {
    RifleProfile profile = rifleProfile(rifle);
    Sniper sniper;
    sniper.ident = ident;
    sniper.lane = lane;
    sniper.rifle = rifle;
    sniper.skill = skill;
    sniper.ammo = profile.magazine;
    sniper.damage = profile.damage + (profile.damage * skill) / 100;
    sniper.rangeLimit = profile.range;
    sniper.score = 0;
    sniper.kills = 0;
    sniper.shots = 0;
    return sniper;
}

Enemy engine::buildEnemy(const string& ident, int lane, int hp,
                         int speed, int reward) {
    Enemy enemy;
    enemy.ident = ident;
    enemy.lane = lane;
    enemy.hp = hp;
    enemy.maxHp = hp;
    enemy.speed = speed;
    enemy.reward = reward;
    enemy.progress = 0;
    enemy.active = true;
    return enemy;
}

i64 engine::breachDamage(const Enemy& enemy) {
    return 5 + enemy.hp / 10;
}

HitResult engine::applyHit(Enemy& enemy, i64 damage) {
    HitResult result;
    i64 remaining = enemy.hp - damage;
    if (remaining <= 0) {
        enemy.hp = 0;
        enemy.active = false;
        result.remaining = 0;
        result.killed = true;
        return result;
    }
    enemy.hp = static_cast<int>(remaining);
    result.remaining = enemy.hp;
    result.killed = false;
    return result;
}
