#include <iostream>
#include <string>

#include "core.hpp"

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Engine eng;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        string res = eng.run(line);
        if (!res.empty()) {
            cout << res << "\n";
        }
    }
    return 0;
}
