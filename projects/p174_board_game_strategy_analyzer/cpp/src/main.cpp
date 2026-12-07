#include "app.hpp"

#include <iostream>
#include <string>

using namespace std;

static vector<string> handle_init(Store &store, History &history, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    int lanes = 0;
    int capacity = 0;
    if (!parse_int(argv[0], lanes) || !parse_int(argv[1], capacity)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!in_range(lanes, 1, 8) || !in_range(capacity, 1, 4096)) {
        out.push_back("ERR ARG");
        return out;
    }
    store.reset(lanes, capacity);
    history.clear();
    out.push_back("OK INIT " + to_string(lanes) + " " + to_string(capacity));
    return out;
}

static vector<string> handle_undo(Store &store, History &history, const vector<string> &argv) {
    vector<string> out;
    int steps = 0;
    if (argv.size() != 1 || !parse_int(argv[0], steps)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!in_range(steps, 1, 64)) {
        out.push_back("ERR ARG");
        return out;
    }
    int applied = history.undo(steps, store);
    out.push_back("OK UNDO " + to_string(applied));
    return out;
}

static vector<string> dispatch(Store &store, History &history, const string &cmd, const vector<string> &argv) {
    vector<string> out;
    if (cmd == "STATS") {
        if (!argv.empty()) {
            out.push_back("ERR ARG");
        } else {
            out.push_back(format_stats(store));
        }
        return out;
    }
    if (cmd == "EVAL" || cmd == "STATE") {
        if (argv.size() != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        int sid = 0;
        bool ok = parse_int(argv[0], sid);
        Strategy *strat = ok ? store.get(sid) : NULL;
        if (strat == NULL) {
            out.push_back("ERR NO_ID");
            return out;
        }
        out.push_back(cmd == "EVAL" ? format_eval(*strat) : format_state(*strat));
        return out;
    }
    if (cmd == "ADD") {
        out.push_back(add_strategy(store, history, argv));
        return out;
    }
    if (cmd == "MOVE") {
        out.push_back(move_strategy(store, history, argv));
        return out;
    }
    if (cmd == "DEL") {
        out.push_back(delete_strategy(store, history, argv));
        return out;
    }
    if (cmd == "INIT") {
        return handle_init(store, history, argv);
    }
    if (cmd == "UNDO") {
        return handle_undo(store, history, argv);
    }
    if (cmd == "QUERY") {
        return run_query(store, argv);
    }
    out.push_back("ERR CMD");
    return out;
}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        string cmd = upper_command(parts[0]);
        if (cmd == "QUIT") {
            cout << "BYE\n";
            return 0;
        }
        vector<string> argv(parts.begin() + 1, parts.end());
        vector<string> out;
        try {
            out = dispatch(store, history, cmd, argv);
        } catch (...) {
            out.clear();
            out.push_back("ERR ARG");
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
