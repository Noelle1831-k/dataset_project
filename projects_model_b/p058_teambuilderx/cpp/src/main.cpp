#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        string command = tokens.front();
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR BAD_SYNTAX\n";
                continue;
            }
            return 0;
        }
        string out;
        string error;
        if (engine.dispatch(command, args, out, error)) {
            cout << out << "\n";
        } else {
            cout << "ERR " << error << "\n";
        }
    }
    return 0;
}
