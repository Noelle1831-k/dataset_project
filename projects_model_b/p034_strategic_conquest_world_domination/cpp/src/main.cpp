#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

Result handleReport(const Engine& engine) {
    if (!engine.state.initialized) return failure("NOT_INIT");
    return success({renderReport(engine.state)});
}

Result dispatch(Engine& engine, const string& verb, const Args& args) {
    if (verb == "INIT") return engine.init(args);
    if (verb == "RECRUIT") return engine.recruit(args);
    if (verb == "MARCH") return engine.march(args);
    if (verb == "FORTIFY") return engine.fortify(args);
    if (verb == "TICK") return engine.tick(args);
    if (verb == "ROLLBACK") return engine.rollback(args);
    if (verb == "INSPECT") return engine.inspect(args);
    if (verb == "FILTER") return handleFilter(args, engine.state.registry);
    if (verb == "LEADERBOARD") return handleLeaderboard(args, engine.state.registry);
    if (verb == "REPORT") return handleReport(engine);
    return failure("UNKNOWN_CMD");
}

int main() {
    Engine engine;
    vector<string> out;
    string line;
    while (getline(cin, line)) {
        string verb;
        string code;
        Args args;
        Status status = parseLine(line, &verb, &args, &code);
        if (status == Status::Empty) continue;
        if (status != Status::Ok) {
            out.push_back("ERR " + code);
            continue;
        }
        if (verb == "EXIT" || verb == "QUIT") {
            out.push_back("BYE");
            break;
        }
        Result result = dispatch(engine, verb, args);
        if (result.ok()) {
            for (const string& row : result.lines) out.push_back(row);
        } else {
            out.push_back("ERR " + result.code);
        }
    }
    for (const string& row : out) cout << row << '\n';
    return 0;
}
