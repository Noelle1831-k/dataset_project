#include "common.hpp"

using namespace std;

namespace engine {

bool Player::alive() const {
    return hp > 0;
}

string Enemy::state_word() const {
    return active ? "active" : "down";
}

const vector<string> &dom_kinds() {
    static const vector<string> kinds = {"grunt", "brute", "stalker"};
    return kinds;
}

const vector<string> &dom_weapons() {
    static const vector<string> weapons = {"pistol", "rifle", "smg", "shotgun"};
    return weapons;
}

const vector<string> &dom_supplies() {
    static const vector<string> supplies = {"medkit", "ammo", "armor"};
    return supplies;
}

const Weapon &dom_weapon(const string &key) {
    static const Weapon pistol{1, 2, 3};
    static const Weapon rifle{3, 4, 5};
    static const Weapon smg{2, 3, 2};
    static const Weapon shotgun{4, 5, 1};
    if (key == "rifle") {
        return rifle;
    }
    if (key == "smg") {
        return smg;
    }
    if (key == "shotgun") {
        return shotgun;
    }
    return pistol;
}

int dom_supply_price(const string &kind) {
    if (kind == "medkit") {
        return 12;
    }
    if (kind == "ammo") {
        return 4;
    }
    return 9;
}

string dom_supply_field(const string &kind, int &cap) {
    if (kind == "medkit") {
        cap = HP_CAP;
        return "hp";
    }
    if (kind == "ammo") {
        cap = AMMO_CAP;
        return "ammo";
    }
    cap = ARMOR_CAP;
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

Enemy dom_build_enemy(const string &ident, const string &kind, int hp,
                      int threat, int sector, int tick) {
    Enemy enemy;
    enemy.ident = ident;
    enemy.kind = kind;
    enemy.hp = hp;
    enemy.max_hp = hp;
    enemy.threat = threat;
    enemy.sector = sector;
    enemy.active = true;
    enemy.spawned_tick = tick;
    return enemy;
}

int dom_current_wave(const Player &player, int kills) {
    int wave = player.base_wave + kills / 4;
    return wave > 20 ? 20 : wave;
}

}  // namespace engine
