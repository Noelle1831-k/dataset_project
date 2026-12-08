#include "common.hpp"

using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::State: return "STATE";
        case Status::Bounds: return "BOUNDS";
        case Status::Dup: return "DUP";
        case Status::Full: return "FULL";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Occupied: return "OCCUPIED";
        case Status::Empty: return "EMPTY";
        default: return "SERVER";
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        Parsed parsed;
        Status status = lex_parse_line(line, parsed);
        if (status == Status::Empty) {
            continue;
        }
        if (status != Status::Ok) {
            cout << "ERR " << status_code(status) << "\n";
            continue;
        }
        if (parsed.command == "EXIT") {
            if (!parsed.args.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            cout << "BYE\n";
            break;
        }
        vector<string> lines;
        if (parsed.command == "REPORT") {
            if (!registry.initialized) {
                status = Status::State;
            } else {
                status = met_dispatch_report(registry, parsed, lines);
            }
        } else {
            status = operations.handle(parsed, lines);
        }
        if (status != Status::Ok) {
            cout << "ERR " << status_code(status) << "\n";
            continue;
        }
        for (const string &message : lines) {
            cout << message << "\n";
        }
    }
    return 0;
}
