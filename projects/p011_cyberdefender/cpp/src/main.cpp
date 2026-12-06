#include <iostream>
#include <string>

#include "core.hpp"

using namespace std;

static bool is_blank(const string &text) {
    for (char ch : text) {
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    Store store;
    string raw;
    while (getline(cin, raw)) {
        vector<string> words = tokenize(raw);
        if (words.empty()) {
            continue;
        }
        if (words.size() == 1 && words[0] == "QUIT") {
            break;
        }
        if (is_blank(raw)) {
            continue;
        }
        string out = execute(store, raw);
        if (!out.empty()) {
            cout << out << "\n";
        }
    }
    return 0;
}
