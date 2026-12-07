#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine runner(registry, journal);
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!split_tokens(line, tokens)) {
            continue;
        }
        string command;
        map<string, string> pairs;
        if (!parse_command(tokens, command, pairs)) {
            output.push_back("ERR SYNTAX");
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        const vector<string> emitted = runner.execute(command, pairs);
        output.insert(output.end(), emitted.begin(), emitted.end());
    }
    for (const string &row : output) {
        cout << row << "\n";
    }
    return 0;
}
