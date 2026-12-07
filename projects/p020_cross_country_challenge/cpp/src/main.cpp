#include "app.hpp"

#include <iostream>

using namespace std;

static bool knownCommand(const string &command) {
    return command == "INIT" || command == "ADD" || command == "STEP" ||
           command == "UNDO" || command == "QUERY" || command == "RANK" ||
           command == "STATS" || command == "QUIT";
}

static string handleInit(Race &race, History &history,
                         const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    long long track_len = 0;
    if (!parseInteger(args[0], track_len)) {
        return "ERR TYPE";
    }
    if (track_len < 1 || track_len > 1000000) {
        return "ERR RANGE";
    }
    if (!history.push(race)) {
        return "ERR HISTORY_FULL";
    }
    race.initialize(static_cast<int>(track_len));
    return "OK INIT " + to_string(track_len);
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Race race;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!tokenizeLine(line, tokens)) {
            cout << "ERR LINE" << '\n';
            continue;
        }
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (!knownCommand(command)) {
            cout << "ERR UNKNOWN_CMD" << '\n';
            continue;
        }
        if (command == "QUIT") {
            cout << "BYE" << '\n';
            break;
        }
        if (command == "INIT") {
            cout << handleInit(race, history, args) << '\n';
            continue;
        }
        if (!race.initialized) {
            cout << "ERR NO_INIT" << '\n';
            continue;
        }
        if (command == "ADD") {
            cout << addVehicle(race, history, args) << '\n';
        } else if (command == "STEP") {
            cout << stepVehicle(race, history, args) << '\n';
        } else if (command == "UNDO") {
            cout << history.undo(args, race) << '\n';
        } else if (command == "QUERY") {
            cout << queryVehicle(race, args) << '\n';
        } else if (command == "RANK") {
            cout << formatRank(race, args) << '\n';
        } else if (command == "STATS") {
            if (args.empty()) {
                cout << formatStats(race) << '\n';
            } else {
                cout << "ERR ARG_COUNT" << '\n';
            }
        }
    }
    return 0;
}
