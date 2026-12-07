#include "app.hpp"

#include <iostream>

static vector<string> run_undo(AppState &state, const vector<string> &args) {
    if (args.size() != 1) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    if (lookup(state, args[0]) == NULL) {
        return err_line("NO_VIDEO");
    }
    string op;
    int affected = 0;
    if (!undo_video(state, args[0], op, affected)) {
        return err_line("NO_UNDO");
    }
    vector<string> lines;
    lines.push_back("OK UNDO " + args[0] + " " + op + " " + to_string(affected));
    return lines;
}

static vector<string> handle(AppState &state, const vector<string> &tokens) {
    string cmd = tokens[0];
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (cmd == "SETUP") {
        return do_setup(state, args);
    }
    if (cmd == "ADD") {
        return do_add(state, args);
    }
    if (cmd == "TRANS") {
        return do_trans(state, args);
    }
    if (cmd == "AUTO") {
        return do_auto(state, args);
    }
    if (cmd == "EDIT") {
        return do_edit(state, args);
    }
    if (cmd == "DEL") {
        return do_del(state, args);
    }
    if (cmd == "UNDO") {
        return run_undo(state, args);
    }
    if (cmd == "QUERY") {
        return run_query(state, args);
    }
    if (cmd == "RANK") {
        return run_rank(state, args);
    }
    if (cmd == "STATS") {
        return run_stats(state, args);
    }
    if (cmd == "EXPORT") {
        return run_export(state, args);
    }
    return err_line("UNKNOWN");
}

int run_cli() {
    AppState state;
    string line;
    bool running = true;
    while (running && getline(cin, line)) {
        vector<string> tokens;
        tokenize(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> out = handle(state, tokens);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    return run_cli();
}
