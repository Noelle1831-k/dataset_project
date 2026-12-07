#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;
using namespace app;

static void emit(const vector<string> &lines) {
    for (const string &line : lines) {
        cout << line << '\n';
    }
}

int main(void) {
    State state;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (tokens[0] == "ADD") {
            cout << cmdAdd(state, args) << '\n';
        } else if (tokens[0] == "UPDATE") {
            cout << cmdUpdate(state, args) << '\n';
        } else if (tokens[0] == "DEL") {
            cout << cmdDel(state, args) << '\n';
        } else if (tokens[0] == "UNDO") {
            if (args.size() != 1) {
                cout << "ERR ARG\n";
                continue;
            }
            long long amount = 0;
            if (!parseInteger(args[0], amount)) {
                cout << "ERR ARG\n";
                continue;
            }
            cout << cmdUndo(state, amount) << '\n';
        } else if (tokens[0] == "LIST") {
            emit(cmdList(state, args));
        } else if (tokens[0] == "RANK") {
            emit(cmdRank(state, args));
        } else if (tokens[0] == "STATS") {
            emit(cmdStats(state, args));
        } else {
            cout << "ERR CMD\n";
        }
    }
    return 0;
}
