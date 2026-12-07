#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(Operations &engine, const string &command,
                        const map<string, string> &pairs) {
    if (command == "ADD") {
        return engine.add(pairs);
    }
    if (command == "UPDATE") {
        return engine.update(pairs);
    }
    if (command == "REMOVE") {
        return engine.remove(pairs);
    }
    if (command == "PLAN") {
        return engine.plan(pairs);
    }
    if (command == "FILTER") {
        return engine.filter(pairs);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(pairs);
    }
    return vector<string>{"ERR COMMAND"};
}

}  // namespace

int main(void) {
    Registry registry;
    Operations engine(registry);
    string raw;
    while (getline(cin, raw)) {
        string line = trim_text(raw);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = upper_text(tokens.front());
        vector<string> tail(tokens.begin() + 1, tokens.end());
        if (command == "EXIT") {
            if (!tail.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            cout << "OK EXIT\n";
            return 0;
        }
        map<string, string> pairs;
        if (!parse_pairs(tail, pairs)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> lines;
        try {
            lines = dispatch(engine, command, pairs);
        } catch (...) {
            lines.push_back("ERR INTERNAL");
        }
        for (const string &output : lines) {
            cout << output << '\n';
        }
    }
    return 0;
}
