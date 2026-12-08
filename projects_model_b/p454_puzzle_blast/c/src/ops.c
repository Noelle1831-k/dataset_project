#include "common.h"

static StatusCode ops_append_gain(GameState *state, i64 gain) {
    if (state->gains_len == state->gains_cap) {
        size_t grown_cap = state->gains_cap * 2;
        i64 *grown = (i64 *)realloc(state->gains, sizeof(i64) * grown_cap);
        if (grown == NULL) {
            return ST_EMPTY;
        }
        state->gains = grown;
        state->gains_cap = grown_cap;
    }
    state->gains[state->gains_len] = gain;
    state->gains_len += 1;
    return ST_OK;
}

StatusCode ops_initial_state(GameState *state, int width, int height, int colors, i64 seed) {
    StatusCode status = dom_state_new(state, width, height, colors, seed);
    if (status != ST_OK) {
        return status;
    }
    for (int y = 0; y < height; y += 1) {
        for (int x = 0; x < width; x += 1) {
            state->rng = dom_next_rand(state->rng);
            state->board[y * width + x] =
                (int)((state->rng >> 8) % colors + 1);
        }
    }
    return ST_OK;
}

void ops_refill(GameState *state) {
    int width = state->width;
    int height = state->height;
    for (int x = 0; x < width; x += 1) {
        int write_row = height - 1;
        for (int y = height - 1; y >= 0; y -= 1) {
            int value = state->board[y * width + x];
            if (value != 0) {
                state->board[write_row * width + x] = value;
                write_row -= 1;
            }
        }
        while (write_row >= 0) {
            state->rng = dom_next_rand(state->rng);
            state->board[write_row * width + x] =
                (int)((state->rng >> 8) % state->colors + 1);
            write_row -= 1;
        }
    }
}

i64 ops_resolve(GameState *state, int *cascades, i64 *gain) {
    i64 removed_total = 0;
    int marked[DOM_MAX_CELLS];
    *gain = 0;
    while (*cascades < 64) {
        int count = dom_find_matches(state, marked);
        if (count == 0) {
            break;
        }
        *cascades += 1;
        i64 color_counts[6] = {0, 0, 0, 0, 0, 0};
        for (int index = 0; index < state->width * state->height; index += 1) {
            if (marked[index] == 1) {
                int color = state->board[index];
                color_counts[color] += 1;
                state->board[index] = 0;
            }
        }
        removed_total += count;
        *gain += (i64)count * 10 + (*cascades - 1) * 5;
        for (int color = 1; color <= state->colors; color += 1) {
            state->cleared[color] += color_counts[color];
        }
        ops_refill(state);
        state->total_cleared += count;
        if (*cascades > state->max_cascade) {
            state->max_cascade = *cascades;
        }
    }
    return removed_total;
}

SwapOutcome ops_attempt_swap(GameState *state, const i64 *coords, Journal *journal) {
    SwapOutcome outcome = {ST_OK, 0, 0, 0};
    i64 x1 = coords[0], y1 = coords[1], x2 = coords[2], y2 = coords[3];
    i64 points[4] = {x1, y1, x2, y2};
    for (int index = 0; index < 4; index += 2) {
        if (points[index] < 0 || points[index] >= state->width ||
            points[index + 1] < 0 || points[index + 1] >= state->height) {
            outcome.status = ST_BOUNDS;
            return outcome;
        }
    }
    if (x1 == x2 && y1 == y2) {
        outcome.status = ST_SAME_CELL;
        return outcome;
    }
    i64 dx = x1 > x2 ? x1 - x2 : x2 - x1;
    i64 dy = y1 > y2 ? y1 - y2 : y2 - y1;
    if (dx + dy != 1) {
        outcome.status = ST_NOT_ADJACENT;
        return outcome;
    }
    GameState before;
    if (dom_clone(&before, state) != ST_OK) {
        outcome.status = ST_EMPTY;
        return outcome;
    }
    int left = (int)(y1 * state->width + x1);
    int right = (int)(y2 * state->width + x2);
    int hold = state->board[left];
    state->board[left] = state->board[right];
    state->board[right] = hold;
    int marked[DOM_MAX_CELLS];
    if (dom_find_matches(state, marked) == 0) {
        memcpy(state->board, before.board,
               sizeof(int) * (size_t)(state->width * state->height));
        dom_free(&before);
        outcome.status = ST_NO_MATCH;
        return outcome;
    }
    if (jrn_push(journal, &before) != ST_OK) {
        memcpy(state->board, before.board,
               sizeof(int) * (size_t)(state->width * state->height));
        dom_free(&before);
        outcome.status = ST_EMPTY;
        return outcome;
    }
    dom_free(&before);
    int cascades = 0;
    i64 gain = 0;
    outcome.cleared = ops_resolve(state, &cascades, &gain);
    state->moves += 1;
    state->score += gain;
    ops_append_gain(state, gain);
    outcome.status = ST_OK;
    outcome.cascades = cascades;
    outcome.gain = gain;
    return outcome;
}

StatusCode ops_undo(GameState *state, Journal *journal) {
    GameState restored;
    StatusCode status = jrn_pop(journal, &restored);
    if (status != ST_OK) {
        return status;
    }
    dom_free(state);
    *state = restored;
    return ST_OK;
}
