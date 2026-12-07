#include "app.hpp"

#include <iostream>

using namespace std;

Lines cmd_undo(Store &store, History &hist,
               const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {err("BAD_SYNTAX")};
    }
    if (hist.empty()) {
        return {err("EMPTY_HISTORY")};
    }
    string label;
    hist.undo(store, label);
    return {"OK UNDO " + label + " kingdoms=" + to_string(store.count())};
}

Lines handle(Store &store, History &hist,
             const vector<string> &tokens) {
    string verb = keyword(tokens[0]);
    if (verb == "init") {
        return cmd_init(store, hist, tokens);
    }
    if (verb == "build") {
        return cmd_build(store, hist, tokens);
    }
    if (verb == "research") {
        return cmd_research(store, hist, tokens);
    }
    if (verb == "recruit") {
        return cmd_recruit(store, hist, tokens);
    }
    if (verb == "attack") {
        return cmd_attack(store, hist, tokens);
    }
    if (verb == "tick") {
        return cmd_tick(store, hist, tokens);
    }
    if (verb == "undo") {
        return cmd_undo(store, hist, tokens);
    }
    if (verb == "query") {
        return dispatch_query(store, tokens);
    }
    return {err("UNKNOWN_CMD")};
}

int main(void) {
    Store store;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (keyword(tokens[0]) == "quit") {
            break;
        }
        Lines produced = handle(store, hist, tokens);
        for (size_t i = 0; i < produced.size(); ++i) {
            cout << produced[i] << "\n";
        }
    }
    return 0;
}
