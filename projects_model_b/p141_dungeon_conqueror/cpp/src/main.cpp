#include "common.hpp"

using namespace std;
using namespace engine;

int main(void) {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string verb = toUpper(tokens[0]);
        if (verb == "EXIT" || verb == "QUIT") {
            break;
        }
        vector<string> args;
        for (size_t i = 1; i < tokens.size(); ++i) {
            args.push_back(tokens[i]);
        }
        vector<Pair> pairs;
        if (parsePairs(args, pairs) != Status::Ok) {
            cout << "ERR SYNTAX" << '\n';
            continue;
        }
        Outcome out = engine.apply(verb, pairs);
        for (size_t i = 0; i < out.lines.size(); ++i) {
            cout << out.lines[i] << '\n';
        }
    }
    return 0;
}
