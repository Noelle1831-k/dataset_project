#include "core.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    LedgerEngine engine;
    string line;
    vector<string> out_lines;
    while (getline(cin, line)) {
        if (engine.process_line(line, out_lines)) {
            break;
        }
    }
    for (size_t i = 0; i < out_lines.size(); i++) {
        cout << out_lines[i] << '\n';
    }
    return 0;
}
