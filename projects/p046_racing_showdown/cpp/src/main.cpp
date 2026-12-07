#include "app.hpp"

#include <iostream>

using namespace std;

static string upper_verb(const string &raw) {
    string verb;
    for (size_t i = 0; i < raw.size(); ++i) {
        char ch = raw[i];
        if (ch >= 'a' && ch <= 'z') {
            verb.push_back(static_cast<char>(ch - 32));
        } else {
            verb.push_back(ch);
        }
    }
    return verb;
}

string dispatch(Garage &garage, Timeline &timeline, const string &verb,
                const vector<string> &args) {
    if (verb == "CAR") {
        Outcome outcome = cmd_car(garage, args);
        timeline_push(timeline, outcome);
        return outcome.text;
    }
    if (verb == "UPGRADE") {
        Outcome outcome = cmd_upgrade(garage, args);
        timeline_push(timeline, outcome);
        return outcome.text;
    }
    if (verb == "RACE") {
        Outcome outcome = cmd_race(garage, args);
        timeline_push(timeline, outcome);
        return outcome.text;
    }
    if (verb == "FEAT") {
        Outcome outcome = cmd_feat(garage, args);
        timeline_push(timeline, outcome);
        return outcome.text;
    }
    if (verb == "UNDO") {
        if (args.size() != 0) {
            return "ERR BAD_ARG";
        }
        string action = timeline_undo(timeline, garage);
        if (action.empty()) {
            return "ERR NO_UNDO";
        }
        return "OK UNDO " + action;
    }
    if (verb == "LIST") {
        return cmd_list(garage, args);
    }
    if (verb == "RANK") {
        return cmd_rank(garage, args);
    }
    if (verb == "STATS") {
        return cmd_stats(garage, args);
    }
    return "ERR BAD_CMD";
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Garage garage;
    Timeline timeline;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string verb = upper_verb(tokens[0]);
        if (verb == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        string block = dispatch(garage, timeline, verb, args);
        cout << block << "\n";
    }
    return 0;
}
