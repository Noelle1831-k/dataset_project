#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

string errorCode(Status status) {
    if (status == Status::BadArg) {
        return "ARG";
    }
    if (status == Status::NotFound) {
        return "NOT_FOUND";
    }
    if (status == Status::Range) {
        return "RANGE";
    }
    if (status == Status::State) {
        return "STATE";
    }
    if (status == Status::Exists) {
        return "EXISTS";
    }
    return "SYNTAX";
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        ParsedLine line;
        Status status = lex_parse(raw, line);
        if (status == Status::Empty) {
            continue;
        }
        if (status != Status::Ok) {
            cout << "ERR " << errorCode(status) << "\n";
            continue;
        }
        if (line.command == "EXIT" || line.command == "QUIT") {
            cout << "BYE\n";
            break;
        }
        string output;
        status = engine.execute(line, output);
        if (status == Status::Ok) {
            cout << output << "\n";
        } else {
            cout << "ERR " << errorCode(status) << "\n";
        }
    }
    return 0;
}
