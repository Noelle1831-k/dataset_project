#include "app.h"

void game_ctor(Game *game) {
    game->ready = false;
    game->count = 0;
    game->tick = 0;
    game->empire_count = 0;
    game->history_count = 0;
}

void game_reset(Game *game, int size) {
    game->ready = true;
    game->count = size;
    game->tick = 0;
    game->empire_count = 0;
    for (int i = 0; i < MAX_EMPIRES; ++i) {
        game->empires[i].name[0] = '\0';
        game->empires[i].gold = 0;
    }
    for (int i = 0; i < size; ++i) {
        int code = (i * 13 + 5) % 100;
        int kind = 4;
        if (code < 40) {
            kind = 0;
        } else if (code < 65) {
            kind = 1;
        } else if (code < 82) {
            kind = 2;
        } else if (code < 94) {
            kind = 3;
        }
        Territory *terr = &game->territories[i];
        terr->tid = i + 1;
        terr->terrain = kind;
        terr->owner = NEUTRAL;
        terr->troops = 4 + (i * 11 + 7) % 23;
        terr->income = 2 + (i * 3 + 1) % 7;
        terr->defense = defense_bonus(kind);
        terr->neighbor_count = 0;
    }
    if (size >= 2) {
        for (int i = 0; i < size; ++i) {
            int links[3];
            links[0] = (i + 1) % size;
            links[1] = (i - 1 + size) % size;
            links[2] = (i * 3 + 1) % size;
            int count = 0;
            for (int a = 0; a < 3; ++a) {
                if (links[a] == i) {
                    continue;
                }
                bool seen = false;
                for (int b = 0; b < count; ++b) {
                    if (links[a] == game->territories[i].neighbors[b]) {
                        seen = true;
                    }
                }
                if (!seen) {
                    game->territories[i].neighbors[count] = links[a];
                    count += 1;
                }
            }
            game->territories[i].neighbor_count = count;
        }
    }
}

int find_empire(const Game *game, const char *name) {
    for (int i = 0; i < game->empire_count; ++i) {
        if (game->empires[i].name[0] == '\0') {
            continue;
        }
        if (strcmp(game->empires[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int create_empire(Game *game, const char *name) {
    if (game->empire_count >= MAX_EMPIRES) {
        return -1;
    }
    int slot = game->empire_count;
    strncpy(game->empires[slot].name, name, 15);
    game->empires[slot].name[15] = '\0';
    game->empires[slot].gold = 20;
    game->empire_count += 1;
    return slot;
}

int owned_count(const Game *game, int owner) {
    int total = 0;
    for (int i = 0; i < game->count; ++i) {
        if (game->territories[i].owner == owner) {
            total += 1;
        }
    }
    return total;
}

int owned_troops(const Game *game, int owner) {
    int total = 0;
    for (int i = 0; i < game->count; ++i) {
        if (game->territories[i].owner == owner) {
            total += game->territories[i].troops;
        }
    }
    return total;
}

int owned_income(const Game *game, int owner) {
    int total = 0;
    for (int i = 0; i < game->count; ++i) {
        if (game->territories[i].owner == owner) {
            total += game->territories[i].income;
        }
    }
    return total;
}

bool adjacent(const Game *game, int from_tid, int to_tid) {
    const Territory *source = &game->territories[from_tid - 1];
    for (int i = 0; i < source->neighbor_count; ++i) {
        if (source->neighbors[i] == to_tid - 1) {
            return true;
        }
    }
    return false;
}
