#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine &engine, Repository &repo,
                               const string &command, const string &rest) {
    if (command == "REGISTER") {
        return engine.handle_register(rest);
    }
    if (command == "LINE") {
        return engine.handle_line(rest);
    }
    if (command == "UPDATE") {
        return engine.handle_update(rest);
    }
    if (command == "REMOVE") {
        return engine.handle_remove(rest);
    }
    if (command == "REPORT") {
        return engine.handle_report(rest);
    }
    if (command == "ROLLBACK") {
        return engine.handle_rollback(rest);
    }
    if (command == "LEADERBOARD") {
        Pairs pairs;
        try {
            pairs = split_pairs(rest);
        } catch (const EngineError &err) {
            return {"ERR " + err.code};
        }
        return engine::leaderboard(repo, pairs);
    }
    return {"ERR UNKNOWN_COMMAND"};
}

int main() {
    Repository repo;
    Journal journal;
    OperationEngine engine(repo, journal);
    string raw;
    while (getline(cin, raw)) {
        Line line = split_command(raw);
        if (line.empty) {
            continue;
        }
        if (line.command == "EXIT" || line.command == "QUIT") {
            break;
        }
        vector<string> output;
        try {
            output = dispatch(engine, repo, line.command, line.rest);
        } catch (const EngineError &err) {
            output = {"ERR " + err.code};
        } catch (...) {
            output = {"ERR BAD_ARG"};
        }
        for (const string &row : output) {
            cout << row << "\n";
        }
    }
    return 0;
}
