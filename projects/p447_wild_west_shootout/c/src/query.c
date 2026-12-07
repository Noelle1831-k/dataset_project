#include "app.h"

int query_living(const Game *game, const Fighter *rows[], int cap) {
    int index = 0;
    int count = 0;
    for (index = 0; index < game->count; index += 1) {
        if (game->fighters[index].hp > 0) {
            if (count < cap) {
                rows[count] = &game->fighters[index];
                count += 1;
            }
        }
    }
    return count;
}

int query_filtered(const Game *game, const char *role, const Fighter *rows[], int cap) {
    int index = 0;
    int count = query_living(game, rows, cap);
    if (role == NULL || role[0] == '\0') {
        return count;
    }
    int kept = 0;
    for (index = 0; index < count; index += 1) {
        if (strcmp(rows[index]->role, role) == 0) {
            rows[kept] = rows[index];
            kept += 1;
        }
    }
    return kept;
}

void query_role_counts(const Game *game, int *cowboys, int *outlaws, int *civilians) {
    int index = 0;
    *cowboys = 0;
    *outlaws = 0;
    *civilians = 0;
    for (index = 0; index < game->count; index += 1) {
        const Fighter *fighter = &game->fighters[index];
        if (fighter->hp <= 0) {
            continue;
        }
        if (strcmp(fighter->role, "COWBOY") == 0) {
            *cowboys += 1;
        } else if (strcmp(fighter->role, "OUTLAW") == 0) {
            *outlaws += 1;
        } else if (strcmp(fighter->role, "CIVILIAN") == 0) {
            *civilians += 1;
        }
    }
}

int query_total_hp(const Game *game) {
    int index = 0;
    int total = 0;
    for (index = 0; index < game->count; index += 1) {
        if (game->fighters[index].hp > 0) {
            total += game->fighters[index].hp;
        }
    }
    return total;
}
