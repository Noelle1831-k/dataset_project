#include "common.hpp"

#include <cctype>
#include <iostream>

using namespace std;
using namespace engine;

namespace {

const char *TERMINATORS[] = {"EXIT", "QUIT"};

bool is_terminator(const string &verb) {
    for (const char *name : TERMINATORS) {
        if (verb == name) {
            return true;
        }
    }
    return false;
}

bool blank_line(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

Outcome route(OperationEngine &engine, const string &line) {
    Outcome outcome;
    try {
        ParsedLine parsed = parse_line(line);
        if (is_terminator(parsed.verb)) {
            outcome.stop = true;
            return outcome;
        }
        outcome.lines = engine.handle(parsed.verb, parsed.fields);
    } catch (const ProtocolError &err) {
        outcome.lines.push_back(string("ERR ") + code_token(err.code()));
    }
    return outcome;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (blank_line(line)) {
            continue;
        }
        Outcome outcome = route(engine, line);
        for (const string &text : outcome.lines) {
            cout << text << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    cout.flush();
    return 0;
}
