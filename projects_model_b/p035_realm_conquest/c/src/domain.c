#include "common.h"

static int64_t terrain_attack_bonus(const char *training, const char *target) {
    if (strcmp(training, "plain") == 0) {
        if (strcmp(target, "plain") == 0) return 10;
        if (strcmp(target, "forest") == 0) return -5;
        if (strcmp(target, "hills") == 0) return 0;
        return -10;
    }
    if (strcmp(training, "forest") == 0) {
        if (strcmp(target, "plain") == 0) return -10;
        if (strcmp(target, "forest") == 0) return 10;
        if (strcmp(target, "hills") == 0) return 5;
        return 0;
    }
    if (strcmp(training, "hills") == 0) {
        if (strcmp(target, "plain") == 0) return 0;
        if (strcmp(target, "forest") == 0) return 5;
        if (strcmp(target, "hills") == 0) return 10;
        return -5;
    }
    if (strcmp(target, "plain") == 0) return -5;
    if (strcmp(target, "forest") == 0) return 0;
    if (strcmp(target, "hills") == 0) return -5;
    return 10;
}

Realm dom_build_realm(const char *name, int64_t gold, int64_t food,
                      int64_t garrison, const char *terrain) {
    Realm realm;
    memset(&realm, 0, sizeof(realm));
    snprintf(realm.name, NAME_CAP, "%s", name);
    realm.gold = gold;
    realm.food = food;
    realm.garrison = garrison;
    snprintf(realm.terrain, TERRAIN_CAP, "%s", terrain);
    realm.conquered = 0;
    snprintf(realm.status, STATUS_CAP, "%s", "active");
    return realm;
}

Army dom_build_army(const char *ident, const char *realm, int64_t troops,
                    const char *terrain) {
    Army army;
    memset(&army, 0, sizeof(army));
    snprintf(army.ident, NAME_CAP, "%s", ident);
    snprintf(army.realm, NAME_CAP, "%s", realm);
    army.troops = troops;
    snprintf(army.terrain, TERRAIN_CAP, "%s", terrain);
    snprintf(army.status, STATUS_CAP, "%s", "home");
    return army;
}

int64_t dom_attack_power(int64_t troops, const char *training, const char *target) {
    return troops * (100 + terrain_attack_bonus(training, target)) / 100;
}

int64_t dom_defense_power(int64_t garrison, const char *terrain) {
    int64_t bonus = 0;
    if (strcmp(terrain, "forest") == 0) {
        bonus = 15;
    } else if (strcmp(terrain, "hills") == 0) {
        bonus = 25;
    } else if (strcmp(terrain, "marsh") == 0) {
        bonus = 5;
    }
    return garrison * (100 + bonus) / 100;
}

Battle dom_resolve_battle(const Army *army, const Realm *defender) {
    Battle battle;
    memset(&battle, 0, sizeof(battle));
    battle.attack = dom_attack_power(army->troops, army->terrain, defender->terrain);
    battle.defense = dom_defense_power(defender->garrison, defender->terrain);
    if (battle.attack > battle.defense) {
        battle.victory = true;
        battle.losses = defender->garrison / 3 + 1;
        if (battle.losses > army->troops) {
            battle.losses = army->troops;
        }
        battle.survivors = army->troops - battle.losses;
        battle.loot_gold = defender->gold / 4;
        battle.loot_food = defender->food / 4;
        return battle;
    }
    battle.losses = army->troops / 4;
    if (battle.losses < 1) {
        battle.losses = 1;
    }
    if (battle.losses > army->troops) {
        battle.losses = army->troops;
    }
    battle.survivors = army->troops - battle.losses;
    battle.defender_losses = battle.attack * 3 / 1000 + 1;
    if (battle.defender_losses > defender->garrison) {
        battle.defender_losses = defender->garrison;
    }
    return battle;
}

int64_t dom_realm_score(const Realm *realm, int64_t living) {
    return realm->conquered * 1000 + realm->garrison * 2 + realm->gold / 10 +
           realm->food / 20 + living;
}
