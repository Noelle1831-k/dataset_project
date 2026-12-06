#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch(Store &store, const vector<string> &toks) {
    string cmd = upper_copy(toks[0]);
    if (cmd == "LEVEL") {
        return create_level(store, toks);
    }
    if (cmd == "SHOW") {
        return show_level(store, toks);
    }
    if (cmd == "ANSWER") {
        return answer_level(store, toks);
    }
    if (cmd == "HINT") {
        return request_hint(store, toks);
    }
    if (cmd == "UNDO") {
        return history_undo(store, toks);
    }
    if (cmd == "LIST") {
        return list_levels(store, toks);
    }
    if (cmd == "TOP") {
        return top_levels(store, toks);
    }
    if (cmd == "STATS") {
        return stats_report(store, toks);
    }
    return vector<string>{"ERR UNKNOWN_CMD"};
}

int run_stream() {
    Store store;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (upper_copy(toks[0]) == "QUIT") {
            return 0;
        }
        vector<string> out = dispatch(store, toks);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return run_stream();
}
