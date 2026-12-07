#include "app.hpp"

#include <iostream>

using namespace std;

static Rows dispatch(Store &st, History &hist, const string &cmd, const Args &args) {
    if (cmd == "ADD") {
        return op_add(st, hist, args);
    }
    if (cmd == "UPD") {
        return op_upd(st, hist, args);
    }
    if (cmd == "RETAG") {
        return op_retag(st, hist, args);
    }
    if (cmd == "DEL") {
        return op_del(st, hist, args);
    }
    if (cmd == "UNDO") {
        return op_undo(st, hist);
    }
    if (cmd == "GET") {
        return op_get(st, args);
    }
    if (cmd == "TOP") {
        return op_top(st, args);
    }
    if (cmd == "SEARCH") {
        return op_search(st, args);
    }
    if (cmd == "STATS") {
        return op_stats(st, args);
    }
    if (cmd == "WRAP") {
        return op_wrap(st, args);
    }
    return Rows{"ERR UNKNOWN"};
}

int main(void) {
    Store st = make_store();
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string cmd = tokens[0];
        Args args(tokens.begin() + 1, tokens.end());
        if (cmd == "QUIT") {
            break;
        }
        Rows rows = dispatch(st, hist, cmd, args);
        for (size_t i = 0; i < rows.size(); i++) {
            cout << rows[i] << "\n";
        }
    }
    return 0;
}
