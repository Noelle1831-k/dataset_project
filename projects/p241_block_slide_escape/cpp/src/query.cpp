#include "app.hpp"

using namespace std;

static string status_name(int status)
{
    if (status == 0) {
        return "IDLE";
    }
    if (status == 1) {
        return "ACTIVE";
    }
    return "ESCAPED";
}

string state_summary(const State &state)
{
    return "STATE level=" + to_string(state.core.level) +
        " rows=" + to_string(state.core.rows) +
        " cols=" + to_string(state.core.cols) +
        " player=" + to_string(state.core.pr) + "," + to_string(state.core.pc) +
        " exit=" + to_string(state.core.er) + "," + to_string(state.core.ec) +
        " status=" + status_name(state.core.status) +
        " blocks=" + to_string(state.core.blocks.size()) +
        " moves=" + to_string(state.core.moves) +
        " slides=" + to_string(state.core.slides) +
        " ticks=" + to_string(state.core.ticks) +
        " history=" + to_string(state.history.size());
}

bool block_info(const State &state, const string &bid, string &line)
{
    map<string, Block>::const_iterator found = state.core.blocks.find(bid);
    if (found == state.core.blocks.end()) {
        return false;
    }
    const Block &block = found->second;
    line = "STATE BLOCK id=" + bid +
        " r=" + to_string(block.r) + " c=" + to_string(block.c) +
        " w=" + to_string(block.w) + " h=" + to_string(block.h);
    return true;
}

string cell_info(const State &state, int r, int c)
{
    string tile = "EMPTY";
    if (!in_bounds(state, r, c)) {
        tile = "OUT";
    } else if (state.core.pr == r && state.core.pc == c) {
        tile = "PLAYER";
    } else {
        string bid;
        if (block_at(state, r, c, bid)) {
            tile = "BLOCK";
        } else if (state.core.er == r && state.core.ec == c) {
            tile = "EXIT";
        }
    }
    return "STATE CELL r=" + to_string(r) + " c=" + to_string(c) + " tile=" + tile;
}
