#include "app.hpp"

#include <iostream>

using namespace std;

namespace urb {

static vector<string> handle_init(World &world, History &hist, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 4) {
        lines.push_back("ERR INIT_ARGS");
        return lines;
    }
    int seed = 0;
    int cap = 0;
    int limit = 0;
    if (!parse_range(tok[1], -1000000, 1000000000, seed)) {
        lines.push_back("ERR INIT_ARGS");
        return lines;
    }
    if (!parse_range(tok[2], 1, 64, cap)) {
        lines.push_back("ERR INIT_RANGE");
        return lines;
    }
    if (!parse_range(tok[3], 0, MAX_HEAT, limit)) {
        lines.push_back("ERR INIT_RANGE");
        return lines;
    }
    world.reset(seed, cap, limit);
    hist.clear();
    lines.push_back("OK INIT " + to_string(cap) + " " + to_string(limit));
    return lines;
}

static vector<string> handle_undo(World &world, History &hist, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 2) {
        lines.push_back("ERR UNDO_ARGS");
        return lines;
    }
    int count = 0;
    if (!parse_range(tok[1], 1, UNDO_MAX, count)) {
        lines.push_back("ERR UNDO_RANGE");
        return lines;
    }
    if (hist.depth() == 0) {
        lines.push_back("ERR UNDO_EMPTY");
        return lines;
    }
    int applied = hist.undo(count, world);
    lines.push_back("OK UNDO " + to_string(applied) + " " + to_string(hist.depth()));
    return lines;
}

bool dispatch(World &world, History &hist, const string &line, vector<string> &out) {
    out.clear();
    vector<string> tok = tokenize(line);
    if (tok.empty()) {
        return true;
    }
    string cmd = tok[0];
    if (cmd == "QUIT") {
        return false;
    }
    if (cmd == "INIT") {
        out = handle_init(world, hist, tok);
        return true;
    }
    if (!world.hasInit) {
        out.push_back("ERR NO_INIT");
        return true;
    }
    if (cmd == "ADD") {
        vector<string> args(tok.begin() + 1, tok.end());
        District node;
        string err = parse_add(args, node);
        if (!err.empty()) {
            out.push_back(err);
            return true;
        }
        int ticks = 0;
        out = apply_add(world, node, hist, ticks);
        world.tick += ticks;
        return true;
    }
    if (cmd == "ACT") {
        vector<string> args(tok.begin() + 1, tok.end());
        int did = 0;
        int mag = 0;
        string kind = "";
        string err = parse_act(args, did, kind, mag);
        if (!err.empty()) {
            out.push_back(err);
            return true;
        }
        int ticks = 0;
        out = apply_act(world, did, kind, mag, hist, ticks);
        world.tick += ticks;
        return true;
    }
    if (cmd == "UNDO") {
        out = handle_undo(world, hist, tok);
        return true;
    }
    if (cmd == "QUERY") {
        out = query_dispatch(world, tok);
        return true;
    }
    if (cmd == "RANK") {
        out = rank_cmd(world, tok);
        return true;
    }
    if (cmd == "STATS") {
        if (tok.size() != 1) {
            out.push_back("ERR STATS_ARGS");
            return true;
        }
        out.push_back(stats_line(world));
        return true;
    }
    if (cmd == "STATE") {
        if (tok.size() != 1) {
            out.push_back("ERR STATE_ARGS");
            return true;
        }
        out.push_back(state_line(world, hist));
        return true;
    }
    out.push_back("ERR UNKNOWN_CMD");
    return true;
}

}  // namespace urb

int main(void) {
    using namespace urb;
    World world;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> out;
        if (!dispatch(world, hist, line, out)) {
            break;
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
