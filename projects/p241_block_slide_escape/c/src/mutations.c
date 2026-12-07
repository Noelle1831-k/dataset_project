#include "app.h"

static const char *status_guard(const State *state)
{
    return state->core.status == 1 ? NULL : "ERR STATE";
}

const char *add_block(State *state, const char *bid, int r, int c, int w, int h)
{
    const char *guard = status_guard(state);
    if (guard != NULL) {
        return guard;
    }
    if (find_block(state, bid) >= 0) {
        return "ERR DUP_BLOCK";
    }
    if (w < 1 || h < 1 || r < 0 || c < 0) {
        return "ERR ARG";
    }
    if (r + h > state->core.rows || c + w > state->core.cols) {
        return "ERR BLOCK_BOUNDS";
    }
    if (state->core.block_count >= MAX_BLOCKS) {
        return "ERR CAPACITY";
    }
    if (!rect_free(state, r, c, w, h, NULL, true)) {
        return "ERR BLOCK_OVERLAP";
    }
    push_snapshot(state);
    Block *block = &state->core.blocks[state->core.block_count];
    strcpy(block->id, bid);
    block->r = r;
    block->c = c;
    block->w = w;
    block->h = h;
    state->core.block_count += 1;
    return NULL;
}

const char *delete_block(State *state, const char *bid)
{
    const char *guard = status_guard(state);
    if (guard != NULL) {
        return guard;
    }
    int index = find_block(state, bid);
    if (index < 0) {
        return "ERR NO_BLOCK";
    }
    push_snapshot(state);
    for (int i = index; i < state->core.block_count - 1; i += 1) {
        state->core.blocks[i] = state->core.blocks[i + 1];
    }
    state->core.block_count -= 1;
    return NULL;
}

static const char *slide_reason(const State *state, const char *bid,
                                int r, int c, int w, int h)
{
    if (r < 0 || c < 0 || r + h > state->core.rows || c + w > state->core.cols) {
        return "ERR BLOCK_BOUNDS";
    }
    for (int rr = r; rr < r + h; rr += 1) {
        for (int cc = c; cc < c + w; cc += 1) {
            if (state->core.er == rr && state->core.ec == cc) {
                return "ERR BLOCK_EXIT";
            }
            if (state->core.pr == rr && state->core.pc == cc) {
                return "ERR BLOCK_PLAYER";
            }
            char other[ID_LEN];
            if (block_at(state, rr, cc, other) && strcmp(other, bid) != 0) {
                return "ERR BLOCK_COLLISION";
            }
        }
    }
    return NULL;
}

const char *slide_block(State *state, const char *bid, int dr, int dc, int steps)
{
    const char *guard = status_guard(state);
    if (guard != NULL) {
        return guard;
    }
    int index = find_block(state, bid);
    if (index < 0) {
        return "ERR NO_BLOCK";
    }
    Block block = state->core.blocks[index];
    int r = block.r;
    int c = block.c;
    for (int i = 0; i < steps; i += 1) {
        const char *reason = slide_reason(state, bid, r + dr, c + dc, block.w, block.h);
        if (reason != NULL) {
            return reason;
        }
        r += dr;
        c += dc;
    }
    push_snapshot(state);
    state->core.blocks[index].r = r;
    state->core.blocks[index].c = c;
    state->core.slides += 1;
    state->core.ticks += steps;
    state->stats.slides += 1;
    return NULL;
}

const char *move_player(State *state, int dr, int dc)
{
    const char *guard = status_guard(state);
    if (guard != NULL) {
        return guard;
    }
    int nr = state->core.pr + dr;
    int nc = state->core.pc + dc;
    if (!in_bounds(state, nr, nc)) {
        return "ERR BOUNDS";
    }
    char found[ID_LEN];
    if (block_at(state, nr, nc, found)) {
        return "ERR BLOCKED";
    }
    push_snapshot(state);
    state->core.pr = nr;
    state->core.pc = nc;
    state->core.moves += 1;
    state->core.ticks += 1;
    state->stats.moves += 1;
    if (state->core.pr == state->core.er && state->core.pc == state->core.ec) {
        state->core.status = 2;
        if (record_escape(state)) {
            state->stats.escaped += 1;
        }
    }
    return NULL;
}
