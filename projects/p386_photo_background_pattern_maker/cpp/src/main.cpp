#include "app.hpp"

vector<string> dispatch(App &app, const vector<string> &toks) {
    const string &cmd = toks[0];
    if (cmd == "INIT") {
        return cmd_init(app, toks);
    }
    if (cmd == "LAYER") {
        return cmd_layer(app, toks);
    }
    if (cmd == "ELEM") {
        return cmd_elem(app, toks);
    }
    if (cmd == "MOVE") {
        return cmd_move(app, toks);
    }
    if (cmd == "DEL") {
        return cmd_del(app, toks);
    }
    if (cmd == "RANK") {
        return handle_rank(app, toks);
    }
    if (cmd == "REPORT") {
        return handle_report(app, toks);
    }
    if (cmd == "UNDO") {
        return handle_undo(app, toks);
    }
    return {"ERR SYNTAX"};
}

void run() {
    App app;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        vector<string> out = dispatch(app, toks);
        for (size_t i = 0; i < out.size(); i++) {
            cout << out[i] << "\n";
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    run();
    return 0;
}
