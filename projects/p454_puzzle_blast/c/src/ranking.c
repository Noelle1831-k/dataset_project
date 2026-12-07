#include "app.h"

#include <stdlib.h>

int immediate_gain(const Game *game, int r1, int c1, int r2, int c2) {
    int board[BOARD_MAX][BOARD_MAX];
    for (int row = 0; row < game->n; ++row) {
        for (int col = 0; col < game->n; ++col) {
            board[row][col] = game->board[row][col];
        }
    }
    int first = board[r1][c1];
    board[r1][c1] = board[r2][c2];
    board[r2][c2] = first;
    int mark[BOARD_MAX][BOARD_MAX];
    int blocks = find_matches(board, game->n, mark);
    if (blocks == 0) {
        return 0;
    }
    return blocks * 10;
}

int candidate_swaps(const Game *game, Candidate *out, int cap) {
    int count = 0;
    for (int row = 0; row < game->n; ++row) {
        for (int col = 0; col < game->n; ++col) {
            if (col + 1 < game->n && count < cap) {
                int gain = immediate_gain(game, row, col, row, col + 1);
                if (gain > 0) {
                    out[count].gain = gain;
                    out[count].r1 = row;
                    out[count].c1 = col;
                    out[count].r2 = row;
                    out[count].c2 = col + 1;
                    count += 1;
                }
            }
            if (row + 1 < game->n && count < cap) {
                int gain = immediate_gain(game, row, col, row + 1, col);
                if (gain > 0) {
                    out[count].gain = gain;
                    out[count].r1 = row;
                    out[count].c1 = col;
                    out[count].r2 = row + 1;
                    out[count].c2 = col;
                    count += 1;
                }
            }
        }
    }
    return count;
}

static int compare_candidates(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->gain != b->gain) {
        return a->gain > b->gain ? -1 : 1;
    }
    if (a->r1 != b->r1) {
        return a->r1 < b->r1 ? -1 : 1;
    }
    if (a->c1 != b->c1) {
        return a->c1 < b->c1 ? -1 : 1;
    }
    if (a->r2 != b->r2) {
        return a->r2 < b->r2 ? -1 : 1;
    }
    if (a->c2 != b->c2) {
        return a->c2 < b->c2 ? -1 : 1;
    }
    return 0;
}

int best_moves(const Game *game, int limit,
               char lines[][TEXT_MAX], int max_lines) {
    Candidate candidates[200];
    int count = candidate_swaps(game, candidates, 200);
    qsort(candidates, (size_t)count, sizeof(Candidate), compare_candidates);
    int selected = count < limit ? count : limit;
    int produced = 0;
    if (produced < max_lines) {
        snprintf(lines[produced], TEXT_MAX, "BEST %d", selected);
        produced += 1;
    }
    for (int index = 0; index < selected && produced < max_lines; ++index) {
        Candidate *item = &candidates[index];
        snprintf(lines[produced], TEXT_MAX, "B %d %d %d %d %d", item->r1,
                 item->c1, item->r2, item->c2, item->gain);
        produced += 1;
    }
    return produced;
}
