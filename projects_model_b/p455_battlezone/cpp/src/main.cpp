#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    static const vector<string> COMMANDS = {
        "INIT", "REGISTER", "MOVE", "FIRE", "FILTER", "UNDO", "REPORT", "EXIT", "QUIT"
    };
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = split_line(raw);
        if (tokens.empty()) continue;
        string command = tokens[0];
        for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() > 1) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            cout << "OK EXIT\n";
            return 0;
        }
        if (find(COMMANDS.begin(), COMMANDS.end(), command) == COMMANDS.end()) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        for (const string &line : engine.execute(command, tokens)) cout << line << '\n';
    }
    return 0;
}
