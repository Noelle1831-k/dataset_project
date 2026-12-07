#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(const vector<string> &tokens, Store &store, History &history) {
    const string &command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return add_vehicle(store, history, args);
    }
    if (command == "UPDATE") {
        return update_vehicle(store, history, args);
    }
    if (command == "DEL") {
        return delete_vehicle(store, history, args);
    }
    if (command == "RANK") {
        return rank_command(store, args);
    }
    if (command == "TRIP") {
        return trip_command(store, args);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        return stats_command(store);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        return history.undo(store);
    }
    return "ERR UNKNOWN";
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX" << "\n";
            continue;
        }
        cout << dispatch(tokens, store, history) << "\n";
    }
    return 0;
}
