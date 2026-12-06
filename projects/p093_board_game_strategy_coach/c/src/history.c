#include "app.h"

int history_depth(const Game *game) {
    return game->history_len;
}

int replay_one(Game *game) {
    UndoEntry entry;
    Player *player;
    if (game->history_len <= 0) {
        return 0;
    }
    game->history_len -= 1;
    entry = game->history[game->history_len];
    player = game_find(game, entry.pid);
    if (player == NULL) {
        return 1;
    }
    player->coins = entry.coins;
    player->wood = entry.wood;
    player->stone = entry.stone;
    player->vp = entry.vp;
    return 1;
}

void cmd_undo(Game *game, char *tokens[], int ntok, Out *out) {
    int steps = 0;
    int done = 0;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (!arity(ntok, 2)) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!parse_int(tokens[1], 1, 100, &steps)) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (game->history_len == 0) {
        out_add(out, "ERR NO_HISTORY");
        return;
    }
    while (done < steps) {
        int popped = replay_one(game);
        if (!popped) {
            break;
        }
        done += 1;
        game->undos += 1;
    }
    out_format(out, "OK UNDO %d", done);
}
