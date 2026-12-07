#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> failed(State &state, const string &code)
{
    state.stats.failed += 1;
    vector<string> lines;
    lines.push_back("ERR " + code);
    return lines;
}

static vector<string> run_init(State &state, int level)
{
    reset_state(state, level);
    vector<string> lines;
    lines.push_back("INIT level=" + to_string(level) +
        " rows=" + to_string(state.core.rows) +
        " cols=" + to_string(state.core.cols) +
        " player=0,0 exit=" + to_string(state.core.er) + "," +
        to_string(state.core.ec) +
        " blocks=" + to_string(state.core.blocks.size()));
    return lines;
}

static vector<string> run_block(State &state, const vector<string> &args)
{
    string action = args[0];
    if (action == "ADD") {
        string bid = args[1];
        int r = stoi(args[2]);
        int c = stoi(args[3]);
        int w = stoi(args[4]);
        int h = stoi(args[5]);
        string error = add_block(state, bid, r, c, w, h);
        if (!error.empty()) {
            return failed(state, error.substr(4));
        }
        vector<string> lines;
        lines.push_back("BLOCK ADD id=" + bid + " r=" + to_string(r) +
            " c=" + to_string(c) + " w=" + to_string(w) + " h=" + to_string(h));
        return lines;
    }
    if (action == "DEL") {
        string bid = args[1];
        string error = delete_block(state, bid);
        if (!error.empty()) {
            return failed(state, error.substr(4));
        }
        vector<string> lines;
        lines.push_back("BLOCK DEL id=" + bid);
        return lines;
    }
    string bid = args[1];
    string direction = args[2];
    int dr = stoi(args[3]);
    int dc = stoi(args[4]);
    int steps = stoi(args[5]);
    string error = slide_block(state, bid, dr, dc, steps);
    if (!error.empty()) {
        return failed(state, error.substr(4));
    }
    const Block &block = state.core.blocks[bid];
    vector<string> lines;
    lines.push_back("BLOCK MOVE id=" + bid + " dir=" + direction +
        " steps=" + to_string(steps) + " r=" + to_string(block.r) +
        " c=" + to_string(block.c));
    return lines;
}

static vector<string> run_move(State &state, const vector<string> &args)
{
    string error = move_player(state, stoi(args[1]), stoi(args[2]));
    if (!error.empty()) {
        return failed(state, error.substr(4));
    }
    vector<string> lines;
    lines.push_back("MOVE dir=" + args[0] +
        " player=" + to_string(state.core.pr) + "," + to_string(state.core.pc) +
        " moves=" + to_string(state.core.moves) +
        " status=" + (state.core.status == 2 ? "ESCAPED" : "ACTIVE"));
    return lines;
}

static vector<string> run_undo(State &state, int count)
{
    if (!undo(state, count)) {
        return failed(state, "UNDO_LIMIT");
    }
    vector<string> lines;
    lines.push_back("UNDO n=" + to_string(count) +
        " status=" + (state.core.status == 2 ? "ESCAPED" : "ACTIVE") +
        " player=" + to_string(state.core.pr) + "," + to_string(state.core.pc) +
        " history=" + to_string(state.history.size()));
    return lines;
}

static vector<string> run_state(State &state, const vector<string> &args)
{
    vector<string> lines;
    if (args[0] == "ALL") {
        lines.push_back(state_summary(state));
        return lines;
    }
    if (args[0] == "BLOCK") {
        string line;
        if (!block_info(state, args[1], line)) {
            return failed(state, "NO_BLOCK");
        }
        lines.push_back(line);
        return lines;
    }
    lines.push_back(cell_info(state, stoi(args[1]), stoi(args[2])));
    return lines;
}

static vector<string> dispatch(State &state, const Parsed &parsed)
{
    if (parsed.command == "INIT") {
        return run_init(state, stoi(parsed.args[0]));
    }
    if (parsed.command == "BLOCK") {
        return run_block(state, parsed.args);
    }
    if (parsed.command == "MOVE") {
        return run_move(state, parsed.args);
    }
    if (parsed.command == "UNDO") {
        return run_undo(state, stoi(parsed.args[0]));
    }
    if (parsed.command == "STATE") {
        if (state.core.status == 0) {
            return failed(state, "STATE");
        }
        return run_state(state, parsed.args);
    }
    if (parsed.command == "STATS") {
        vector<string> lines;
        lines.push_back(stats_line(state));
        return lines;
    }
    if (parsed.command == "RANK") {
        return rank_records(state, stoi(parsed.args[0]));
    }
    return failed(state, "CMD");
}

int main(void)
{
    State state = make_state();
    string line;
    while (getline(cin, line)) {
        vector<string> parts = split_line(line);
        if (parts.empty()) {
            continue;
        }
        Parsed parsed;
        if (!route_line(parts, parsed)) {
            state.stats.failed += 1;
            cout << "ERR ARG" << endl;
            continue;
        }
        if (parsed.command == "QUIT") {
            break;
        }
        vector<string> outputs = dispatch(state, parsed);
        for (const string &output : outputs) {
            cout << output << endl;
        }
    }
    return 0;
}
