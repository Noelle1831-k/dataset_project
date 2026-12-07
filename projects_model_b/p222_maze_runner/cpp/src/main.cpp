#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Result route(OperationEngine &engine, const string &command,
             const vector<string> &args) {
    if (!is_command(command)) {
        return failure("UNKNOWN");
    }
    KeyValues kv;
    if (!parse_keyvals(args, kv)) {
        return failure("BAD_ARG");
    }
    if (command == "INIT") {
        return engine.handle_init(kv);
    }
    if (command == "MOVE") {
        return engine.handle_move(kv);
    }
    if (command == "COLLECT") {
        return engine.handle_collect(kv);
    }
    if (command == "UNDO") {
        return engine.handle_undo(kv);
    }
    if (command == "QUERY") {
        return run_query(engine.registry, kv);
    }
    if (!args.empty()) {
        return failure("BAD_ARG");
    }
    if (!engine.registry.ready) {
        return failure("NO_INIT");
    }
    if (command == "STATE") {
        return success(render_state(engine.registry));
    }
    if (command == "SCORE") {
        return success(render_score(engine.registry));
    }
    return success(render_stats(engine.registry));
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    vector<string> output;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        string command;
        vector<string> args;
        if (!split_command(tokens, command, args)) {
            continue;
        }
        if (is_exit_word(command)) {
            break;
        }
        const Result result = route(engine, command, args);
        for (size_t i = 0; i < result.lines.size(); ++i) {
            output.push_back(result.lines[i]);
        }
    }
    for (size_t i = 0; i < output.size(); ++i) {
        cout << output[i] << '\n';
    }
    return 0;
}
