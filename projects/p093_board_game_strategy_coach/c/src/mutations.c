#include "app.h"

static void capture(const Player *player, int kind, UndoEntry *entry) {
    entry->kind = kind;
    strcpy(entry->pid, player->pid);
    entry->coins = player->coins;
    entry->wood = player->wood;
    entry->stone = player->stone;
    entry->vp = player->vp;
}

void cmd_init(Game *game, char *tokens[], int ntok, Out *out) {
    int count = 0;
    if (!arity(ntok, 2)) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!parse_int(tokens[1], 1, 8, &count)) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (game->ready) {
        out_add(out, "ERR STATE");
        return;
    }
    game_begin(game, count);
    out_format(out, "OK INIT %d", count);
}

void cmd_set(Game *game, char *tokens[], int ntok, Out *out) {
    char pid[MAX_PID];
    char *field;
    int value = 0;
    int valid;
    Player *player;
    UndoEntry entry;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (!arity(ntok, 4)) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!parse_pid(tokens[1], pid)) {
        out_add(out, "ERR ARGS");
        return;
    }
    lower_token(tokens[2]);
    field = tokens[2];
    valid = parse_int(tokens[3], 0, 1000, &value);
    player = game_find(game, pid);
    if (player == NULL) {
        out_add(out, "ERR NO_PLAYER");
        return;
    }
    if (!is_field(field)) {
        out_add(out, "ERR BAD_FIELD");
        return;
    }
    if (!valid) {
        out_add(out, "ERR RANGE");
        return;
    }
    capture(player, 0, &entry);
    game_record(game, &entry);
    if (strcmp(field, "coins") == 0) {
        player->coins = value;
    } else if (strcmp(field, "wood") == 0) {
        player->wood = value;
    } else if (strcmp(field, "stone") == 0) {
        player->stone = value;
    } else {
        player->vp = value;
    }
    game->sets += 1;
    out_format(out, "OK SET %s %s %d", pid, field, value);
}

int affordable(const Player *player, const char *action) {
    if (strcmp(action, "BUILD") == 0) {
        return player->wood < player->stone ? player->wood : player->stone;
    }
    if (strcmp(action, "TRADE") == 0) {
        return player->coins / 2;
    }
    if (strcmp(action, "RECRUIT") == 0) {
        return player->coins / 3;
    }
    if (strcmp(action, "EXPAND") == 0) {
        int by_coins = player->coins / 4;
        return by_coins < player->wood ? by_coins : player->wood;
    }
    return 0;
}

int can_pay(const Player *player, const char *action, int amount) {
    if (amount <= 0) {
        return 0;
    }
    return affordable(player, action) >= amount;
}

void apply_action(Player *player, const char *action, int amount) {
    if (strcmp(action, "BUILD") == 0) {
        player->wood -= amount;
        player->stone -= amount;
        player->vp += amount * 2;
    } else if (strcmp(action, "TRADE") == 0) {
        player->coins -= amount * 2;
        player->wood += amount;
        player->stone += amount;
    } else if (strcmp(action, "RECRUIT") == 0) {
        player->coins -= amount * 3;
        player->vp += amount;
    } else if (strcmp(action, "EXPAND") == 0) {
        player->coins -= amount * 4;
        player->wood -= amount;
        player->vp += amount * 5;
    }
}

void cmd_move(Game *game, char *tokens[], int ntok, Out *out) {
    char pid[MAX_PID];
    char *action;
    int amount = 0;
    int valid;
    Player *player;
    UndoEntry entry;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (!arity(ntok, 4)) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!parse_pid(tokens[1], pid)) {
        out_add(out, "ERR ARGS");
        return;
    }
    upper_token(tokens[2]);
    action = tokens[2];
    valid = parse_int(tokens[3], 1, 20, &amount);
    player = game_find(game, pid);
    if (player == NULL) {
        out_add(out, "ERR NO_PLAYER");
        return;
    }
    if (!is_action(action)) {
        out_add(out, "ERR BAD_ACTION");
        return;
    }
    if (!valid) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (!can_pay(player, action, amount)) {
        out_add(out, "ERR INSUFFICIENT");
        return;
    }
    capture(player, 1, &entry);
    game_record(game, &entry);
    apply_action(player, action, amount);
    game->moves += 1;
    game->action_counts[action_index(action)] += 1;
    out_format(out, "OK MOVE %s %s %d %d %d %d %d", pid, action, amount,
               player->vp, player->coins, player->wood, player->stone);
}
