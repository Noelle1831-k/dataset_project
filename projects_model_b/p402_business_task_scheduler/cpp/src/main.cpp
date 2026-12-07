#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

void emit(const vector<string> &lines) {
    for (const string &line : lines) {
        cout << line << '\n';
    }
}

int dispatch(OperationEngine &engine, JournalLog &journal,
             const Lexed &lexed, bool &stop) {
    stop = false;
    if (lexed.error == "EMPTY_LINE") return 0;
    if (!lexed.error.empty()) {
        cout << "ERR " << lexed.error << '\n';
        return 0;
    }
    if (lexed.command == "EXIT" || lexed.command == "QUIT") {
        stop = true;
        return 0;
    }
    const map<string, string> values = tokenMap(lexed.tokens);
    string command = lexed.command;
    if (command == "REGISTER" || command == "UPDATE" ||
        command == "ASSIGN" || command == "PROGRESS") {
        Operation result;
        if (command == "REGISTER") result = engine.registerTask(values);
        if (command == "UPDATE") result = engine.updateTask(values);
        if (command == "ASSIGN") result = engine.assignTask(values);
        if (command == "PROGRESS") result = engine.advance(values);
        if (result.status == Status::Ok) cout << result.line << '\n';
        else cout << "ERR " << errorCode(result.status) << '\n';
        return 0;
    }
    if (command == "FILTER") {
        LinesResult filtered = filterTasks(engine.registry, values);
        if (filtered.status != Status::Ok) {
            cout << "ERR " << errorCode(filtered.status) << '\n';
        } else {
            emit(filtered.lines);
        }
        return 0;
    }
    if (command == "LEADERBOARD") {
        Status keyStatus = requireKeys(values, {"top"}, {"top"});
        if (keyStatus != Status::Ok) {
            cout << "ERR " << errorCode(keyStatus) << '\n';
            return 0;
        }
        i64 top = 0;
        if (!parseInteger(values.at("top"), 1, 20, top)) {
            cout << "ERR RANGE" << '\n';
            return 0;
        }
        emit(leaderboard(engine.registry, static_cast<int>(top)));
        return 0;
    }
    if (command == "ROLLBACK") {
        Status keyStatus = requireKeys(values, {"steps"}, {"steps"});
        if (keyStatus != Status::Ok) {
            cout << "ERR " << errorCode(keyStatus) << '\n';
            return 0;
        }
        i64 steps = 0;
        if (!parseInteger(values.at("steps"), 1, 1000, steps)) {
            cout << "ERR RANGE" << '\n';
            return 0;
        }
        int revision = 0;
        Status status = journal.undo(static_cast<int>(steps), engine.registry, revision);
        if (status != Status::Ok) {
            cout << "ERR EMPTY" << '\n';
        } else {
            cout << "ROLLBACK undone=" << steps << " revision=" << revision << '\n';
        }
        return 0;
    }
    cout << "ERR SYNTAX" << '\n';
    return 0;
}

}  // namespace

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        Lexed lexed = decodeLine(line);
        bool stop = false;
        dispatch(engine, journal, lexed, stop);
        if (stop) break;
    }
    return 0;
}
