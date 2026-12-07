#include "app.hpp"

#include <iostream>

using namespace std;

string cmd_init(Squadron &sq, const vector<string> &args, History &hist) {
    if (args.size() != 4) {
        return "ERR ARG";
    }
    string name;
    int credits = 0;
    int fuel = 0;
    if (!parse_word(args[1], 20, name)) {
        return "ERR ARG";
    }
    if (!parse_int(args[2], 0, MAX_CREDITS, credits) || !parse_int(args[3], 0, MAX_FUEL, fuel)) {
        return "ERR ARG";
    }
    hist.clear();
    sq.reset(name, credits, fuel);
    return "OK INIT " + name + " " + to_string(credits) + " " + to_string(fuel);
}

string cmd_state(Squadron &sq) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    return "OK STATE " + sq.name + " " + to_string(sq.credits) + " " + to_string(sq.fuel) + " " + to_string(sq.turn) + " " + to_string(sq.count()) + " " + to_string(sq.total_power());
}

string dispatch(Squadron &sq, History &hist, const vector<string> &args) {
    string key = args[0];
    for (size_t i = 0; i < key.size(); i += 1) {
        if (key[i] >= 'a' && key[i] <= 'z') {
            key[i] = key[i] - 32;
        }
    }
    if (key == "INIT") {
        return cmd_init(sq, args, hist);
    }
    if (key == "ADD") {
        return cmd_add(sq, args, hist);
    }
    if (key == "UPGRADE") {
        return cmd_upgrade(sq, args, hist);
    }
    if (key == "MISSION") {
        return cmd_mission(sq, args, hist);
    }
    if (key == "UNDO") {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        return cmd_undo(sq, hist);
    }
    if (key == "RANK") {
        return cmd_rank(sq, args);
    }
    if (key == "QUERY") {
        return cmd_query(sq, args);
    }
    if (key == "STATS") {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        return cmd_stats(sq);
    }
    if (key == "STATE") {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        return cmd_state(sq);
    }
    return "ERR CMD";
}

int main() {
    Squadron sq;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> args = tokenize(line);
        if (args.empty()) {
            continue;
        }
        string key = args[0];
        for (size_t i = 0; i < key.size(); i += 1) {
            if (key[i] >= 'a' && key[i] <= 'z') {
                key[i] = key[i] - 32;
            }
        }
        if (key == "QUIT") {
            break;
        }
        string output = dispatch(sq, hist, args);
        if (!output.empty()) {
            cout << output << "\n";
        }
    }
    return 0;
}
