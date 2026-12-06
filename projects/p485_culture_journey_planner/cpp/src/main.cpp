#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(State &state, const vector<string> &parts) {
    const string &command = parts[0];
    if (command == "ADD_SITE") {
        return cmd_add_site(state, parts);
    }
    if (command == "ADD_TRIP") {
        return cmd_add_trip(state, parts);
    }
    if (command == "PLAN") {
        return cmd_plan(state, parts);
    }
    if (command == "UNPLAN") {
        return cmd_unplan(state, parts);
    }
    if (command == "RATE") {
        return cmd_rate(state, parts);
    }
    if (command == "UNDO") {
        if (parts.size() != 1) {
            return "ERR SYNTAX";
        }
        return cmd_undo(state);
    }
    if (command == "QUERY") {
        return cmd_query(state, parts);
    }
    if (command == "FIND") {
        return cmd_find(state, parts);
    }
    if (command == "TOP") {
        return cmd_top(state, parts);
    }
    if (command == "STATS") {
        return cmd_stats(state, parts);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    State state;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            if (parts.size() != 1) {
                cout << "ERR SYNTAX" << "\n";
                continue;
            }
            break;
        }
        cout << dispatch(state, parts) << "\n";
    }
    return 0;
}
