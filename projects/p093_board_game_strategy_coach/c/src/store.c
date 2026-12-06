#include "app.h"

static const char *ACTION_NAMES[4] = {"BUILD", "TRADE", "RECRUIT", "EXPAND"};

void game_reset(Game *game) {
    int index;
    game->ready = 0;
    game->count = 0;
    game->history_len = 0;
    game->moves = 0;
    game->undos = 0;
    game->sets = 0;
    for (index = 0; index < 4; index += 1) {
        game->action_counts[index] = 0;
    }
}

void game_begin(Game *game, int count) {
    int number;
    game_reset(game);
    for (number = 1; number <= count; number += 1) {
        Player *player = &game->players[number - 1];
        memset(player, 0, sizeof(Player));
        sprintf(player->pid, "P%d", number);
        player->coins = 10;
        player->wood = 2;
        player->stone = 2;
        player->vp = 0;
    }
    game->count = count;
    game->ready = 1;
}

Player *game_find(Game *game, const char *pid) {
    int index;
    for (index = 0; index < game->count; index += 1) {
        if (strcmp(game->players[index].pid, pid) == 0) {
            return &game->players[index];
        }
    }
    return NULL;
}

void game_record(Game *game, const UndoEntry *entry) {
    int index;
    if (game->history_len >= MAX_HISTORY) {
        for (index = 1; index < MAX_HISTORY; index += 1) {
            game->history[index - 1] = game->history[index];
        }
        game->history_len = MAX_HISTORY - 1;
    }
    game->history[game->history_len] = *entry;
    game->history_len += 1;
}

int score_of(const Player *player) {
    return player->vp * 100 + player->coins * 2 + player->wood * 5 + player->stone * 6;
}

int player_field(const Player *player, const char *field, int *out) {
    if (strcmp(field, "coins") == 0) {
        *out = player->coins;
        return 1;
    }
    if (strcmp(field, "wood") == 0) {
        *out = player->wood;
        return 1;
    }
    if (strcmp(field, "stone") == 0) {
        *out = player->stone;
        return 1;
    }
    if (strcmp(field, "vp") == 0) {
        *out = player->vp;
        return 1;
    }
    if (strcmp(field, "score") == 0) {
        *out = score_of(player);
        return 1;
    }
    return 0;
}

const char *action_name(int index) {
    if (index < 0 || index > 3) {
        return "";
    }
    return ACTION_NAMES[index];
}

int action_index(const char *name) {
    int index;
    for (index = 0; index < 4; index += 1) {
        if (strcmp(name, ACTION_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int is_field(const char *name) {
    return strcmp(name, "coins") == 0 || strcmp(name, "wood") == 0 ||
           strcmp(name, "stone") == 0 || strcmp(name, "vp") == 0;
}

int is_action(const char *name) {
    return action_index(name) >= 0;
}
