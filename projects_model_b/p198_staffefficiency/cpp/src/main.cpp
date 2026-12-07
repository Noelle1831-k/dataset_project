#include "common.hpp"

using namespace std;
using namespace engine;

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_split(line);
        if (tokens.empty()) {
            continue;
        }
        string command = lex_command(tokens);
        if (find(EXITS.begin(), EXITS.end(), command) != EXITS.end()) {
            break;
        }
        if (find(COMMANDS.begin(), COMMANDS.end(), command) == COMMANDS.end()) {
            cout << "ERR COMMAND\n";
            continue;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "FILTER") {
            for (const string &output : srch_filter(registry, args)) {
                cout << output << '\n';
            }
        } else if (command == "REPORT") {
            cout << met_report(registry, args) << '\n';
        } else {
            cout << operations.apply(command, args).line << '\n';
        }
    }
    return 0;
}
