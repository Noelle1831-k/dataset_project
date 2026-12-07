#include "common.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        ParseResult parsed = lex_parse(line);
        if (!parsed.ok) {
            if (parsed.error == Status::Empty) {
                continue;
            }
            cout << "ERR " << status_code(parsed.error) << "\n";
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            break;
        }
        vector<string> lines = engine.execute(parsed.command, parsed.args);
        for (const string &output : lines) {
            cout << output << "\n";
        }
    }
    return 0;
}
