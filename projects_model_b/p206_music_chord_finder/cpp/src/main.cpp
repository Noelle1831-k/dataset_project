#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Result route(OperationEngine &engine, const string &command, const Args &args) {
    if (command == "ADD") {
        return engine.add(args);
    }
    if (command == "UPDATE") {
        return engine.update(args);
    }
    if (command == "REMOVE") {
        return engine.remove(args);
    }
    if (command == "INSPECT") {
        return engine.inspect(args);
    }
    if (command == "FILTER") {
        return srch_filter(engine.registry().ordered(), args);
    }
    if (command == "REPORT") {
        return args.empty() ? met_report(engine.registry().ordered())
            : fail(Status::BadArg);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(args);
    }
    return fail(Status::Syntax);
}

}  // namespace

int main(void) {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        const ParsedLine parsed = lex_decode(raw);
        if (parsed.is_empty) {
            continue;
        }
        if (parsed.status != Status::Ok) {
            cout << status_text(parsed.status) << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (parsed.args.empty()) {
                break;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        const Result result = route(engine, parsed.command, parsed.args);
        for (const string &line : result.lines) {
            cout << line << '\n';
        }
    }
    return 0;
}
