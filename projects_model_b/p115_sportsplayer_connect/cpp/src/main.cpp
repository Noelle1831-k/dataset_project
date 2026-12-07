#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> output;
        try {
            output = execute(registry, journal, tokens, stop);
        } catch (const exception&) {
            output = {"ERR SYNTAX"};
            stop = false;
        }
        for (const string& row : output) {
            cout << row << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
