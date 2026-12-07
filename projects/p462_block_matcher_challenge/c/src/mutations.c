#include "app.h"

int adjacent(int r1, int c1, int r2, int c2) {
    int distance = abs(r1 - r2) + abs(c1 - c2);
    return distance == 1;
}

int detect_matches(const Game *game, int marks[MAX_DIM][MAX_DIM]) {
    for (int r = 0; r < game->rows; r += 1) {
        for (int c = 0; c < game->cols; c += 1) {
            marks[r][c] = 0;
        }
    }
    for (int r = 0; r < game->rows; r += 1) {
        int c = 0;
        while (c < game->cols) {
            int start = c;
            int color = get_cell(game, r, c);
            while (c + 1 < game->cols && get_cell(game, r, c + 1) == color) {
                c += 1;
            }
            if (c - start + 1 >= 3) {
                for (int k = start; k <= c; k += 1) {
                    marks[r][k] = 1;
                }
            }
            c += 1;
        }
    }
    for (int c = 0; c < game->cols; c += 1) {
        int r = 0;
        while (r < game->rows) {
            int start = r;
            int color = get_cell(game, r, c);
            while (r + 1 < game->rows && get_cell(game, r + 1, c) == color) {
                r += 1;
            }
            if (r - start + 1 >= 3) {
                for (int k = start; k <= r; k += 1) {
                    marks[k][c] = 1;
                }
            }
            r += 1;
        }
    }
    int count = 0;
    for (int r = 0; r < game->rows; r += 1) {
        for (int c = 0; c < game->cols; c += 1) {
            if (marks[r][c]) {
                count += 1;
            }
        }
    }
    return count;
}

int remove_marked(Game *game, int marks[MAX_DIM][MAX_DIM], int count) {
    for (int r = 0; r < game->rows; r += 1) {
        for (int c = 0; c < game->cols; c += 1) {
            if (marks[r][c]) {
                int color = get_cell(game, r, c);
                game->color_counts[color] += 1;
                game->total_cleared += 1;
                set_cell(game, r, c, -1);
            }
        }
    }
    return count;
}

void collapse_and_fill(Game *game) {
    for (int c = 0; c < game->cols; c += 1) {
        int write_row = game->rows - 1;
        for (int read_row = game->rows - 1; read_row >= 0; read_row -= 1) {
            int color = get_cell(game, read_row, c);
            if (color >= 0) {
                if (write_row != read_row) {
                    set_cell(game, write_row, c, color);
                    set_cell(game, read_row, c, -1);
                }
                write_row -= 1;
            }
        }
        for (int r = write_row; r >= 0; r -= 1) {
            game->fill_id += 1;
            int color = (game->seed + 7 * game->fill_id + 3 * r +
                5 * c + 2 * game->level) % COLOR_COUNT;
            set_cell(game, r, c, color);
        }
    }
}

ResolveResult resolve_cascades(Game *game, int move_no) {
    ResolveResult result;
    result.gain = 0;
    result.removed = 0;
    result.combo = 0;
    int marks[MAX_DIM][MAX_DIM];
    while (result.combo < MAX_CASCADES) {
        int count = detect_matches(game, marks);
        if (count == 0) {
            break;
        }
        result.combo += 1;
        int removed = remove_marked(game, marks, count);
        int gain = removed * 10 * result.combo;
        game->score += gain;
        if (result.combo > game->max_combo) {
            game->max_combo = result.combo;
        }
        result.gain += gain;
        result.removed += removed;
        record_cascade(game, move_no, result.combo, removed, gain);
        collapse_and_fill(game);
    }
    return result;
}

SwapResult apply_swap(Game *game, int r1, int c1, int r2, int c2) {
    SwapResult result;
    result.code = "ERR GAME_OVER";
    result.ok = 0;
    result.data.gain = 0;
    result.data.score = 0;
    result.data.moves = 0;
    result.data.combo = 0;
    result.data.cleared = 0;
    if (!is_active(game)) {
        return result;
    }
    if (!in_bounds(game, r1, c1) || !in_bounds(game, r2, c2)) {
        result.code = "ERR BOUNDS";
        return result;
    }
    if (!adjacent(r1, c1, r2, c2)) {
        result.code = "ERR NOT_ADJACENT";
        return result;
    }
    push_snapshot(game);
    int first = get_cell(game, r1, c1);
    int second = get_cell(game, r2, c2);
    set_cell(game, r1, c1, second);
    set_cell(game, r2, c2, first);
    int marks[MAX_DIM][MAX_DIM];
    int count = detect_matches(game, marks);
    if (count == 0) {
        set_cell(game, r1, c1, first);
        set_cell(game, r2, c2, second);
        discard_last(game);
        game->invalid_swaps += 1;
        result.code = "ERR NO_MATCH";
        return result;
    }
    game->moves -= 1;
    game->valid_swaps += 1;
    ResolveResult resolved = resolve_cascades(game, game->valid_swaps);
    if (game->score >= game->target) {
        strcpy(game->status, "WON");
    } else if (game->moves <= 0) {
        strcpy(game->status, "LOST");
    }
    result.code = "OK";
    result.ok = 1;
    result.data.gain = resolved.gain;
    result.data.score = game->score;
    result.data.moves = game->moves;
    result.data.combo = resolved.combo;
    result.data.cleared = resolved.removed;
    return result;
}
