#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string command;
        vector<string> args;
        if (!decodeLine(raw, command, args)) {
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR ARGS\n";
                continue;
            }
            break;
        }
        vector<string> response = engine.execute(command, args);
        for (const string &line : response) {
            cout << line << '\n';
        }
    }
    return 0;
}
