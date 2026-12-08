#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    Registry registry;
    Journal journal;
    Planner planner(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n\v\f") == string::npos) {
            continue;
        }
        try {
            ParsedLine parsed = lex_parse(line);
            if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") {
                break;
            }
            vector<string> rows = planner.dispatch(parsed.cmd, parsed.args);
            for (const string &row : rows) {
                cout << row << '\n';
            }
        } catch (const CliError &err) {
            cout << "ERR " << err.code << '\n';
        }
    }
    return 0;
}
