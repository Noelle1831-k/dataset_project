/* stdin -> stdout dispatcher and execution loop for the caption engine. */

#include "app.hpp"

vector<string> dispatch(Store &store, History &history, const string &cmd,
                        const vector<string> &args) {
    if (cmd == "ADD" || cmd == "SEG" || cmd == "GEN" || cmd == "DEL") {
        return apply_mutation(store, history, cmd, args);
    }
    if (cmd == "UNDO") {
        return handle_undo(store, history);
    }
    if (cmd == "LIST") {
        return handle_list(store, args);
    }
    if (cmd == "TOP") {
        return handle_top(store, args);
    }
    if (cmd == "STATS") {
        return handle_stats(store, args);
    }
    return vector<string>{"ERR SYNTAX"};
}

int run_engine() {
    Store store = new_store();
    History history;
    history_init(history);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string cmd = tokens[0];
        for (size_t i = 0; i < cmd.size(); i += 1) {
            cmd[i] = static_cast<char>(toupper(static_cast<unsigned char>(cmd[i])));
        }
        if (cmd == "QUIT") {
            break;
        }
        vector<string> args;
        for (size_t i = 1; i < tokens.size(); i += 1) {
            args.push_back(tokens[i]);
        }
        for (const string &row : dispatch(store, history, cmd, args)) {
            cout << row << "\n";
        }
    }
    return 0;
}

int main() {
    return run_engine();
}
