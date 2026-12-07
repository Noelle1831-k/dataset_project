#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Outcome {
    Status status = Status::Ok;
    vector<string> lines;
    bool stop = false;
};

Outcome dispatch(const string &command, const Args &args, Operations &operations,
                 Registry &registry) {
    Outcome outcome;
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            outcome.status = Status::Syntax;
        } else {
            outcome.stop = true;
        }
        return outcome;
    }
    if (command == "FILTER") {
        outcome.status = filterCommand(registry, args, outcome.lines);
        return outcome;
    }
    if (command == "LEADERBOARD") {
        outcome.status = leaderboardCommand(registry, args, outcome.lines);
        return outcome;
    }
    string line;
    if (command == "REGISTER") {
        outcome.status = operations.registerBody(args, line);
    } else if (command == "UPDATE") {
        outcome.status = operations.update(args, line);
    } else if (command == "REMOVE") {
        outcome.status = operations.remove(args, line);
    } else if (command == "INSPECT") {
        outcome.status = operations.inspect(args, line);
    } else if (command == "ROLLBACK") {
        outcome.status = operations.rollback(args, line);
    } else {
        outcome.status = Status::Syntax;
    }
    if (outcome.status == Status::Ok) {
        outcome.lines.push_back(line);
    }
    return outcome;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    Operations operations(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        string command;
        Args args;
        Status status = parseLine(raw, command, args);
        if (status != Status::Ok) {
            cout << errorCode(status) << '\n';
            continue;
        }
        if (command.empty()) {
            continue;
        }
        Outcome outcome = dispatch(command, args, operations, registry);
        if (outcome.status != Status::Ok) {
            cout << errorCode(outcome.status) << '\n';
            continue;
        }
        for (const string &line : outcome.lines) {
            cout << line << '\n';
        }
        if (outcome.stop) {
            return 0;
        }
    }
    return 0;
}
