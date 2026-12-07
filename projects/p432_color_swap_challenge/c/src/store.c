#include "app.h"

void reset_game(Game *game, int w, int h, int colors, int seed, int moves, int target) {
    memset(game, 0, sizeof(Game));
    game->active = true;
    game->w = w;
    game->h = h;
    game->colors = colors;
    game->seed = seed;
    game->moves_left = moves;
    game->target = target;
    game->status = 0;
    for (int r = 0; r < game->h; r += 1) {
        for (int c = 0; c < game->w; c += 1) {
            int value = next_color(game);
            int guard = 0;
            while (guard < game->colors) {
                bool left_bad = c >= 2 && get_cell(game, r, c - 1) == value &&
                    get_cell(game, r, c - 2) == value;
                bool up_bad = r >= 2 && get_cell(game, r - 1, c) == value &&
                    get_cell(game, r - 2, c) == value;
                if (!left_bad && !up_bad) {
                    break;
                }
                value = (value + 1) % game->colors;
                guard += 1;
            }
            put_cell(game, r, c, value);
        }
    }
}

int cell_index(const Game *game, int r, int c) {
    return r * game->w + c;
}

bool in_bounds(const Game *game, int r, int c) {
    return r >= 0 && r < game->h && c >= 0 && c < game->w;
}

int get_cell(const Game *game, int r, int c) {
    return game->board[cell_index(game, r, c)];
}

void put_cell(Game *game, int r, int c, int value) {
    game->board[cell_index(game, r, c)] = value;
}

int next_color(Game *game) {
    game->seed = (game->seed * 73 + 41) % 1000003;
    return game->seed % game->colors;
}

Snapshot snapshot_game(const Game *game) {
    Snapshot snap;
    memset(&snap, 0, sizeof(Snapshot));
    memcpy(snap.board, game->board, sizeof(snap.board));
    snap.seed = game->seed;
    snap.moves = game->moves_left;
    snap.score = game->score;
    snap.cleared = game->cleared;
    snap.combo = game->combo;
    snap.max_combo = game->max_combo;
    snap.status = game->status;
    return snap;
}

void restore_game(Game *game, const Snapshot *snap) {
    memcpy(game->board, snap->board, sizeof(game->board));
    game->seed = snap->seed;
    game->moves_left = snap->moves;
    game->score = snap->score;
    game->cleared = snap->cleared;
    game->combo = snap->combo;
    game->max_combo = snap->max_combo;
    game->status = snap->status;
}

void color_counts(const Game *game, int *counts) {
    for (int i = 0; i < game->colors; i += 1) {
        counts[i] = 0;
    }
    for (int i = 0; i < game->w * game->h; i += 1) {
        int value = game->board[i];
        if (value >= 0 && value < game->colors) {
            counts[value] += 1;
        }
    }
}
