#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

static string dispatch(OperationEngine &engine, const LexLine &line) {
    string command = line.command;
    if (command == "REPORT") {
        try {
            lex_no_fields(line);
        } catch (...) {
            return "ERR BAD_ARG";
        }
        return metrics_report(engine.state);
    }
    if (command == "INIT") {
        return engine.initialize(line);
    }
    if (command == "BOOK") {
        return engine.book(line);
    }
    if (command == "MODIFY") {
        return engine.modify(line);
    }
    if (command == "CANCEL") {
        return engine.cancel(line);
    }
    if (command == "STEP") {
        return engine.advance(line);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(line);
    }
    return "ERR BAD_ARG";
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        LexLine line;
        bool present = false;
        try {
            present = lex_parse(raw, line);
        } catch (...) {
            cout << "ERR BAD_ARG\n";
            continue;
        }
        if (!present) {
            continue;
        }
        if (line.command == "EXIT" || line.command == "QUIT") {
            break;
        }
        for (char letter : line.command) {
            if (!isupper(static_cast<unsigned char>(letter)) && letter != '_') {
                cout << "ERR BAD_ARG\n";
                continue;
            }
        }
        cout << dispatch(engine, line) << '\n';
    }
    return 0;
}
