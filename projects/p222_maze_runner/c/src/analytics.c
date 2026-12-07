#include "app.h"

int average_ticks(const Game *game) {
    if (game->level < 1) {
        return 0;
    }
    return game->tot_ticks / game->level;
}

void cmd_stats(const Game *game, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 0) {
        out_append(out, "ERR ARGS");
        return;
    }
    out_append(out, "STATS ");
    out_append_int(out, game->level);
    out_append(out, " ");
    out_append_int(out, game->score);
    out_append(out, " ");
    out_append_int(out, game->tot_ticks);
    out_append(out, " ");
    out_append_int(out, game->tot_moves);
    out_append(out, " ");
    out_append_int(out, game->tot_blocked);
    out_append(out, " ");
    out_append_int(out, game->tot_stars);
    out_append(out, " ");
    out_append_int(out, game_count_stars(game));
    out_append(out, " ");
    out_append_int(out, average_ticks(game));
}
