#include "app.h"

void history_push(Game *game)
{
    if (game->hist.len >= MAX_UNDO) {
        for (int i = 1; i < MAX_UNDO; i += 1) {
            game->hist.snapshots[i - 1] = game->hist.snapshots[i];
        }
        game->hist.len = MAX_UNDO - 1;
    }
    game->hist.snapshots[game->hist.len] = game->cur;
    game->hist.len += 1;
}

int history_depth(const Game *game)
{
    return game->hist.len;
}

void history_clear(Game *game)
{
    game->hist.len = 0;
}

void history_undo(Game *game, OutBuf *out)
{
    if (!game->cur.inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    if (game->hist.len == 0) {
        out_emit(out, err_line("NO_UNDO"));
        return;
    }
    game->cur = game->hist.snapshots[game->hist.len - 1];
    game->hist.len -= 1;
    out_format(out, "OK UNDO %d", game->hist.len);
}
