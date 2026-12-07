#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

void emit(const string& line) {
    cout << line << '\n';
}

void emit_result(const CommandResult& result) {
    if (result.status == Status::Ok) {
        for (const string& line : result.lines) {
            emit(line);
        }
    } else {
        emit(error_line(result.status, result.detail));
    }
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        Command command = tokenize_line(line);
        if (command.status != Status::Ok) {
            emit(error_line(Status::Syntax));
            continue;
        }
        if (command.name.empty()) {
            continue;
        }
        if (command.name == "EXIT" || command.name == "QUIT") {
            if (!command.args.empty()) {
                emit(error_line(Status::BadArg, command.args.front().first));
                continue;
            }
            break;
        }
        string output;
        Status status = Status::Ok;
        if (command.name == "REGISTER") {
            status = operations.register_team(command, output);
        } else if (command.name == "AMEND") {
            status = operations.amend_team(command, output);
        } else if (command.name == "RECORD") {
            status = operations.record_match(command, output);
        } else if (command.name == "ROLLBACK") {
            status = operations.rollback(command, output);
        } else if (command.name == "REPORT") {
            emit_result(build_report(registry, command));
            continue;
        } else if (command.name == "FILTER") {
            emit_result(filter_teams(registry, command));
            continue;
        } else if (command.name == "LEADERBOARD") {
            emit_result(leaderboard(registry, command));
            continue;
        } else {
            emit(error_line(Status::Unknown, "cmd=" + command.name));
            continue;
        }
        if (status == Status::Ok) {
            emit(output);
        } else {
            emit(error_line(status, output));
        }
    }
    return 0;
}
