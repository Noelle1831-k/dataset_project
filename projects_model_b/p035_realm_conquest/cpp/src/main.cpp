#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
struct Runtime {
    Registry registry;
    Journal journal;
    OperationEngine operations{registry, journal};
};

static pair<string, bool> handle_line(const string &line, Runtime &runtime) {
    vector<string> parts = lexer::tokenize(line);
    if (parts.empty()) {
        return {"", false};
    }
    map<string, string> args;
    if (!lexer::parse_pairs(vector<string>(parts.begin() + 1, parts.end()), args)) {
        return {"ERR BAD_ARGS", false};
    }
    string command = parts.front();
    if (command == "INIT") {
        return {runtime.operations.init_realm(args), false};
    }
    if (command == "RECRUIT") {
        return {runtime.operations.recruit(args), false};
    }
    if (command == "MARCH") {
        return {runtime.operations.march(args), false};
    }
    if (command == "ROLLBACK") {
        return {runtime.operations.rollback(args), false};
    }
    if (command == "FILTER") {
        return {search::select(runtime.registry, args), false};
    }
    if (command == "REPORT") {
        return {metrics::report(runtime.registry, args), false};
    }
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return {"ERR BAD_ARGS", false};
        }
        return {"OK EXIT", true};
    }
    return {"ERR UNKNOWN_CMD", false};
}

int run_cli() {
    Runtime runtime;
    string line;
    while (getline(cin, line)) {
        pair<string, bool> result = handle_line(line, runtime);
        if (!result.first.empty()) {
            cout << result.first << '\n';
        }
        if (result.second) {
            break;
        }
    }
    return 0;
}
}

int main() {
    return engine::run_cli();
}
