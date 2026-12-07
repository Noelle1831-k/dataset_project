#include "app.h"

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

const WeaponInfo *find_weapon(const char *name) {
    int pos = 0;
    while (pos < 3) {
        if (strcmp(WEAPON_TABLE[pos].name, name) == 0) {
            return &WEAPON_TABLE[pos];
        }
        pos += 1;
    }
    return NULL;
}

const TypeInfo *find_type(const char *name) {
    int pos = 0;
    while (pos < 4) {
        if (strcmp(TYPE_TABLE[pos].name, name) == 0) {
            return &TYPE_TABLE[pos];
        }
        pos += 1;
    }
    return NULL;
}

Enemy *find_enemy(App *app, const char *id) {
    int pos = 0;
    while (pos < app->enemy_count) {
        if (strcmp(app->enemies[pos].id, id) == 0) {
            return &app->enemies[pos];
        }
        pos += 1;
    }
    return NULL;
}

int find_index(App *app, const char *id) {
    int pos = 0;
    while (pos < app->enemy_count) {
        if (strcmp(app->enemies[pos].id, id) == 0) {
            return pos;
        }
        pos += 1;
    }
    return -1;
}

int alive_count(const App *app) {
    int total = 0;
    int pos = 0;
    while (pos < app->enemy_count) {
        if (app->enemies[pos].alive) {
            total += 1;
        }
        pos += 1;
    }
    return total;
}

int dead_count(const App *app) {
    return app->enemy_count - alive_count(app);
}

int total_threat(const App *app) {
    int total = 0;
    int pos = 0;
    while (pos < app->enemy_count) {
        if (app->enemies[pos].alive) {
            total += app->enemies[pos].threat;
        }
        pos += 1;
    }
    return total;
}

int can_spawn(const App *app) {
    return app->enemy_count < MAX_ENEMIES;
}

void copy_state(const App *app, Snapshot *snap) {
    snap->hp = app->hp;
    snap->max_hp = app->max_hp;
    snap->ammo = app->ammo;
    snap->ammo_cap = app->ammo_cap;
    snap->armor = app->armor;
    strcpy(snap->weapon, app->weapon);
    snap->cover = app->cover;
    snap->tick = app->tick;
    snap->score = app->score;
    snap->kills = app->kills;
    snap->shots = app->shots;
    strcpy(snap->status, app->status);
    snap->enemy_count = app->enemy_count;
    int pos = 0;
    while (pos < app->enemy_count) {
        snap->enemies[pos] = app->enemies[pos];
        pos += 1;
    }
}

void restore_state(App *app, const Snapshot *snap) {
    app->hp = snap->hp;
    app->max_hp = snap->max_hp;
    app->ammo = snap->ammo;
    app->ammo_cap = snap->ammo_cap;
    app->armor = snap->armor;
    strcpy(app->weapon, snap->weapon);
    app->cover = snap->cover;
    app->tick = snap->tick;
    app->score = snap->score;
    app->kills = snap->kills;
    app->shots = snap->shots;
    strcpy(app->status, snap->status);
    app->enemy_count = snap->enemy_count;
    int pos = 0;
    while (pos < snap->enemy_count) {
        app->enemies[pos] = snap->enemies[pos];
        pos += 1;
    }
}
