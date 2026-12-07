#include "app.hpp"

const WeaponInfo WEAPON_TABLE[3] = {
    {"PISTOL", 20, 1, 60},
    {"RIFLE", 35, 2, 90},
    {"SHOTGUN", 60, 3, 140},
};

const TypeInfo TYPE_TABLE[4] = {
    {"GRUNT", 5, 100},
    {"HEAVY", 0, 250},
    {"SNIPER", 8, 300},
    {"BOSS", 0, 1000},
};

const WeaponInfo *findWeapon(const std::string &name) {
    for (int i = 0; i < 3; ++i) {
        if (WEAPON_TABLE[i].name == name) {
            return &WEAPON_TABLE[i];
        }
    }
    return nullptr;
}

const TypeInfo *findType(const std::string &name) {
    for (int i = 0; i < 4; ++i) {
        if (TYPE_TABLE[i].name == name) {
            return &TYPE_TABLE[i];
        }
    }
    return nullptr;
}

Enemy *findEnemy(App &app, const std::string &id) {
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].id == id) {
            return &app.enemies[i];
        }
    }
    return nullptr;
}

int findIndex(App &app, const std::string &id) {
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int aliveCount(const App &app) {
    int total = 0;
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].alive) {
            total += 1;
        }
    }
    return total;
}

int deadCount(const App &app) {
    return static_cast<int>(app.enemies.size()) - aliveCount(app);
}

int totalThreat(const App &app) {
    int total = 0;
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].alive) {
            total += app.enemies[i].threat;
        }
    }
    return total;
}

bool canSpawn(const App &app) {
    return static_cast<int>(app.enemies.size()) < MAX_ENEMIES;
}

void copyState(const App &app, Snapshot &snap) {
    snap.hp = app.hp;
    snap.maxHp = app.maxHp;
    snap.ammo = app.ammo;
    snap.ammoCap = app.ammoCap;
    snap.armor = app.armor;
    snap.weapon = app.weapon;
    snap.cover = app.cover;
    snap.tick = app.tick;
    snap.score = app.score;
    snap.kills = app.kills;
    snap.shots = app.shots;
    snap.status = app.status;
    snap.enemies = app.enemies;
}

void restoreState(App &app, const Snapshot &snap) {
    app.hp = snap.hp;
    app.maxHp = snap.maxHp;
    app.ammo = snap.ammo;
    app.ammoCap = snap.ammoCap;
    app.armor = snap.armor;
    app.weapon = snap.weapon;
    app.cover = snap.cover;
    app.tick = snap.tick;
    app.score = snap.score;
    app.kills = snap.kills;
    app.shots = snap.shots;
    app.status = snap.status;
    app.enemies = snap.enemies;
}
