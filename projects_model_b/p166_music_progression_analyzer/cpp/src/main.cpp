#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {
vector<string> route(OperationEngine &engine, Registry &registry,
                     const string &command, const Args &args, bool &stop) {
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            throw EngineError("BAD_ARG");
        }
        stop = true;
        return {};
    }
    if (command == "DEFINE") {
        return engine.define(args);
    }
    if (command == "UPDATE") {
        return engine.update(args);
    }
    if (command == "REMOVE") {
        return engine.remove(args);
    }
    if (command == "FILTER") {
        return applyFilter(registry, args);
    }
    if (command == "REPORT") {
        return applyReport(registry, args);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(args);
    }
    throw EngineError("UNKNOWN_COMMAND");
}
} // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        try {
            ParsedLine parsed = parseLine(raw);
            if (parsed.command.empty()) {
                continue;
            }
            bool stop = false;
            vector<string> lines = route(engine, registry, parsed.command, parsed.args, stop);
            for (const string &line : lines) {
                cout << line << '\n';
            }
            if (stop) {
                break;
            }
        } catch (const EngineError &failure) {
            cout << "ERR " << failure.reason() << '\n';
        }
    }
    return 0;
}
