#include "app.h"

#define STAR_POINTS 10
#define BONUS_BASE 100
#define BONUS_STEP 2

static bool move_blocked(const Game *game, int nr, int nc) {
    if (nr < 0 || nc < 0 || nr >= game->rows || nc >= game->cols) {
        return true;
    }
    return game_cell(game, nr, nc) == CELL_WALL;
}

void cmd_init(Game *game, History *history, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 2) {
        out_append(out, "ERR ARGS");
        return;
    }
    int rows = 0;
    int cols = 0;
    if (!parse_pair(tokens, &rows, &cols)) {
        out_append(out, "ERR ARGS");
        return;
    }
    if (rows < 1 || cols < 1 || rows > MAX_DIM || cols > MAX_DIM) {
        out_append(out, "ERR RANGE");
        return;
    }
    game->inited = true;
    game->level = 1;
    game->score = 0;
    game->tot_ticks = 0;
    game->tot_moves = 0;
    game->tot_blocked = 0;
    game->tot_stars = 0;
    game_reset_level(game, rows, cols);
    history_clear(history);
    out_append(out, "INIT ");
    out_append_int(out, rows);
    out_append(out, " ");
    out_append_int(out, cols);
    out_append(out, " ");
    out_append_int(out, rows - 1);
    out_append(out, " ");
    out_append_int(out, cols - 1);
}

void cmd_set(Game *game, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 3) {
        out_append(out, "ERR ARGS");
        return;
    }
    int r = 0;
    int c = 0;
    if (!parse_int_token(tokens->items[0], &r) || !parse_int_token(tokens->items[1], &c)) {
        out_append(out, "ERR ARGS");
        return;
    }
    int kind = parse_cell_type(tokens->items[2]);
    if (kind < 0) {
        out_append(out, "ERR TYPE");
        return;
    }
    if (r < 0 || c < 0 || r >= game->rows || c >= game->cols) {
        out_append(out, "ERR RANGE");
        return;
    }
    game_put(game, r, c, kind);
    out_append(out, "OK ");
    out_append_int(out, r);
    out_append(out, " ");
    out_append_int(out, c);
    out_append(out, " ");
    out_append_int(out, kind);
}

void cmd_move(Game *game, History *history, const Tokens *tokens, char *out) {
    out_clear(out);
    if (game->completed) {
        out_append(out, "ERR STATE");
        return;
    }
    if (tokens->count != 1) {
        out_append(out, "ERR ARGS");
        return;
    }
    int dr = 0;
    int dc = 0;
    if (!parse_dir(tokens->items[0], &dr, &dc)) {
        out_append(out, "ERR DIR");
        return;
    }
    int nr = game->pr + dr;
    int nc = game->pc + dc;
    game->ticks += 1;
    game->tot_ticks += 1;
    if (move_blocked(game, nr, nc)) {
        game->blocked += 1;
        game->tot_blocked += 1;
        history_record(history, game, -1, -1, -1);
        out_append(out, "BLOCKED ");
        out_append_int(out, game->blocked);
        return;
    }
    int prior = game_cell(game, nr, nc);
    history_record(history, game, nr, nc, prior);
    game->pr = nr;
    game->pc = nc;
    game->moves += 1;
    game->tot_moves += 1;
    if (prior == CELL_STAR) {
        game->score += STAR_POINTS;
        game->stars += 1;
        game->tot_stars += 1;
        game_put(game, nr, nc, CELL_OPEN);
    }
    if (prior == CELL_EXIT) {
        game->completed = true;
        int bonus = BONUS_BASE - BONUS_STEP * game->ticks;
        if (bonus < 0) {
            bonus = 0;
        }
        game->score += bonus;
        out_append(out, "WIN ");
        out_append_int(out, nr);
        out_append(out, " ");
        out_append_int(out, nc);
        out_append(out, " ");
        out_append_int(out, game->score);
        out_append(out, " ");
        out_append_int(out, game->ticks);
        return;
    }
    out_append(out, "MOVE ");
    out_append_int(out, nr);
    out_append(out, " ");
    out_append_int(out, nc);
    out_append(out, " ");
    out_append_int(out, game->score);
}

void cmd_next(Game *game, History *history, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 0) {
        out_append(out, "ERR ARGS");
        return;
    }
    if (!game->completed) {
        out_append(out, "ERR STATE");
        return;
    }
    game->level += 1;
    int rows = game->rows + 1;
    int cols = game->cols + 1;
    if (rows > MAX_DIM) {
        rows = MAX_DIM;
    }
    if (cols > MAX_DIM) {
        cols = MAX_DIM;
    }
    game_reset_level(game, rows, cols);
    history_clear(history);
    out_append(out, "NEXT ");
    out_append_int(out, game->level);
    out_append(out, " ");
    out_append_int(out, rows);
    out_append(out, " ");
    out_append_int(out, cols);
}
