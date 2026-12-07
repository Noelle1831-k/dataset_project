#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch_command(Store &store, SnapshotList &hist, const vector<string> &toks) {
    string cmd = toks[0];
    vector<string> args(toks.begin() + 1, toks.end());
    if (cmd == "DEF") {
        return handle_def(store, hist, args);
    }
    if (cmd == "STOP") {
        return handle_stop(store, hist, args);
    }
    if (cmd == "SET") {
        return handle_set(store, hist, args);
    }
    if (cmd == "DEL") {
        return handle_del(store, hist, args);
    }
    if (cmd == "UNDO") {
        return handle_undo(store, hist, args);
    }
    if (cmd == "SAMPLE") {
        return handle_sample(store, args);
    }
    if (cmd == "TOP") {
        return handle_top(store, args);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return vector<string>(1, "ERR ARG");
        }
        return stats_lines(store);
    }
    return vector<string>(1, "ERR CMD");
}

int main(void) {
    Store store;
    SnapshotList hist;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = split_tokens(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        vector<string> out = dispatch_command(store, hist, toks);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
