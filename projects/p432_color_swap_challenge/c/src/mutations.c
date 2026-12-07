#include "app.h"

void update_status(Game *game) {
    if (game->cleared >= game->target) {
        game->status = 1;
    } else if (game->moves_left <= 0) {
        game->status = 2;
    } else {
        game->status = 0;
    }
}

static void collapse_and_refill(Game *game, const int *marks, int count) {
    for (int i = 0; i < count; i += 1) {
        game->board[marks[i]] = -1;
    }
    for (int c = 0; c < game->w; c += 1) {
        int write = game->h - 1;
        for (int r = game->h - 1; r >= 0; r -= 1) {
            int value = game->board[r * game->w + c];
            if (value >= 0) {
                game->board[write * game->w + c] = value;
                write -= 1;
            }
        }
        for (int r = write; r >= 0; r -= 1) {
            game->board[r * game->w + c] = next_color(game);
        }
    }
}

void resolve_cascades(Game *game, int *removed, int *gained, int *chain) {
    int marks[MAX_CELLS];
    *removed = 0;
    *gained = 0;
    *chain = 0;
    while (*chain < 100) {
        int count = mark_matches(game->board, game->w, game->h, marks);
        if (count == 0) {
            break;
        }
        *chain += 1;
        *removed += count;
        *gained += count * 100 * (*chain);
        collapse_and_refill(game, marks, count);
    }
    if (*chain > 0) {
        game->cleared += *removed;
        game->score += *gained;
        game->combo = *chain;
        if (*chain > game->max_combo) {
            game->max_combo = *chain;
        }
    }
}

const char *attempt_swap(Game *game, int r1, int c1, int r2, int c2, SwapResult *result) {
    result->ok = false;
    result->code = NULL;
    if (!game->active) {
        return "NOT_INITIALIZED";
    }
    if (game->status == 1) {
        return "WON";
    }
    if (game->status == 2) {
        return "GAME_OVER";
    }
    if (!in_bounds(game, r1, c1) || !in_bounds(game, r2, c2)) {
        return "OUT_OF_BOUNDS";
    }
    if (get_cell(game, r1, c1) == get_cell(game, r2, c2)) {
        return "SAME_COLOR";
    }
    if (abs(r1 - r2) + abs(c1 - c2) != 1) {
        return "NOT_ADJACENT";
    }
    Snapshot before = snapshot_game(game);
    int i1 = cell_index(game, r1, c1);
    int i2 = cell_index(game, r2, c2);
    int temp = game->board[i1];
    game->board[i1] = game->board[i2];
    game->board[i2] = temp;
    int marks[MAX_CELLS];
    if (mark_matches(game->board, game->w, game->h, marks) == 0) {
        temp = game->board[i1];
        game->board[i1] = game->board[i2];
        game->board[i2] = temp;
        return "NO_MATCH";
    }
    push_snapshot(game, &before);
    game->moves_left -= 1;
    resolve_cascades(game, &result->removed, &result->gained, &result->chain);
    update_status(game);
    result->score = game->score;
    result->moves = game->moves_left;
    result->status = game->status;
    result->ok = true;
    return "";
}

const char *paint_cell(Game *game, int r, int c, int color) {
    if (!game->active) {
        return "NOT_INITIALIZED";
    }
    if (game->status == 1) {
        return "WON";
    }
    if (game->status == 2) {
        return "GAME_OVER";
    }
    if (!in_bounds(game, r, c)) {
        return "OUT_OF_BOUNDS";
    }
    if (color < 0 || color >= game->colors) {
        return "BAD_COLOR";
    }
    record_snapshot(game);
    put_cell(game, r, c, color);
    return "";
}
