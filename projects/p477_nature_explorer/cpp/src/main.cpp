#include "app.hpp"

#include <iostream>

using namespace std;

static bool execute_line(Store &store, History &history,
                         const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return false;
    }
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        if (args.empty()) {
            return true;
        }
        cout << "ERR ARG\n";
    } else if (command == "ADD") {
        cmd_add(store, history, args);
    } else if (command == "UPDATE") {
        cmd_update(store, history, args);
    } else if (command == "DEL") {
        cmd_delete(store, history, args);
    } else if (command == "LIST") {
        cmd_list(store, args);
    } else if (command == "RANK") {
        cmd_rank(store, args);
    } else if (command == "STATS") {
        cmd_stats(store, args);
    } else if (command == "UNDO") {
        if (!args.empty()) {
            cout << "ERR ARG\n";
        } else {
            string undone;
            if (undo_last(history, store, undone)) {
                cout << "OK UNDO " << undone << '\n';
            } else {
                cout << "ERR EMPTY\n";
            }
        }
    } else {
        cout << "ERR CMD\n";
    }
    return false;
}

int run_protocol() {
    Store store;
    store.next_id = 1;
    History history;
    string line;
    while (getline(cin, line)) {
        if (execute_line(store, history, line)) {
            return 0;
        }
    }
    return 0;
}

int main() {
    return run_protocol();
}
