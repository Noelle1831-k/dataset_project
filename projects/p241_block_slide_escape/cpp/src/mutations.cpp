#include "app.hpp"

using namespace std;

static string status_guard(const State &state)
{
    return state.core.status == 1 ? "" : "ERR STATE";
}

string add_block(State &state, const string &bid, int r, int c, int w, int h)
{
    string guard = status_guard(state);
    if (!guard.empty()) {
        return guard;
    }
    if (state.core.blocks.find(bid) != state.core.blocks.end()) {
        return "ERR DUP_BLOCK";
    }
    if (w < 1 || h < 1 || r < 0 || c < 0) {
        return "ERR ARG";
    }
    if (r + h > state.core.rows || c + w > state.core.cols) {
        return "ERR BLOCK_BOUNDS";
    }
    if (!rect_free(state, r, c, w, h, nullptr, true)) {
        return "ERR BLOCK_OVERLAP";
    }
    push_snapshot(state);
    state.core.blocks[bid] = Block{r, c, w, h};
    return "";
}

string delete_block(State &state, const string &bid)
{
    string guard = status_guard(state);
    if (!guard.empty()) {
        return guard;
    }
    map<string, Block>::iterator found = state.core.blocks.find(bid);
    if (found == state.core.blocks.end()) {
        return "ERR NO_BLOCK";
    }
    push_snapshot(state);
    state.core.blocks.erase(found);
    return "";
}

static string slide_reason(const State &state, const string &bid,
                           int r, int c, int w, int h)
{
    if (r < 0 || c < 0 || r + h > state.core.rows || c + w > state.core.cols) {
        return "ERR BLOCK_BOUNDS";
    }
    for (int rr = r; rr < r + h; rr += 1) {
        for (int cc = c; cc < c + w; cc += 1) {
            if (state.core.er == rr && state.core.ec == cc) {
                return "ERR BLOCK_EXIT";
            }
            if (state.core.pr == rr && state.core.pc == cc) {
                return "ERR BLOCK_PLAYER";
            }
            string other;
            if (block_at(state, rr, cc, other) && other != bid) {
                return "ERR BLOCK_COLLISION";
            }
        }
    }
    return "";
}

string slide_block(State &state, const string &bid, int dr, int dc, int steps)
{
    string guard = status_guard(state);
    if (!guard.empty()) {
        return guard;
    }
    map<string, Block>::iterator found = state.core.blocks.find(bid);
    if (found == state.core.blocks.end()) {
        return "ERR NO_BLOCK";
    }
    Block block = found->second;
    int r = block.r;
    int c = block.c;
    for (int i = 0; i < steps; i += 1) {
        string reason = slide_reason(state, bid, r + dr, c + dc, block.w, block.h);
        if (!reason.empty()) {
            return reason;
        }
        r += dr;
        c += dc;
    }
    push_snapshot(state);
    found->second.r = r;
    found->second.c = c;
    state.core.slides += 1;
    state.core.ticks += steps;
    state.stats.slides += 1;
    return "";
}

string move_player(State &state, int dr, int dc)
{
    string guard = status_guard(state);
    if (!guard.empty()) {
        return guard;
    }
    int nr = state.core.pr + dr;
    int nc = state.core.pc + dc;
    if (!in_bounds(state, nr, nc)) {
        return "ERR BOUNDS";
    }
    string found;
    if (block_at(state, nr, nc, found)) {
        return "ERR BLOCKED";
    }
    push_snapshot(state);
    state.core.pr = nr;
    state.core.pc = nc;
    state.core.moves += 1;
    state.core.ticks += 1;
    state.stats.moves += 1;
    if (state.core.pr == state.core.er && state.core.pc == state.core.ec) {
        state.core.status = 2;
        if (record_escape(state)) {
            state.stats.escaped += 1;
        }
    }
    return "";
}
