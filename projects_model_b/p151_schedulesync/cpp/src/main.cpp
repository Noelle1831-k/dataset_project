#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
int runStream() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        const string &command = tokens[0];
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        Pairs pairs;
        if (!parsePairs(vector<string>(tokens.begin() + 1, tokens.end()),
                        pairs)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        try {
            const vector<string> lines = engine.handle(command, pairs);
            for (const string &output : lines) {
                cout << output << '\n';
            }
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    return runStream();
}
