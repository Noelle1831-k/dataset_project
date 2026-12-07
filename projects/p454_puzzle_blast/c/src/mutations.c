#include "app.h"

static const int EMPTY = -1;

static int next_color(Game *game) {
    unsigned long long raw =
        game->refill_state * 1103515245ULL + 12345ULL;
    game->refill_state = raw & 0x7fffffffULL;
    return (int)((game->refill_state >> 16) % (unsigned long long)game->colors);
}

int find_matches(const int board[BOARD_MAX][BOARD_MAX], int n,
                 int mark[BOARD_MAX][BOARD_MAX]) {
    memset(mark, 0, sizeof(int) * BOARD_MAX * BOARD_MAX);
    int count = 0;
    for (int row = 0; row < n; ++row) {
        int start = 0;
        while (start < n) {
            int value = board[row][start];
            int end = start + 1;
            while (end < n && board[row][end] == value) {
                end += 1;
            }
            if (value != EMPTY && end - start >= 3) {
                for (int col = start; col < end; ++col) {
                    if (!mark[row][col]) {
                        mark[row][col] = 1;
                        count += 1;
                    }
                }
            }
            start = end;
        }
    }
    for (int col = 0; col < n; ++col) {
        int start = 0;
        while (start < n) {
            int value = board[start][col];
            int end = start + 1;
            while (end < n && board[end][col] == value) {
                end += 1;
            }
            if (value != EMPTY && end - start >= 3) {
                for (int row = start; row < end; ++row) {
                    if (!mark[row][col]) {
                        mark[row][col] = 1;
                        count += 1;
                    }
                }
            }
            start = end;
        }
    }
    return count;
}

static void collapse_and_refill(Game *game) {
    for (int col = 0; col < game->n; ++col) {
        int write = game->n - 1;
        for (int row = game->n - 1; row >= 0; --row) {
            int value = game->board[row][col];
            if (value != EMPTY) {
                game->board[write][col] = value;
                write -= 1;
            }
        }
        for (int row = write; row >= 0; --row) {
            game->board[row][col] = next_color(game);
        }
    }
}

static void resolve_cascades(Game *game, MoveInfo *info) {
    int total = 0;
    int combo = 0;
    int mark[BOARD_MAX][BOARD_MAX];
    while (combo < 50) {
        int blocks = find_matches(game->board, game->n, mark);
        if (blocks == 0) {
            break;
        }
        combo += 1;
        int gain = 10 * blocks * combo;
        game->score += gain;
        total += blocks;
        game->cleared += blocks;
        for (int row = 0; row < game->n; ++row) {
            for (int col = 0; col < game->n; ++col) {
                if (mark[row][col]) {
                    game->board[row][col] = EMPTY;
                }
            }
        }
        collapse_and_refill(game);
    }
    info->combo = combo;
    info->blocks = total;
}

int apply_move(Game *game, int r1, int c1, int r2, int c2, MoveInfo *info,
               char *err) {
    if (game->game_over) {
        strcpy(err, "ERR GAME_OVER");
        return 0;
    }
    if (!in_bounds(game, r1, c1) || !in_bounds(game, r2, c2)) {
        strcpy(err, "ERR BAD_CELL");
        return 0;
    }
    int dr = r1 - r2;
    int dc = c1 - c2;
    if (dr < 0) {
        dr = -dr;
    }
    if (dc < 0) {
        dc = -dc;
    }
    if (dr + dc != 1) {
        strcpy(err, "ERR NOT_ADJ");
        return 0;
    }
    int first = game->board[r1][c1];
    game->board[r1][c1] = game->board[r2][c2];
    game->board[r2][c2] = first;
    int mark[BOARD_MAX][BOARD_MAX];
    if (find_matches(game->board, game->n, mark) == 0) {
        int second = game->board[r1][c1];
        game->board[r1][c1] = game->board[r2][c2];
        game->board[r2][c2] = second;
        strcpy(err, "ERR NO_MATCH");
        return 0;
    }
    resolve_cascades(game, info);
    game->moves -= 1;
    game->moves_used += 1;
    game->last_combo = info->combo;
    info->level_up = 0;
    if (game->score >= game->target) {
        game->level += 1;
        game->target *= 2;
        game->moves += 20;
        info->level_up = 1;
    }
    if (game->moves <= 0) {
        game->moves = 0;
        game->game_over = 1;
    }
    return 1;
}
