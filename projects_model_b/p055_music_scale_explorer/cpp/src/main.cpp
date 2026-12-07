#include "common.hpp"

using namespace std;
using namespace engine;

int main(void) {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens.front();
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            return 0;
        }
        CommandOutput output = engine.execute(command, args);
        for (const string &row : output.lines) {
            cout << row << '\n';
        }
    }
    return 0;
}
