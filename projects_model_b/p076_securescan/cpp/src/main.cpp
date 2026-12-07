#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

int main() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lexTokenize(line);
        if (tokens.empty()) {
            continue;
        }
        const string &command = tokens[0];
        Result result;
        bool shouldStop = false;
        if (command == "REGISTER") {
            result = opsRegister(registry, journal, tokens);
        } else if (command == "UPDATE") {
            result = opsUpdate(registry, journal, tokens);
        } else if (command == "REMOVE") {
            result = opsRemove(registry, journal, tokens);
        } else if (command == "ROLLBACK") {
            result = opsRollback(registry, journal, tokens);
        } else if (command == "FILTER") {
            result = srchFilter(registry, tokens);
        } else if (command == "LEADERBOARD") {
            result = srchLeaderboard(registry, tokens);
        } else if (command == "REPORT") {
            result = metReport(registry, tokens);
        } else if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() > 1) {
                result = resErr("SYNTAX");
            } else {
                shouldStop = true;
            }
        } else {
            result = resErr("UNKNOWN");
        }
        if (shouldStop) {
            break;
        }
        if (!result.ok) {
            cout << "ERR " << result.err << "\n";
        } else {
            for (const string &output : result.lines) {
                cout << output << "\n";
            }
        }
    }
    return 0;
}
