#include "app.h"

Unit *find_unit(Arena *arena, const char *uid) {
    for (int i = 0; i < arena->count; i += 1) {
        if (strcmp(arena->units[i].uid, uid) == 0) {
            return &arena->units[i];
        }
    }
    return NULL;
}

bool is_alive(const Unit *unit) {
    return unit->alive && unit->hp > 0;
}

bool insert_unit(Arena *arena, const Unit *unit) {
    if (find_unit(arena, unit->uid) != NULL) {
        return false;
    }
    if (arena->count >= arena->capacity) {
        return false;
    }
    arena->units[arena->count] = *unit;
    arena->count += 1;
    return true;
}

void arena_reset(Arena *arena, int capacity) {
    arena->capacity = capacity;
    arena->count = 0;
    arena->damage_total = 0;
    arena->initialized = true;
}

void take_snapshot(const Arena *arena, Snapshot *snap) {
    snap->count = arena->count;
    snap->damage_total = arena->damage_total;
    snap->capacity = arena->capacity;
    if (arena->count > 0) {
        memcpy(snap->units, arena->units, sizeof(Unit) * (size_t)arena->count);
    }
}

void apply_snapshot(Arena *arena, const Snapshot *snap) {
    arena->capacity = snap->capacity;
    arena->damage_total = snap->damage_total;
    arena->count = snap->count;
    if (snap->count > 0) {
        memcpy(arena->units, snap->units, sizeof(Unit) * (size_t)snap->count);
    }
}

void cmd_init(Arena *arena, History *history, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int capacity = 0;
    if (!parse_ranged(tokens->text[1], 1, 500, &capacity)) {
        printf("ERR ARG\n");
        return;
    }
    arena_reset(arena, capacity);
    history_clear(history);
    printf("OK INIT %d\n", capacity);
}
