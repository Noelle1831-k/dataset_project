#include "common.hpp"
using namespace std;
using namespace engine;

static bool execute(Operations &operations, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) { return false; }
    string command = tokens[0];
    for (char &letter : command) { letter = static_cast<char>(toupper(letter)); }
    vector<string> args(tokens.begin() + 1, tokens.end());
    vector<string> output;
    bool stop = false;
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
    } else if (command == "INIT") {
        output = operations.init(args);
    } else if (command == "DIVE") {
        output = operations.dive(args);
    } else if (command == "COLLECT") {
        output = operations.collect(args);
    } else if (command == "SURFACE") {
        output = operations.surface(args);
    } else if (command == "ROLLBACK") {
        output = operations.rollback(args);
    } else if (command == "REPORT") {
        output = render_report(operations, args);
    } else {
        output = {"ERR CMD " + command};
    }
    for (const string &row : output) { cout << row << '\n'; }
    return stop;
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry(nullptr);
    Journal journal;
    Operations operations(registry, journal);
    registry.bind(&operations.state());
    string line;
    while (getline(cin, line)) {
        if (execute(operations, line)) { break; }
    }
    return 0;
}
