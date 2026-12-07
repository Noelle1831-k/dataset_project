#include "common.hpp"

using namespace std;
using namespace engine;

static string trimLine(const string& raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin])) != 0) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1])) != 0) {
        end -= 1;
    }
    return raw.substr(begin, end - begin);
}

static bool knownCommand(const string& command) {
    const char* names[] = {"INIT", "REGISTER", "LOADOUT", "RUN", "ROLLBACK", "LEADERBOARD", "EXIT"};
    for (const char* name : names) {
        if (command == name) {
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        string command = tokens[0];
        if (!knownCommand(command)) {
            cout << "ERR UNKNOWN_CMD" << '\n';
            continue;
        }
        if (command == "EXIT") {
            if (tokens.size() > 1) {
                cout << "ERR SYNTAX" << '\n';
                continue;
            }
            return 0;
        }
        vector<string> rest(tokens.begin() + 1, tokens.end());
        ParseResult parsed = parseFields(rest);
        if (!parsed.ok) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        if (command != "INIT" && !engine.world.initialized) {
            cout << "ERR NO_INIT" << '\n';
            continue;
        }
        Outcome outcome = engine.execute(command, parsed.fields);
        for (const string& lineOut : outcome.lines) {
            cout << lineOut << '\n';
        }
    }
    return 0;
}
