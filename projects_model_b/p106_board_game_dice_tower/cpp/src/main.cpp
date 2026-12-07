#include "common.hpp"
using namespace std;
using namespace engine;

string engine::dispatch_command(OperationEngine &engine, const string &command,
                                const Fields &fields) {
    if (command == "INIT") {
        return engine.op_init(fields);
    }
    if (command == "ROLL") {
        return engine.op_roll(fields);
    }
    if (command == "INSPECT") {
        return engine.op_inspect(fields);
    }
    if (command == "FILTER") {
        return engine.op_filter(fields);
    }
    if (command == "LEADERBOARD") {
        return engine.op_leaderboard(fields);
    }
    if (command == "UNDO") {
        return engine.op_undo(fields);
    }
    if (command == "STATS") {
        return engine.op_stats(fields);
    }
    throw ParseFailure(Status::Unknown);
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        string text;
        bool stop = false;
        try {
            ParsedLine parsed = lex_parse_line(line);
            if (parsed.command.empty()) {
                continue;
            }
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                if (parsed.fields.size() > 0) {
                    text = "ERR ARG";
                } else {
                    text = "BYE";
                    stop = true;
                }
            } else {
                text = dispatch_command(engine, parsed.command, parsed.fields);
            }
        } catch (const ParseFailure &failure) {
            text = "ERR " + lex_status_name(failure.code);
        }
        if (!text.empty()) {
            cout << text << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
