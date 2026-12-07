#include "app.h"

int mean_hp(const Unit **units, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < count; i += 1) {
        total += units[i]->hp;
    }
    return total / count;
}

int median_hp(const Unit **units, int count) {
    if (count == 0) {
        return 0;
    }
    int values[MAX_UNITS];
    for (int i = 0; i < count; i += 1) {
        values[i] = units[i]->hp;
    }
    for (int i = 1; i < count; i += 1) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    return values[(count - 1) / 2];
}

const Unit *top_killer(const Arena *arena) {
    const Unit *best = NULL;
    for (int i = 0; i < arena->count; i += 1) {
        const Unit *unit = &arena->units[i];
        if (best == NULL) {
            best = unit;
        } else if (unit->kills > best->kills) {
            best = unit;
        } else if (unit->kills == best->kills && strcmp(unit->uid, best->uid) < 0) {
            best = unit;
        }
    }
    return best;
}

void team_line(const Arena *arena, char team) {
    int alive = 0;
    int hp_total = 0;
    int atk_total = 0;
    for (int i = 0; i < arena->count; i += 1) {
        const Unit *unit = &arena->units[i];
        if (unit->team == team && is_alive(unit)) {
            alive += 1;
            hp_total += unit->hp;
            atk_total += unit->atk;
        }
    }
    printf("TEAM %c %d %d %d\n", team, alive, hp_total, atk_total);
}

void cmd_stats(Arena *arena, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const Unit *living[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < arena->count; i += 1) {
        if (is_alive(&arena->units[i])) {
            living[count] = &arena->units[i];
            count += 1;
        }
    }
    int eliminated = arena->count - count;
    const Unit *killer = top_killer(arena);
    const char *killer_id = "-";
    int killer_kills = 0;
    if (killer != NULL) {
        killer_id = killer->uid;
        killer_kills = killer->kills;
    }
    printf("OK STATS %d %d %d %d %d %s %d\n", count, eliminated,
           arena->damage_total, mean_hp(living, count), median_hp(living, count),
           killer_id, killer_kills);
    team_line(arena, 'A');
    team_line(arena, 'B');
}
