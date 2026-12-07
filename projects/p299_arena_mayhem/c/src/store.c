#include "app.h"

typedef struct {
    const char *name;
    int range;
    int damage;
} WeaponSpec;

static const WeaponSpec WEAPONS[] = {
    {"PISTOL", 2, 10},
    {"RIFLE", 3, 20},
    {"SHOTGUN", 1, 35},
    {"SNIPER", 6, 40},
};

static const int WEAPON_COUNT = 4;

int is_weapon_name(const char *name) {
    int i = 0;
    while (i < WEAPON_COUNT) {
        if (strcmp(name, WEAPONS[i].name) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int weapon_range(const char *name) {
    int i = 0;
    while (i < WEAPON_COUNT) {
        if (strcmp(name, WEAPONS[i].name) == 0) {
            return WEAPONS[i].range;
        }
        i += 1;
    }
    return 0;
}

int weapon_damage(const char *name) {
    int i = 0;
    while (i < WEAPON_COUNT) {
        if (strcmp(name, WEAPONS[i].name) == 0) {
            return WEAPONS[i].damage;
        }
        i += 1;
    }
    return 0;
}

int manhattan(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

void arena_init(Arena *arena) {
    memset(arena, 0, sizeof(Arena));
    arena->ready = 0;
}

void arena_reset(Arena *arena, int width, int height) {
    memset(arena, 0, sizeof(Arena));
    arena->ready = 1;
    arena->width = width;
    arena->height = height;
}

Fighter *arena_find(Arena *arena, const char *fid) {
    int i = 0;
    while (i < arena->count) {
        if (strcmp(arena->fighters[i].id, fid) == 0) {
            return &arena->fighters[i];
        }
        i += 1;
    }
    return NULL;
}

int arena_alive_count(const Arena *arena) {
    int count = 0;
    int i = 0;
    while (i < arena->count) {
        if (arena->fighters[i].alive) {
            count += 1;
        }
        i += 1;
    }
    return count;
}

int arena_sum_hp(const Arena *arena) {
    int total = 0;
    int i = 0;
    while (i < arena->count) {
        if (arena->fighters[i].alive) {
            total += arena->fighters[i].hp;
        }
        i += 1;
    }
    return total;
}

int arena_sum_armor(const Arena *arena) {
    int total = 0;
    int i = 0;
    while (i < arena->count) {
        if (arena->fighters[i].alive) {
            total += arena->fighters[i].armor;
        }
        i += 1;
    }
    return total;
}

void arena_add(Arena *arena, const char *fid, int x, int y) {
    if (arena->count >= MAX_FIGHTERS) {
        return;
    }
    Fighter *fighter = &arena->fighters[arena->count];
    memset(fighter, 0, sizeof(Fighter));
    snprintf(fighter->id, sizeof(fighter->id), "%s", fid);
    fighter->x = x;
    fighter->y = y;
    fighter->hp = START_HP;
    fighter->alive = 1;
    snprintf(fighter->weapon, sizeof(fighter->weapon), "PISTOL");
    arena->count += 1;
}

void arena_snapshot(const Arena *arena, Snapshot *snap) {
    snap->width = arena->width;
    snap->height = arena->height;
    snap->tick = arena->tick;
    snap->moves = arena->moves;
    snap->attacks = arena->attacks;
    snap->pickups = arena->pickups;
    snap->damage = arena->damage;
    snap->kills = arena->kills;
    snap->count = arena->count;
    memcpy(snap->fighters, arena->fighters, sizeof(Fighter) * (size_t)arena->count);
}

void arena_restore(Arena *arena, const Snapshot *snap) {
    arena->width = snap->width;
    arena->height = snap->height;
    arena->tick = snap->tick;
    arena->moves = snap->moves;
    arena->attacks = snap->attacks;
    arena->pickups = snap->pickups;
    arena->damage = snap->damage;
    arena->kills = snap->kills;
    arena->count = snap->count;
    memcpy(arena->fighters, snap->fighters, sizeof(Fighter) * (size_t)snap->count);
}

void history_init(History *history) {
    int i = 0;
    while (i < HISTORY_LIMIT) {
        history->items[i] = NULL;
        i += 1;
    }
    history->depth = 0;
}

void history_clear(History *history) {
    int i = 0;
    while (i < history->depth) {
        free(history->items[i]);
        history->items[i] = NULL;
        i += 1;
    }
    history->depth = 0;
}

void history_push(History *history, const Arena *arena) {
    Snapshot *snap = NULL;
    if (history->depth >= HISTORY_LIMIT) {
        free(history->items[0]);
        int i = 1;
        while (i < HISTORY_LIMIT) {
            history->items[i - 1] = history->items[i];
            i += 1;
        }
        history->items[HISTORY_LIMIT - 1] = NULL;
        history->depth = HISTORY_LIMIT - 1;
    }
    snap = (Snapshot *)malloc(sizeof(Snapshot));
    if (snap == NULL) {
        return;
    }
    arena_snapshot(arena, snap);
    history->items[history->depth] = snap;
    history->depth += 1;
}

int history_undo(History *history, Arena *arena, int n) {
    int step = 0;
    if (n < 1 || n > MAX_UNDO || history->depth < n) {
        return 0;
    }
    while (step < n) {
        Snapshot *snap = NULL;
        history->depth -= 1;
        snap = history->items[history->depth];
        history->items[history->depth] = NULL;
        if (snap != NULL) {
            arena_restore(arena, snap);
            free(snap);
        }
        step += 1;
    }
    return 1;
}
