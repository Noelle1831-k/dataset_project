#include "common.hpp"

using namespace std;
using namespace engine;

int main(void) {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        Tokens tokens;
        string err;
        if (!lex_line(line, tokens, err)) {
            cout << err << "\n";
            continue;
        }
        if (tokens.cmd.empty()) {
            continue;
        }
        if (tokens.cmd == "EXIT" || tokens.cmd == "QUIT") {
            break;
        }
        vector<string> lines;
        if (tokens.cmd == "FILTER") {
            lines = run_filter(engine.registry(), tokens.args);
        } else if (tokens.cmd == "LEADERBOARD") {
            lines = run_leaderboard(engine.registry(), tokens.args);
        } else {
            lines = engine.handle(tokens.cmd, tokens.args);
        }
        for (size_t i = 0; i < lines.size(); ++i) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}
