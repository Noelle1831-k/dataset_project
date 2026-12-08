#include "common.h"

i64 dom_next_rand(i64 rng) {
    return (rng * 1103515245LL + 12345LL) & 0x7fffffffLL;
}

i64 dom_level(i64 score) {
    return score / 500 + 1;
}

StatusCode dom_state_new(GameState *state, int width, int height, int colors, i64 seed) {
    memset(state, 0, sizeof(GameState));
    state->width = width;
    state->height = height;
    state->colors = colors;
    state->seed = seed;
    state->rng = seed;
    state->board = (int *)calloc((size_t)(width * height), sizeof(int));
    state->cleared = (i64 *)calloc((size_t)(colors + 1), sizeof(i64));
    state->gains_cap = 16;
    state->gains = (i64 *)calloc(state->gains_cap, sizeof(i64));
    if (state->board == NULL || state->cleared == NULL || state->gains == NULL) {
        dom_free(state);
        return ST_EMPTY;
    }
    return ST_OK;
}

StatusCode dom_clone(GameState *target, const GameState *source) {
    StatusCode status = dom_state_new(target, source->width, source->height,
                                      source->colors, source->seed);
    if (status != ST_OK) {
        return status;
    }
    target->rng = source->rng;
    target->score = source->score;
    target->moves = source->moves;
    target->total_cleared = source->total_cleared;
    target->max_cascade = source->max_cascade;
    memcpy(target->board, source->board,
           sizeof(int) * (size_t)(source->width * source->height));
    memcpy(target->cleared, source->cleared,
           sizeof(i64) * (size_t)(source->colors + 1));
    if (source->gains_len > target->gains_cap) {
        i64 *grown = (i64 *)realloc(target->gains,
                                    sizeof(i64) * source->gains_len);
        if (grown == NULL) {
            dom_free(target);
            return ST_EMPTY;
        }
        target->gains = grown;
        target->gains_cap = source->gains_len;
    }
    memcpy(target->gains, source->gains, sizeof(i64) * source->gains_len);
    target->gains_len = source->gains_len;
    return ST_OK;
}

void dom_free(GameState *state) {
    free(state->board);
    free(state->cleared);
    free(state->gains);
    memset(state, 0, sizeof(GameState));
}

int dom_find_matches(const GameState *state, int *marked) {
    int width = state->width;
    int height = state->height;
    int count = 0;
    memset(marked, 0, sizeof(int) * (size_t)(width * height));
    for (int y = 0; y < height; y += 1) {
        int start = 0;
        while (start < width) {
            int color = state->board[y * width + start];
            int end = start + 1;
            while (end < width && state->board[y * width + end] == color) {
                end += 1;
            }
            if (end - start >= 3) {
                for (int x = start; x < end; x += 1) {
                    marked[y * width + x] = 1;
                }
            }
            start = end;
        }
    }
    for (int x = 0; x < width; x += 1) {
        int start = 0;
        while (start < height) {
            int color = state->board[start * width + x];
            int end = start + 1;
            while (end < height && state->board[end * width + x] == color) {
                end += 1;
            }
            if (end - start >= 3) {
                for (int y = start; y < end; y += 1) {
                    marked[y * width + x] = 1;
                }
            }
            start = end;
        }
    }
    for (int index = 0; index < width * height; index += 1) {
        count += marked[index];
    }
    return count;
}

bool dom_valid_color(int value, int colors) {
    return value >= 1 && value <= colors;
}
