#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string render_error(const GameError& error) {
    if (!error.detail.empty()) {
        return "ERR " + error.code + " " + error.detail;
    }
    return "ERR " + error.code;
}

bool dispatch(OperationEngine& engine, const string& command,
              const map<string, string>& args, vector<string>& lines) {
    if (command == "EXIT" || command == "QUIT") {
        for (const auto& entry : args) {
            throw GameError("ARG", "key=" + entry.first);
        }
        return true;
    }
    if (command == "INIT") {
        lines = engine.init_colony(args);
        return false;
    }
    if (command == "BUILD") {
        lines = engine.build(args);
        return false;
    }
    if (command == "UPGRADE") {
        lines = engine.upgrade(args);
        return false;
    }
    if (command == "STEP") {
        lines = engine.step(args);
        return false;
    }
    if (command == "ROLLBACK") {
        lines = engine.rollback(args);
        return false;
    }
    if (command == "REPORT") {
        for (const auto& entry : args) {
            throw GameError("ARG", "key=" + entry.first);
        }
        if (!engine.initialized()) {
            throw GameError("STATE", "init_required");
        }
        lines = render_report(engine);
        return false;
    }
    if (command == "FILTER") {
        if (!engine.initialized()) {
            throw GameError("STATE", "init_required");
        }
        lines = filter_structures(engine.registry().items(), engine.state().planet, args);
        return false;
    }
    throw GameError("COMMAND", "cmd=" + lower_copy(command));
}
}  // namespace

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        try {
            const ParseResult parsed = parse_line(raw);
            if (parsed.blank) {
                continue;
            }
            if (!parsed.valid) {
                throw ParseError(parsed.error);
            }
            vector<string> lines;
            const bool stop = dispatch(engine, parsed.command, parsed.args, lines);
            if (stop) {
                break;
            }
            for (const string& line : lines) {
                cout << line << '\n';
            }
        } catch (const ParseError& error) {
            cout << "ERR " << error.message << '\n';
        } catch (const GameError& error) {
            cout << render_error(error) << '\n';
        }
    }
    return 0;
}
