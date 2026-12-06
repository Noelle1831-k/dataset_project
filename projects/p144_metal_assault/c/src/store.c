#include "app.h"

static Soldier make_soldier(int sid) {
    Soldier s;
    s.id = sid;
    s.hp = 100;
    s.ammo = AMMO_MAX;
    s.tier = 1;
    s.score = 0;
    s.shots = 0;
    s.kills = 0;
    return s;
}

void world_init(World *w, int n, int funds) {
    w->inited = true;
    w->funds = funds;
    w->soldier_count = 0;
    w->enemy_count = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        w->soldiers[i] = make_soldier(i + 1);
        w->soldier_count += 1;
    }
}

void world_reset(World *w) {
    w->inited = false;
    w->funds = 0;
    w->soldier_count = 0;
    w->enemy_count = 0;
}

Soldier *find_soldier(World *w, int sid) {
    int i;
    for (i = 0; i < w->soldier_count; i += 1) {
        if (w->soldiers[i].id == sid) {
            return &w->soldiers[i];
        }
    }
    return NULL;
}

Enemy *find_enemy(World *w, int eid) {
    int i;
    for (i = 0; i < w->enemy_count; i += 1) {
        if (w->enemies[i].id == eid) {
            return &w->enemies[i];
        }
    }
    return NULL;
}

int living_count(const World *w) {
    int alive = 0;
    int i;
    for (i = 0; i < w->enemy_count; i += 1) {
        if (w->enemies[i].alive) {
            alive += 1;
        }
    }
    return alive;
}

int squad_kills(const World *w) {
    int total = 0;
    int i;
    for (i = 0; i < w->soldier_count; i += 1) {
        total += w->soldiers[i].kills;
    }
    return total;
}

int squad_score(const World *w) {
    int total = 0;
    int i;
    for (i = 0; i < w->soldier_count; i += 1) {
        total += w->soldiers[i].score;
    }
    return total;
}

void take_snapshot(const World *w, Snapshot *snap) {
    snap->funds = w->funds;
    snap->soldier_count = w->soldier_count;
    snap->enemy_count = w->enemy_count;
    memcpy(snap->soldiers, w->soldiers, sizeof(Soldier) * (size_t)w->soldier_count);
    memcpy(snap->enemies, w->enemies, sizeof(Enemy) * (size_t)w->enemy_count);
}

void restore_snapshot(World *w, const Snapshot *snap) {
    w->funds = snap->funds;
    w->soldier_count = snap->soldier_count;
    w->enemy_count = snap->enemy_count;
    memcpy(w->soldiers, snap->soldiers, sizeof(Soldier) * (size_t)snap->soldier_count);
    memcpy(w->enemies, snap->enemies, sizeof(Enemy) * (size_t)snap->enemy_count);
}
