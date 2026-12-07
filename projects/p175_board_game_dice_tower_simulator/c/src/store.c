#include "app.h"

bool game_init(Game *game, long long seed) {
    game_free(game);
    game->seed = seed;
    game->tier_count = 0;
    game->player_count = 0;
    game->rolls = NULL;
    game->roll_count = 0;
    game->roll_cap = 0;
    game->rolls = (RollRecord *)malloc(sizeof(RollRecord) * 64);
    if (game->rolls == NULL) {
        return false;
    }
    game->roll_cap = 64;
    return true;
}

void game_free(Game *game) {
    if (game->rolls != NULL) {
        free(game->rolls);
        game->rolls = NULL;
    }
    game->roll_count = 0;
    game->roll_cap = 0;
}

Player *game_find(Game *game, int pid) {
    int i = 0;
    while (i < game->player_count) {
        if (game->players[i].pid == pid) {
            return &game->players[i];
        }
        i += 1;
    }
    return NULL;
}

Player *game_add_player(Game *game, int pid, const char *name) {
    Player *player = NULL;
    if (game->player_count >= MAX_PLAYERS) {
        return NULL;
    }
    player = &game->players[game->player_count];
    player->pid = pid;
    strncpy(player->name, name, sizeof(player->name) - 1);
    player->name[sizeof(player->name) - 1] = '\0';
    player->tokens = 0;
    player->score = 0;
    player->rolls = 0;
    game->player_count += 1;
    return player;
}

int game_add_tier(Game *game, int value) {
    if (game->tier_count >= MAX_TIERS) {
        return game->tier_count;
    }
    game->tiers[game->tier_count] = value;
    game->tier_count += 1;
    return game->tier_count;
}

long long game_tier_sum(const Game *game) {
    long long total = 0;
    int i = 0;
    while (i < game->tier_count) {
        total += game->tiers[i];
        i += 1;
    }
    return total;
}

bool game_capacity_ok(const Game *game) {
    return game->player_count < MAX_PLAYERS;
}

bool game_record_roll(Game *game, int pid, int d1, int d2, long long gain) {
    RollRecord *grown = NULL;
    if (game->roll_count >= game->roll_cap) {
        int next_cap = game->roll_cap * 2;
        if (next_cap < 64) {
            next_cap = 64;
        }
        grown = (RollRecord *)realloc(game->rolls, sizeof(RollRecord) * (size_t)next_cap);
        if (grown == NULL) {
            return false;
        }
        game->rolls = grown;
        game->roll_cap = next_cap;
    }
    game->rolls[game->roll_count].pid = pid;
    game->rolls[game->roll_count].d1 = d1;
    game->rolls[game->roll_count].d2 = d2;
    game->rolls[game->roll_count].gain = gain;
    game->roll_count += 1;
    return true;
}

int game_next_die(Game *game) {
    const long long mult = 1103515245LL;
    const long long inc = 12345LL;
    const long long mod = 2147483648LL;
    game->seed = (game->seed * mult + inc) % mod;
    return 1 + (int)(game->seed % 6);
}

void game_snapshot(const Game *game, Snapshot *out) {
    out->seed = game->seed;
    out->tier_count = game->tier_count;
    out->player_count = game->player_count;
    out->roll_count = game->roll_count;
    memcpy(out->tiers, game->tiers, sizeof(int) * (size_t)game->tier_count);
    memcpy(out->players, game->players, sizeof(Player) * (size_t)game->player_count);
}

void game_restore(Game *game, const Snapshot *snap) {
    game->seed = snap->seed;
    game->tier_count = snap->tier_count;
    game->player_count = snap->player_count;
    game->roll_count = snap->roll_count;
    memcpy(game->tiers, snap->tiers, sizeof(int) * (size_t)snap->tier_count);
    memcpy(game->players, snap->players, sizeof(Player) * (size_t)snap->player_count);
}
