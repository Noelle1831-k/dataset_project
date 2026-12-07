#include "common.h"

static const char *const DOM_KINDS[] = {"grunt", "brute", "stalker"};
static const char *const DOM_WEAPONS[] = {"pistol", "rifle", "smg", "shotgun"};
static const char *const DOM_SUPPLIES[] = {"medkit", "ammo", "armor"};

bool dom_kind_ok(const char *kind) {
    return lex_choice(kind, DOM_KINDS, 3);
}

bool dom_weapon_ok(const char *weapon) {
    return lex_choice(weapon, DOM_WEAPONS, 4);
}

bool dom_supply_ok(const char *kind) {
    return lex_choice(kind, DOM_SUPPLIES, 3);
}

const Weapon *dom_weapon(const char *key) {
    static const Weapon pistol = {1, 2, 3};
    static const Weapon rifle = {3, 4, 5};
    static const Weapon smg = {2, 3, 2};
    static const Weapon shotgun = {4, 5, 1};
    if (strcmp(key, "rifle") == 0) {
        return &rifle;
    }
    if (strcmp(key, "smg") == 0) {
        return &smg;
    }
    if (strcmp(key, "shotgun") == 0) {
        return &shotgun;
    }
    return &pistol;
}

int dom_supply_price(const char *kind) {
    if (strcmp(kind, "medkit") == 0) {
        return 12;
    }
    if (strcmp(kind, "ammo") == 0) {
        return 4;
    }
    return 9;
}

const char *dom_supply_field(const char *kind, int *cap) {
    if (strcmp(kind, "medkit") == 0) {
        *cap = HP_CAP;
        return "hp";
    }
    if (strcmp(kind, "ammo") == 0) {
        *cap = AMMO_CAP;
        return "ammo";
    }
    *cap = ARMOR_CAP;
    return "armor";
}

Player dom_build_player(int hp, int ammo, int armor, int sector, int wave) {
    Player player;
    player.hp = hp;
    player.ammo = ammo;
    player.armor = armor;
    player.sector = sector;
    player.base_wave = wave;
    return player;
}

Enemy dom_build_enemy(const char *ident, const char *kind, int hp, int threat,
                      int sector, int tick) {
    Enemy enemy;
    memset(&enemy, 0, sizeof(enemy));
    snprintf(enemy.ident, sizeof(enemy.ident), "%s", ident);
    snprintf(enemy.kind, sizeof(enemy.kind), "%s", kind);
    enemy.hp = hp;
    enemy.max_hp = hp;
    enemy.threat = threat;
    enemy.sector = sector;
    enemy.active = true;
    enemy.spawned_tick = tick;
    return enemy;
}

bool dom_alive(const Player *player) {
    return player->hp > 0;
}

const char *dom_enemy_state(const Enemy *enemy) {
    return enemy->active ? "active" : "down";
}

int dom_current_wave(const Player *player, int kills) {
    int wave = player->base_wave + kills / 4;
    return wave > 20 ? 20 : wave;
}
