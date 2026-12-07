#include "common.hpp"
using namespace std;
using namespace engine;

static bool is_mutating(const string& command) {
    return command == "REGISTER" || command == "LOG" || command == "UPDATE";
}

static bool dispatch(const string& command, const Args& args, Repository& repository,
                     OperationEngine& operations, vector<string>& lines) {
    if (command == "REGISTER") {
        string sport;
        string error = as_sport(args, sport);
        if (!error.empty()) {
            lines.push_back("ERR " + error);
            return false;
        }
        return operations.register_athlete(args, sport, lines);
    }
    if (command == "LOG") {
        return operations.log_injury(args, lines);
    }
    if (command == "UPDATE") {
        return operations.update_progress(args, lines);
    }
    if (command == "PLAN") {
        return operations.plan(args, lines);
    }
    if (command == "FILTER") {
        return filter_episodes(repository, args, lines);
    }
    if (command == "LEADERBOARD") {
        return leaderboard(repository, args, lines);
    }
    lines.push_back("ERR UNKNOWN_CMD");
    return false;
}

int main() {
    Repository repository;
    JournalLog journal(repository);
    OperationEngine operations(repository);
    string raw;
    while (getline(cin, raw)) {
        ParsedLine parsed = parse_line(raw);
        if (parsed.blank) {
            continue;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << "\n";
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.args.empty()) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            return 0;
        }
        if (parsed.command == "ROLLBACK") {
            i64 steps = 0;
            string error = as_int(parsed.args, "steps", 1, 100, true, steps);
            if (!error.empty()) {
                cout << "ERR " << error << "\n";
                continue;
            }
            if (parsed.args.size() != 1) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            i64 reverted = 0;
            Status status = journal.rollback(steps, reverted);
            if (status == Status::Empty) {
                cout << "ERR NO_HISTORY\n";
            } else {
                cout << "OK ROLLBACK reverted=" << reverted
                     << " remaining=" << journal.depth() << "\n";
            }
            continue;
        }
        bool mutating = is_mutating(parsed.command);
        Snapshot before;
        if (mutating) {
            before = repository.snapshot();
        }
        vector<string> lines;
        bool ok = dispatch(parsed.command, parsed.args, repository, operations, lines);
        for (const string& line : lines) {
            cout << line << "\n";
        }
        if (ok && mutating) {
            journal.record(before, parsed.command);
        }
    }
    return 0;
}
