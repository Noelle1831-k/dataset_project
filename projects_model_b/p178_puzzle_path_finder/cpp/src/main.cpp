#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome fail(Status st) {
    Outcome outcome;
    outcome.status = st;
    return outcome;
}

bool is_stop_word(const string &command) {
    return command == "EXIT" || command == "QUIT" || command == "EOF";
}

void emit(const Outcome &outcome) {
    if (outcome.status != Status::Ok) {
        cout << "ERR " << status_code(outcome.status) << '\n';
        return;
    }
    cout << outcome.line << '\n';
}

void emit_report(const Report &report) {
    if (report.status != Status::Ok) {
        cout << "ERR " << status_code(report.status) << '\n';
        return;
    }
    for (const string &line : report.lines) {
        cout << line << '\n';
    }
}

void route(Registry &reg, Journal &journal, const string &command, const Pairs &pairs) {
    if (command == "INIT") {
        journal.push(reg.snapshot());
        Outcome outcome = op_init(reg, pairs);
        if (outcome.status != Status::Ok) {
            Snapshot discarded;
            journal.pop(discarded);
            emit(outcome);
            return;
        }
        journal.clear();
        emit(outcome);
        return;
    }
    if (command == "WALL" || command == "PLACE" || command == "REMOVE" ||
        command == "ROTATE" || command == "STEP") {
        journal.push(reg.snapshot());
        Outcome outcome = fail(Status::UnknownCmd);
        if (command == "WALL") {
            outcome = op_wall(reg, pairs);
        } else if (command == "PLACE") {
            outcome = op_place(reg, pairs);
        } else if (command == "REMOVE") {
            outcome = op_remove(reg, pairs);
        } else if (command == "ROTATE") {
            outcome = op_rotate(reg, pairs);
        } else {
            outcome = op_step(reg, pairs);
        }
        if (outcome.status != Status::Ok) {
            Snapshot discarded;
            journal.pop(discarded);
            emit(outcome);
            return;
        }
        emit(outcome);
        return;
    }
    if (command == "UNDO") {
        emit(op_undo(reg, journal, pairs));
        return;
    }
    if (command == "STATE") {
        Outcome outcome;
        outcome.line = state_line(reg);
        emit(outcome);
        return;
    }
    if (command == "EVAL") {
        if (!reg.active) {
            emit(fail(Status::NoLevel));
        } else {
            Outcome outcome;
            outcome.line = eval_line(reg);
            emit(outcome);
        }
        return;
    }
    if (command == "STATS") {
        if (!reg.active) {
            emit(fail(Status::NoLevel));
        } else {
            Outcome outcome;
            outcome.line = stats_line(reg);
            emit(outcome);
        }
        return;
    }
    if (command == "QUERY") {
        emit_report(op_query(reg, pairs));
        return;
    }
    if (command == "RANK") {
        emit_report(op_rank(reg, pairs));
        return;
    }
    emit(fail(Status::UnknownCmd));
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry reg;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        Tokens tokens = tokenize(line);
        if (tokens.empty() || is_comment(tokens)) {
            continue;
        }
        string command;
        Pairs pairs;
        if (!split_pairs(tokens, command, pairs)) {
            cout << "ERR BAD_ARG" << '\n';
            continue;
        }
        if (is_stop_word(command)) {
            break;
        }
        route(reg, journal, command, pairs);
    }
    return 0;
}
