#include "app.h"

int collect_alive(const Arena *a, Player *out, int max) {
    int n = 0;
    int i = 0;
    if (a == NULL) {
        return 0;
    }
    while (i < a->count && n < max) {
        if (a->players[i].hp > 0) {
            out[n] = a->players[i];
            n += 1;
        }
        i += 1;
    }
    return n;
}

int count_in_zone(const Arena *a) {
    int inside = 0;
    int i = 0;
    if (a == NULL) {
        return 0;
    }
    while (i < a->count) {
        const Player *p = &a->players[i];
        if (p->hp > 0 && p->x < a->zw && p->y < a->zh) {
            inside += 1;
        }
        i += 1;
    }
    return inside;
}

int distinct_squads(const Player *players, int n) {
    int total = 0;
    int i = 0;
    while (i < n) {
        int dup = 0;
        int j = 0;
        while (j < i) {
            if (strcmp(players[i].squad, players[j].squad) == 0) {
                dup = 1;
                break;
            }
            j += 1;
        }
        if (!dup) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int max_weapon(const Player *players, int n) {
    int best = -1;
    int i = 0;
    while (i < n) {
        if (players[i].weapon > best) {
            best = players[i].weapon;
        }
        i += 1;
    }
    return best;
}
