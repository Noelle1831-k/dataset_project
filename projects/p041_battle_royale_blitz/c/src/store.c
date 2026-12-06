#include "app.h"

void player_init(Player *p, const char *id, int x, int y, int hp, const char *squad) {
    memset(p, 0, sizeof(Player));
    strcpy(p->id, id);
    strcpy(p->squad, squad);
    p->x = x;
    p->y = y;
    p->hp = hp;
    p->kills = 0;
    p->weapon = 0;
    p->vest = 0;
}

Arena *arena_create(int n) {
    Arena *a = (Arena *)calloc(1, sizeof(Arena));
    if (a == NULL) {
        return NULL;
    }
    a->n = n;
    a->zw = n;
    a->zh = n;
    a->count = 0;
    a->hist_count = 0;
    a->kills = 0;
    a->turns = 0;
    return a;
}

void arena_destroy(Arena *a) {
    if (a == NULL) {
        return;
    }
    int i = 0;
    while (i < a->hist_count) {
        free(a->hist[i].players);
        a->hist[i].players = NULL;
        i += 1;
    }
    free(a);
}

bool in_bounds(const Arena *a, int x, int y) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (x >= a->n || y >= a->n) {
        return false;
    }
    return true;
}

bool in_zone(const Arena *a, int x, int y) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (x >= a->zw || y >= a->zh) {
        return false;
    }
    return true;
}

int clamp_int(int v, int lo, int hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

Player *find_player(Arena *a, const char *id) {
    int i = 0;
    while (i < a->count) {
        if (strcmp(a->players[i].id, id) == 0) {
            return &a->players[i];
        }
        i += 1;
    }
    return NULL;
}

int count_alive(const Arena *a) {
    int total = 0;
    int i = 0;
    while (i < a->count) {
        if (a->players[i].hp > 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

static void remove_at(Arena *a, int idx) {
    int i = idx;
    while (i + 1 < a->count) {
        a->players[i] = a->players[i + 1];
        i += 1;
    }
    a->count -= 1;
}

bool remove_player(Arena *a, const char *id) {
    int i = 0;
    while (i < a->count) {
        if (strcmp(a->players[i].id, id) == 0) {
            remove_at(a, i);
            return true;
        }
        i += 1;
    }
    return false;
}

int chebyshev(const Player *p, const Player *q) {
    int dx = p->x - q->x;
    int dy = p->y - q->y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    if (dx > dy) {
        return dx;
    }
    return dy;
}

int zone_damage(Arena *a, int dmg) {
    int removed = 0;
    int i = 0;
    while (i < a->count) {
        Player *p = &a->players[i];
        if (!in_zone(a, p->x, p->y)) {
            p->hp -= dmg;
            if (p->hp < 0) {
                p->hp = 0;
            }
            if (p->hp == 0) {
                remove_at(a, i);
                removed += 1;
                continue;
            }
        }
        i += 1;
    }
    return removed;
}
