#include "app.h"

static void add_preset(CoreState *core, const char *id, int r, int c, int w, int h)
{
    Block *block = &core->blocks[core->block_count];
    strcpy(block->id, id);
    block->r = r;
    block->c = c;
    block->w = w;
    block->h = h;
    core->block_count += 1;
}

void make_state(State *state)
{
    memset(state, 0, sizeof(*state));
    state->next_run = 1;
}

bool load_level(int level, CoreState *core)
{
    memset(core, 0, sizeof(*core));
    core->level = level;
    if (level == 1) {
        core->rows = 5;
        core->cols = 5;
        core->er = 4;
        core->ec = 4;
        add_preset(core, "B1", 0, 1, 3, 1);
        add_preset(core, "B2", 4, 3, 1, 1);
        return true;
    }
    if (level == 2) {
        core->rows = 6;
        core->cols = 6;
        core->er = 5;
        core->ec = 5;
        add_preset(core, "B1", 0, 1, 4, 1);
        add_preset(core, "B2", 2, 4, 1, 2);
        add_preset(core, "B3", 4, 1, 3, 1);
        return true;
    }
    if (level == 3) {
        core->rows = 7;
        core->cols = 7;
        core->er = 6;
        core->ec = 6;
        add_preset(core, "B1", 0, 1, 5, 1);
        add_preset(core, "B2", 1, 5, 1, 4);
        add_preset(core, "B3", 4, 1, 1, 3);
        add_preset(core, "B4", 5, 2, 1, 2);
        return true;
    }
    return false;
}

void reset_state(State *state, int level)
{
    load_level(level, &state->core);
    state->core.pr = 0;
    state->core.pc = 0;
    state->core.status = 1;
    state->core.run_id = state->next_run;
    state->next_run += 1;
    state->history_count = 0;
    state->stats.runs += 1;
}

bool in_bounds(const State *state, int r, int c)
{
    return r >= 0 && r < state->core.rows && c >= 0 && c < state->core.cols;
}

int find_block(const State *state, const char *bid)
{
    for (int i = 0; i < state->core.block_count; i += 1) {
        if (strcmp(state->core.blocks[i].id, bid) == 0) {
            return i;
        }
    }
    return -1;
}

bool block_at(const State *state, int r, int c, char bid[ID_LEN])
{
    for (int i = 0; i < state->core.block_count; i += 1) {
        const Block *block = &state->core.blocks[i];
        if (r >= block->r && r < block->r + block->h) {
            if (c >= block->c && c < block->c + block->w) {
                strcpy(bid, block->id);
                return true;
            }
        }
    }
    return false;
}

bool rect_free(const State *state, int r, int c, int w, int h,
               const char *ignore_id, bool avoid_player)
{
    if (r < 0 || c < 0 || r + h > state->core.rows || c + w > state->core.cols) {
        return false;
    }
    for (int rr = r; rr < r + h; rr += 1) {
        for (int cc = c; cc < c + w; cc += 1) {
            if (avoid_player && state->core.pr == rr && state->core.pc == cc) {
                return false;
            }
            if (state->core.er == rr && state->core.ec == cc) {
                return false;
            }
            char found[ID_LEN];
            if (block_at(state, rr, cc, found)) {
                if (ignore_id == NULL || strcmp(found, ignore_id) != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}
