#include "app.hpp"

#include <iostream>

using namespace std;

static int expected_tokens(const string &command) {
    if (command == "ADD") {
        return 6;
    }
    if (command == "UPDATE") {
        return 4;
    }
    if (command == "DEL") {
        return 2;
    }
    if (command == "UNDO") {
        return 1;
    }
    if (command == "LIST") {
        return 2;
    }
    if (command == "RANK") {
        return 2;
    }
    if (command == "STATS") {
        return 1;
    }
    if (command == "TREND") {
        return 3;
    }
    return 0;
}

static void dispatch(App &app, const vector<string> &toks) {
    const string &command = toks[0];
    int expected = expected_tokens(command);
    if (expected == 0) {
        cout << "ERR UNKNOWN_CMD" << "\n";
        return;
    }
    if ((int)toks.size() != expected) {
        cout << "ERR SYNTAX" << "\n";
        return;
    }
    if (command == "ADD") {
        handle_add(app, toks);
        return;
    }
    if (command == "UPDATE") {
        handle_update(app, toks);
        return;
    }
    if (command == "DEL") {
        handle_del(app, toks);
        return;
    }
    if (command == "UNDO") {
        handle_undo(app);
        return;
    }
    if (command == "LIST") {
        handle_list(app, toks);
        return;
    }
    if (command == "RANK") {
        handle_rank(app, toks);
        return;
    }
    if (command == "STATS") {
        handle_stats(app);
        return;
    }
    handle_trend(app, toks);
}

int main(void) {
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
        dispatch(app, toks);
    }
    return 0;
}
