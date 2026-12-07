#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string fail(Status status) {
    return "ERR " + statusCode(status);
}

vector<string> handleLeaderboard(OperationEngine &engine, const vector<string> &fields) {
    if (!exactArity(fields, 1)) return {fail(Status::Syntax)};
    i64 limit = 0;
    if (!boundedInteger(fields[0], 1, 100, limit)) {
        return {fail(Status::Arg)};
    }
    const vector<Quest> rows = leaderboard(engine.registry, static_cast<size_t>(limit));
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        const Quest &quest = rows[index];
        lines.push_back("ROW rank=" + to_string(index + 1) + " id=" + quest.qid +
                        " score=" + to_string(quest.score()) +
                        " tier=" + quest.tier());
    }
    return lines;
}

bool dispatch(OperationEngine &engine, const Lexed &line, vector<string> &output) {
    const string &command = line.command;
    const vector<string> &fields = line.fields;
    if (command == "EXIT" || command == "QUIT") {
        if (!fields.empty()) output.push_back(fail(Status::Arg));
        return true;
    }
    if (command == "REGISTER") {
        Quest created;
        const Status status = engine.registerQuest(fields, created);
        if (status != Status::Ok) {
            output.push_back(fail(status));
        } else {
            output.push_back("OK REGISTER id=" + fields[0] +
                             " total=" + to_string(engine.registry.count()));
        }
        return false;
    }
    if (command == "UPDATE") {
        Quest updated;
        const Status status = engine.updateQuest(fields, updated);
        if (status != Status::Ok) {
            output.push_back(fail(status));
        } else {
            output.push_back("OK UPDATE id=" + fields[0] +
                             " total=" + to_string(engine.registry.count()));
        }
        return false;
    }
    if (command == "REMOVE") {
        Quest removed;
        const Status status = engine.removeQuest(fields, removed);
        if (status != Status::Ok) {
            output.push_back(fail(status));
        } else {
            output.push_back("OK REMOVE id=" + fields[0] +
                             " total=" + to_string(engine.registry.count()));
        }
        return false;
    }
    if (command == "EVAL") {
        Quest quest;
        bool alert = false;
        const Status status = engine.evaluateQuest(fields, quest, alert);
        if (status != Status::Ok) {
            output.push_back(fail(status));
        } else {
            output.push_back("EVAL " + quest.qid + " score=" + to_string(quest.score()) +
                             " tier=" + quest.tier() + " advice=" + quest.advice() +
                             " alert=" + (alert ? "YES" : "NO"));
        }
        return false;
    }
    if (command == "ROLLBACK") {
        i64 undone = 0;
        const Status status = engine.rollback(fields, undone);
        if (status != Status::Ok) {
            output.push_back(fail(status));
        } else {
            output.push_back("OK ROLLBACK undone=" + to_string(undone) +
                             " quests=" + to_string(engine.registry.count()));
        }
        return false;
    }
    if (command == "LEADERBOARD") {
        output = handleLeaderboard(engine, fields);
        return false;
    }
    if (command == "REPORT") {
        if (!fields.empty()) {
            output.push_back(fail(Status::Syntax));
        } else {
            output.push_back(formatReport(summarize(engine.registry)));
        }
        return false;
    }
    output.push_back(fail(Status::Unknown));
    return false;
}

}  // namespace

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        Lexed line;
        if (!readCommand(raw, line)) {
            continue;
        }
        vector<string> output;
        const bool stop = dispatch(engine, line, output);
        for (const string &text : output) {
            cout << text << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
