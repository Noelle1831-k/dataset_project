#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

Lines do_init(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 2)) {
        return {"ERR ARGS"};
    }
    int length = 0;
    if (!parse_int(args[0], length)) {
        return {"ERR ARGS"};
    }
    int energy = 0;
    if (!parse_int(args[1], energy)) {
        return {"ERR ARGS"};
    }
    if (length < 1 || length > 100000) {
        return {"ERR RANGE"};
    }
    if (energy < 1 || energy > 100000) {
        return {"ERR RANGE"};
    }
    reset_state(state, length, energy);
    return {"OK INIT " + to_string(length) + " " + to_string(energy)};
}

static bool is_error(const Lines &out) {
    if (out.empty()) {
        return false;
    }
    return out[0].compare(0, 3, "ERR") == 0;
}

bool dispatch(RaceState &state, const string &line, Lines &out) {
    vector<string> tokens;
    tokenize(line, tokens);
    out.clear();
    if (tokens.empty()) {
        return true;
    }
    string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); ++i) {
        cmd[i] = static_cast<char>(toupper(static_cast<unsigned char>(cmd[i])));
    }
    vector<string> args;
    for (size_t k = 1; k < tokens.size(); ++k) {
        args.push_back(tokens[k]);
    }
    if (cmd == "QUIT") {
        return false;
    }
    if (cmd == "INIT") {
        out = do_init(state, args);
        return true;
    }
    if (!state.initialized) {
        out.push_back("ERR NOINIT");
        return true;
    }
    if (cmd == "UNDO") {
        out = apply_undo(state, args);
        return true;
    }
    if (cmd == "ADD") {
        record(state, cmd);
        out = apply_add(state, args);
        if (is_error(out)) {
            discard(state);
        }
        return true;
    }
    if (cmd == "STEP") {
        record(state, cmd);
        out = apply_step(state, args);
        if (is_error(out)) {
            discard(state);
        }
        return true;
    }
    if (cmd == "HAZARD") {
        record(state, cmd);
        out = apply_hazard(state, args);
        if (is_error(out)) {
            discard(state);
        }
        return true;
    }
    if (cmd == "QUERY") {
        out = apply_query(state, args);
    } else if (cmd == "LIST") {
        out = apply_list(state, args);
    } else if (cmd == "RANK") {
        out = apply_rank(state, args);
    } else if (cmd == "SCORE") {
        out = apply_score(state, args);
    } else if (cmd == "STATS") {
        out = apply_stats(state, args);
    } else if (cmd == "TRACK") {
        out = apply_track(state, args);
    } else {
        out.push_back("ERR CMD");
    }
    return true;
}

int main() {
    RaceState state;
    string line;
    while (getline(cin, line)) {
        Lines out;
        if (!dispatch(state, line, out)) {
            return 0;
        }
        for (size_t i = 0; i < out.size(); ++i) {
            emit_line(out[i]);
        }
    }
    return 0;
}
