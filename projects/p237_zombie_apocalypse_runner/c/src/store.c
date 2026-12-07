#include "app.h"

static const char *CHAR_NAMES[4] = {"RUNNER", "SNIPER", "TANK", "SCOUT"};
static const int CHAR_STATS[4][4] = {
    {80, 120, 6, 2},
    {70, 90, 12, 1},
    {140, 70, 5, 5},
    {60, 110, 7, 3}
};

int lookup_char(const char *name, int stats[4]) {
    int i = 0;
    while (i < 4) {
        if (strcmp(name, CHAR_NAMES[i]) == 0) {
            int k = 0;
            while (k < 4) {
                stats[k] = CHAR_STATS[i][k];
                k += 1;
            }
            return 1;
        }
        i += 1;
    }
    return 0;
}

void world_init(World *w) {
    int z = 0;
    w->tick = 0;
    w->escaped = 0;
    w->count = 0;
    w->snap_count = 0;
    while (z < ZONE_COUNT) {
        w->threat[z] = (z * 3) % 7 + 2;
        z += 1;
    }
}

const char *survivor_status(const Survivor *s) {
    return s->alive != 0 ? "ALIVE" : "DOWN";
}

int survivor_take_damage(Survivor *s, int amount) {
    if (amount <= 0 || s->alive == 0) {
        return 0;
    }
    s->hp -= amount;
    if (s->hp <= 0) {
        s->hp = 0;
        s->alive = 0;
    }
    return amount;
}

void survivor_heal(Survivor *s, int amount) {
    if (amount <= 0) {
        return;
    }
    if (s->hp + amount > s->max_hp) {
        s->hp = s->max_hp;
    } else {
        s->hp += amount;
    }
}

int survivor_spend(Survivor *s, int amount, const char **err) {
    if (s->stam < amount) {
        *err = "STAM";
        return 0;
    }
    s->stam -= amount;
    return 1;
}

void survivor_regen(Survivor *s, int amount) {
    if (s->stam + amount > s->max_stam) {
        s->stam = s->max_stam;
    } else {
        s->stam += amount;
    }
}

int world_alive_count(const World *w) {
    int total = 0;
    int i = 0;
    while (i < w->count) {
        if (w->survivors[i].alive != 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int world_total_score(const World *w) {
    int total = 0;
    int i = 0;
    while (i < w->count) {
        total += w->survivors[i].score;
        i += 1;
    }
    return total;
}

Survivor *world_create(World *w, const char *sid, const char *kind, int zone,
                       const char **err) {
    Survivor *s = NULL;
    int stats[4] = {0, 0, 0, 0};
    int i = 0;
    while (i < w->count) {
        if (strcmp(w->survivors[i].sid, sid) == 0) {
            *err = "DUP";
            return NULL;
        }
        i += 1;
    }
    if (w->count >= MAX_SURVIVORS) {
        *err = "CAP";
        return NULL;
    }
    lookup_char(kind, stats);
    s = &w->survivors[w->count];
    memset(s, 0, sizeof(Survivor));
    strcpy(s->sid, sid);
    strcpy(s->char_name, kind);
    s->zone = zone;
    s->hp = stats[0];
    s->max_hp = stats[0];
    s->stam = stats[1];
    s->max_stam = stats[1];
    s->atk = stats[2];
    s->deff = stats[3];
    s->supply = 0;
    s->score = 0;
    s->alive = 1;
    w->count += 1;
    return s;
}

Survivor *world_find(World *w, const char *sid, const char **err) {
    int i = 0;
    while (i < w->count) {
        if (strcmp(w->survivors[i].sid, sid) == 0) {
            return &w->survivors[i];
        }
        i += 1;
    }
    *err = "NOID";
    return NULL;
}

int world_remove(World *w, const char *sid, Survivor *removed, const char **err) {
    int pos = -1;
    int i = 0;
    while (i < w->count) {
        if (strcmp(w->survivors[i].sid, sid) == 0) {
            pos = i;
            break;
        }
        i += 1;
    }
    if (pos < 0) {
        *err = "NOID";
        return 0;
    }
    if (removed != NULL) {
        *removed = w->survivors[pos];
    }
    for (i = pos; i + 1 < w->count; ++i) {
        w->survivors[i] = w->survivors[i + 1];
    }
    w->count -= 1;
    return 1;
}
