#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> args;
        if (!lex::commandParts(line, command, args)) {
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        Lines output = engine.dispatch(command, args);
        for (const string &entry : output) {
            cout << entry << '\n';
        }
    }
    return 0;
}
