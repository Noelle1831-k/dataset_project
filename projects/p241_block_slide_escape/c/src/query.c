#include "app.h"

static const char *status_name(int status)
{
    if (status == 0) {
        return "IDLE";
    }
    if (status == 1) {
        return "ACTIVE";
    }
    return "ESCAPED";
}

void state_summary(const State *state, char out[OUT_LEN])
{
    snprintf(out, OUT_LEN,
             "STATE level=%d rows=%d cols=%d player=%d,%d exit=%d,%d "
             "status=%s blocks=%d moves=%d slides=%d ticks=%d history=%d",
             state->core.level, state->core.rows, state->core.cols,
             state->core.pr, state->core.pc, state->core.er, state->core.ec,
             status_name(state->core.status), state->core.block_count,
             state->core.moves, state->core.slides, state->core.ticks,
             state->history_count);
}

bool block_info(const State *state, const char *bid, char out[OUT_LEN])
{
    int index = find_block(state, bid);
    if (index < 0) {
        return false;
    }
    const Block *block = &state->core.blocks[index];
    snprintf(out, OUT_LEN, "STATE BLOCK id=%s r=%d c=%d w=%d h=%d",
             bid, block->r, block->c, block->w, block->h);
    return true;
}

void cell_info(const State *state, int r, int c, char out[OUT_LEN])
{
    const char *tile = "EMPTY";
    char bid[ID_LEN];
    if (!in_bounds(state, r, c)) {
        tile = "OUT";
    } else if (state->core.pr == r && state->core.pc == c) {
        tile = "PLAYER";
    } else if (block_at(state, r, c, bid)) {
        tile = "BLOCK";
    } else if (state->core.er == r && state->core.ec == c) {
        tile = "EXIT";
    }
    snprintf(out, OUT_LEN, "STATE CELL r=%d c=%d tile=%s", r, c, tile);
}
