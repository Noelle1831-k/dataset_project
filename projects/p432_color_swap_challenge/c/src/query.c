#include "app.h"

int mark_matches(const int *board, int w, int h, int *indices) {
    int marks[MAX_CELLS];
    int count = 0;
    for (int i = 0; i < w * h; i += 1) {
        marks[i] = 0;
    }
    for (int r = 0; r < h; r += 1) {
        int c = 0;
        while (c < w) {
            int value = board[r * w + c];
            int end = c + 1;
            while (end < w && board[r * w + end] == value) {
                end += 1;
            }
            if (value >= 0 && end - c >= 3) {
                for (int k = c; k < end; k += 1) {
                    marks[r * w + k] = 1;
                }
            }
            c = end;
        }
    }
    for (int c = 0; c < w; c += 1) {
        int r = 0;
        while (r < h) {
            int value = board[r * w + c];
            int end = r + 1;
            while (end < h && board[end * w + c] == value) {
                end += 1;
            }
            if (value >= 0 && end - r >= 3) {
                for (int k = r; k < end; k += 1) {
                    marks[k * w + c] = 1;
                }
            }
            r = end;
        }
    }
    for (int i = 0; i < w * h; i += 1) {
        if (marks[i] != 0) {
            indices[count] = i;
            count += 1;
        }
    }
    return count;
}

int count_matches(const int *board, int w, int h) {
    int indices[MAX_CELLS];
    return mark_matches(board, w, h, indices);
}

int available_swaps(const Game *game, Candidate *candidates, int capacity) {
    int count = 0;
    int dr[2] = {0, 1};
    int dc[2] = {1, 0};
    for (int r = 0; r < game->h; r += 1) {
        for (int c = 0; c < game->w; c += 1) {
            for (int d = 0; d < 2; d += 1) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= game->h || nc >= game->w) {
                    continue;
                }
                if (get_cell(game, r, c) == get_cell(game, nr, nc)) {
                    continue;
                }
                int trial[MAX_CELLS];
                memcpy(trial, game->board, sizeof(int) * (game->w * game->h));
                int a = r * game->w + c;
                int b = nr * game->w + nc;
                int temp = trial[a];
                trial[a] = trial[b];
                trial[b] = temp;
                int matched = count_matches(trial, game->w, game->h);
                if (matched > 0 && count < capacity) {
                    candidates[count].r1 = r;
                    candidates[count].c1 = c;
                    candidates[count].r2 = nr;
                    candidates[count].c2 = nc;
                    candidates[count].matches = matched;
                    count += 1;
                }
            }
        }
    }
    return count;
}
