#include "app.h"

Territory make_territory(int index) {
    Territory territory;
    territory.owner = 0;
    territory.garrison = 0;
    territory.level = 0;
    territory.value = 10 + (index * 7) % 20;
    return territory;
}

void init_game(Game *game, int count, int gold) {
    game->n = count;
    game->gold = gold;
    game->turn = 0;
    game->hist_count = 0;
    for (int index = 1; index <= count; index += 1) {
        game->terr[index - 1] = make_territory(index);
    }
    game->terr[0].owner = 1;
    game->terr[0].garrison = 20;
    game->terr[0].value = 30;
}

bool valid_tid(const Game *game, int tid) {
    return tid >= 1 && tid <= game->n;
}

bool adjacent(const Game *game, int left, int right) {
    if (left == right) {
        return false;
    }
    int diff = left - right;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff == 1) {
        return true;
    }
    if (game->n <= 2) {
        return false;
    }
    return (left == 1 && right == game->n) || (right == 1 && left == game->n);
}

void snapshot_of(const Game *game, const char *name, Snapshot *out) {
    out->gold = game->gold;
    out->turn = game->turn;
    strncpy(out->name, name, TOKEN_LEN - 1);
    out->name[TOKEN_LEN - 1] = '\0';
    for (int index = 0; index < game->n; index += 1) {
        out->cells[index] = game->terr[index];
    }
}

void restore(Game *game, const Snapshot *saved) {
    game->gold = saved->gold;
    game->turn = saved->turn;
    for (int index = 0; index < game->n; index += 1) {
        game->terr[index] = saved->cells[index];
    }
}

int owned_count(const Game *game) {
    int total = 0;
    for (int index = 0; index < game->n; index += 1) {
        if (game->terr[index].owner == 1) {
            total += 1;
        }
    }
    return total;
}

int owned_sum(const Game *game, int field) {
    int total = 0;
    for (int index = 0; index < game->n; index += 1) {
        const Territory *territory = &game->terr[index];
        if (territory->owner != 1) {
            continue;
        }
        if (field == 0) {
            total += territory->garrison;
        } else if (field == 1) {
            total += territory->value;
        } else {
            total += territory->level;
        }
    }
    return total;
}
