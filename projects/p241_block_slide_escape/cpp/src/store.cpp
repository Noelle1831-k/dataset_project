#include "app.hpp"

using namespace std;

State make_state()
{
    State state;
    state.core.level = 0;
    state.core.rows = 0;
    state.core.cols = 0;
    state.core.pr = 0;
    state.core.pc = 0;
    state.core.er = 0;
    state.core.ec = 0;
    state.core.status = 0;
    state.core.moves = 0;
    state.core.slides = 0;
    state.core.ticks = 0;
    state.core.run_id = 0;
    state.next_run = 1;
    state.stats.runs = 0;
    state.stats.escaped = 0;
    state.stats.moves = 0;
    state.stats.slides = 0;
    state.stats.undos = 0;
    state.stats.failed = 0;
    return state;
}

bool load_level(int level, int &rows, int &cols, int &er, int &ec,
                map<string, Block> &blocks)
{
    if (level == 1) {
        rows = 5;
        cols = 5;
        er = 4;
        ec = 4;
        blocks["B1"] = Block{0, 1, 3, 1};
        blocks["B2"] = Block{4, 3, 1, 1};
        return true;
    }
    if (level == 2) {
        rows = 6;
        cols = 6;
        er = 5;
        ec = 5;
        blocks["B1"] = Block{0, 1, 4, 1};
        blocks["B2"] = Block{2, 4, 1, 2};
        blocks["B3"] = Block{4, 1, 3, 1};
        return true;
    }
    if (level == 3) {
        rows = 7;
        cols = 7;
        er = 6;
        ec = 6;
        blocks["B1"] = Block{0, 1, 5, 1};
        blocks["B2"] = Block{1, 5, 1, 4};
        blocks["B3"] = Block{4, 1, 1, 3};
        blocks["B4"] = Block{5, 2, 1, 2};
        return true;
    }
    return false;
}

void reset_state(State &state, int level)
{
    int rows = 0;
    int cols = 0;
    int er = 0;
    int ec = 0;
    map<string, Block> blocks;
    load_level(level, rows, cols, er, ec, blocks);
    state.core.level = level;
    state.core.rows = rows;
    state.core.cols = cols;
    state.core.pr = 0;
    state.core.pc = 0;
    state.core.er = er;
    state.core.ec = ec;
    state.core.status = 1;
    state.core.moves = 0;
    state.core.slides = 0;
    state.core.ticks = 0;
    state.core.run_id = state.next_run;
    state.next_run += 1;
    state.core.blocks = blocks;
    state.history.clear();
    state.stats.runs += 1;
}

bool in_bounds(const State &state, int r, int c)
{
    return r >= 0 && r < state.core.rows && c >= 0 && c < state.core.cols;
}

bool block_at(const State &state, int r, int c, string &bid)
{
    for (const auto &entry : state.core.blocks) {
        const Block &block = entry.second;
        if (r >= block.r && r < block.r + block.h) {
            if (c >= block.c && c < block.c + block.w) {
                bid = entry.first;
                return true;
            }
        }
    }
    return false;
}

bool rect_free(const State &state, int r, int c, int w, int h,
               const string *ignore, bool avoid_player)
{
    if (r < 0 || c < 0 || r + h > state.core.rows || c + w > state.core.cols) {
        return false;
    }
    for (int rr = r; rr < r + h; rr += 1) {
        for (int cc = c; cc < c + w; cc += 1) {
            if (avoid_player && state.core.pr == rr && state.core.pc == cc) {
                return false;
            }
            if (state.core.er == rr && state.core.ec == cc) {
                return false;
            }
            string found;
            if (block_at(state, rr, cc, found)) {
                if (ignore == nullptr || found != *ignore) {
                    return false;
                }
            }
        }
    }
    return true;
}

CoreState snapshot_core(const State &state)
{
    return state.core;
}

void restore_core(State &state, const CoreState &snap)
{
    state.core = snap;
}
