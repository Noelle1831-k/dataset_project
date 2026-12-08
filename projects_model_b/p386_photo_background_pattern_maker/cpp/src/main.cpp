#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = splitLine(line);
        if (parts.empty()) {
            continue;
        }
        Response response;
        try {
            response = engine.handle(parts);
        } catch (...) {
            response.lines.push_back("ERR INTERNAL");
        }
        for (const string &output : response.lines) {
            cout << output << '\n';
        }
        if (response.stop) {
            break;
        }
    }
    return 0;
}
