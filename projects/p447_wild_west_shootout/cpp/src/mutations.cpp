#include "app.hpp"

using namespace std;

static const char *ERR_NO_INIT = "ERR NO_INIT";
static const char *ERR_ARGS = "ERR ARGS";
static const char *ERR_DOMAIN = "ERR DOMAIN";
static const char *ERR_DUP_ID = "ERR DUP_ID";
static const char *ERR_CAPACITY = "ERR CAPACITY";
static const char *ERR_NOT_FOUND = "ERR NOT_FOUND";
static const char *ERR_ROLE = "ERR ROLE";
static const char *ERR_AMMO = "ERR AMMO";
static const char *ERR_TARGET = "ERR TARGET";

string addCommand(Game &game, History &history, const vector<string> &args) {
    if (!game.active) {
        return ERR_NO_INIT;
    }
    if (args.size() != 5) {
        return ERR_ARGS;
    }
    int ident = 0;
    int hp = 0;
    int ammo = 0;
    int power = 0;
    string role;
    if (!bounded(args[0], 1, 9999, ident)) {
        return ERR_ARGS;
    }
    bool roleOk = parseRole(args[1], role);
    if (!bounded(args[2], 1, 500, hp) || !bounded(args[3], 0, 50, ammo) || !bounded(args[4], 0, 100, power)) {
        return ERR_ARGS;
    }
    if (!roleOk) {
        return ERR_DOMAIN;
    }
    if (game.find(ident) != NULL) {
        return ERR_DUP_ID;
    }
    if (game.count() >= game.capacity) {
        return ERR_CAPACITY;
    }
    history.push(game, "ADD");
    game.insert(Fighter(ident, role, hp, ammo, power));
    return "OK ADD " + to_string(ident);
}

string trainCommand(Game &game, History &history, const vector<string> &args) {
    if (!game.active) {
        return ERR_NO_INIT;
    }
    if (args.size() != 3) {
        return ERR_ARGS;
    }
    int ident = 0;
    int powerDelta = 0;
    int ammoDelta = 0;
    if (!bounded(args[0], 1, 9999, ident) || !bounded(args[1], -100, 100, powerDelta)
        || !bounded(args[2], -100, 100, ammoDelta)) {
        return ERR_ARGS;
    }
    Fighter *fighter = game.find(ident);
    if (fighter == NULL) {
        return ERR_NOT_FOUND;
    }
    history.push(game, "TRAIN");
    fighter->power = max(0, min(100, fighter->power + powerDelta));
    fighter->ammo = max(0, min(50, fighter->ammo + ammoDelta));
    return "OK TRAIN " + to_string(ident) + " " + to_string(fighter->power) + " " + to_string(fighter->ammo);
}

string shootCommand(Game &game, History &history, const vector<string> &args) {
    if (!game.active) {
        return ERR_NO_INIT;
    }
    if (args.size() != 4) {
        return ERR_ARGS;
    }
    int attackerId = 0;
    int targetId = 0;
    int distance = 0;
    string weapon;
    if (!bounded(args[0], 1, 9999, attackerId) || !bounded(args[1], 1, 9999, targetId)) {
        return ERR_ARGS;
    }
    if (!parseWeapon(args[2], weapon) || !bounded(args[3], 1, 40, distance)) {
        return ERR_DOMAIN;
    }
    if (attackerId == targetId) {
        return ERR_TARGET;
    }
    Fighter *attacker = game.find(attackerId);
    Fighter *target = game.find(targetId);
    if (attacker == NULL || target == NULL) {
        return ERR_NOT_FOUND;
    }
    if (attacker->role == "CIVILIAN") {
        return ERR_ROLE;
    }
    WeaponSpec spec = weaponStats(weapon);
    if (attacker->ammo < spec.cost) {
        return ERR_AMMO;
    }

    history.push(game, "SHOOT");
    int oldAmmo = attacker->ammo;
    int oldPower = attacker->power;
    attacker->ammo -= spec.cost;
    int attack = oldPower * 4 + oldAmmo * 3 + spec.accuracyBonus;
    int defense = target->power * 2 + distance * 9 + target->hp / 12;
    bool inRange = distance >= spec.minRange && distance <= spec.maxRange;
    bool isHit = inRange && attack >= defense;
    game.shots += 1;

    if (!isHit) {
        game.misses += 1;
        return "SHOT " + to_string(attackerId) + " " + to_string(targetId) + " " + weapon + " MISS 0 "
            + to_string(target->hp) + " " + to_string(attacker->score);
    }

    game.hits += 1;
    int modeBonus = game.mode == "DUEL" ? 3 : 0;
    int damage = spec.baseDamage + oldPower / 2 + oldAmmo / 4 - distance / 2 - target->power / 6 + modeBonus;
    if (damage < 1) {
        damage = 1;
    }
    target->hp -= damage;
    bool killed = target->hp <= 0;
    int targetHp = target->hp;
    if (targetHp < 0) {
        targetHp = 0;
        target->hp = 0;
    }
    string targetRole = target->role;
    string attackerRole = attacker->role;
    if (killed) {
        game.kills += 1;
    }

    if (targetRole == "CIVILIAN") {
        game.civilianHits += 1;
        attacker->score -= game.mode == "DUEL" ? 20 : 30;
    } else if (attackerRole == "COWBOY" && targetRole == "OUTLAW") {
        attacker->score += killed ? 25 : 5;
    } else if (attackerRole == "OUTLAW" && targetRole == "COWBOY") {
        attacker->score += killed ? 20 : 4;
    } else if (attackerRole == "COWBOY" && targetRole == "COWBOY" && killed) {
        attacker->score -= 10;
    } else if (attackerRole == "OUTLAW" && targetRole == "OUTLAW" && killed) {
        attacker->score -= 5;
    }
    int finalScore = attacker->score;
    if (killed) {
        game.remove(targetId);
    }

    return "SHOT " + to_string(attackerId) + " " + to_string(targetId) + " " + weapon + " HIT "
        + to_string(damage) + " " + to_string(targetHp) + " " + to_string(finalScore);
}
