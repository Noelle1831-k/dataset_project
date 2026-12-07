#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> output = engine.dispatch(tokens);
        for (const string &entry : output) {
            cout << entry << '\n';
        }
    }
    return 0;
}
