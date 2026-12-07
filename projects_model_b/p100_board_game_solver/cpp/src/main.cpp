#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Result route(OperationEngine& engine, const string& command,
             const map<string, string>& args) {
    if (command == "INIT") {
        return engine.initialize(args);
    }
    if (command == "ADD") {
        return engine.add_unit(args);
    }
    if (command == "MOVE") {
        return engine.move_unit(args);
    }
    if (command == "FILTER") {
        return search_filter(engine, args);
    }
    if (command == "RANK") {
        return search_rank(engine, args);
    }
    if (command == "REPORT") {
        if (lex_has(args, "id")) {
            return metrics_unit_report(engine, args);
        }
        return metrics_report(engine, args);
    }
    if (command == "UNDO") {
        return engine.undo(args);
    }
    Result result;
    result.err = "UNKNOWN";
    return result;
}

void render(const Result& result) {
    if (!result.err.empty()) {
        cout << "ERR " << result.err << '\n';
        return;
    }
    for (const string& line : result.lines) {
        cout << line << '\n';
    }
}

int run_cli() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        const ParsedLine parsed = lex_parse_line(line);
        if (parsed.blank) {
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            break;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        render(route(engine, parsed.command, parsed.args));
    }
    return 0;
}

}  // namespace

int main() {
    return run_cli();
}
