#include "common.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
            break;
        }
        string output = engine.execute(tokens);
        if (!output.empty()) {
            cout << output << '\n';
        }
    }
    return 0;
}
