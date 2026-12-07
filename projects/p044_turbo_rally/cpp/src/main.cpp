#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

static bool is_mutator(const string &cmd) {
    return cmd == "INIT" || cmd == "ADD" || cmd == "DEL" || cmd == "RUN";
}

static vector<string> dispatch(Store &store, History &history,
                               const vector<string> &tokens, bool &changed) {
    string cmd = tokens[0];
    if (cmd == "INIT") {
        return do_init(store, tokens, changed);
    }
    if (cmd == "ADD") {
        return do_add(store, tokens, changed);
    }
    if (cmd == "DEL") {
        return do_del(store, tokens, changed);
    }
    if (cmd == "RUN") {
        return do_run(store, tokens, changed);
    }
    if (cmd == "UNDO") {
        return do_undo(store, history, tokens, changed);
    }
    if (cmd == "QUERY") {
        return do_query(store, tokens, changed);
    }
    if (cmd == "RANK") {
        return do_rank(store, tokens, changed);
    }
    if (cmd == "STATS") {
        return do_stats(store, tokens, changed);
    }
    changed = false;
    return {ERR_CMD};
}

int main() {
    Store store;
    History history;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        bool mutating = is_mutator(tokens[0]);
        if (mutating) {
            history.push(store);
        }
        bool changed = false;
        vector<string> lines = dispatch(store, history, tokens, changed);
        if (mutating && !changed) {
            history.drop();
        }
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}
