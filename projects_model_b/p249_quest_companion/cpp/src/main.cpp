#include "common.hpp"

#include <exception>
#include <iostream>

using namespace std;
using namespace engine;

namespace {

struct CommandResult {
    vector<string> lines;
    bool stop = false;
};

CommandResult handle(const string& command, const map<string, string>& fields,
                     Registry& registry, JournalLog& journal, OperationEngine& engine) {
    if (command == "EXIT" || command == "QUIT") {
        if (!fields.empty()) {
            throw ProtocolError{"ARG"};
        }
        return CommandResult{{}, true};
    }
    if (command == "REGISTER") {
        Quest quest = engine.registerQuest(fields);
        return CommandResult{{renderRegister(quest, journal.historySize(quest.id))}, false};
    }
    if (command == "UPDATE") {
        Quest quest = engine.update(fields);
        return CommandResult{{renderUpdate(quest, journal.historySize(quest.id))}, false};
    }
    if (command == "ROLLBACK") {
        RollbackResult result = engine.rollback(fields);
        size_t history = journal.historySize(result.quest.id);
        return CommandResult{{renderRollback(result.quest, result.steps, history)}, false};
    }
    if (command == "FILTER") {
        vector<Quest> selected = filterQuests(registry.allQuests(), fields);
        vector<string> lines = {"OK FILTER count=" + to_string(selected.size())};
        for (const Quest& quest : selected) {
            lines.push_back(renderMatch(quest));
        }
        return CommandResult{lines, false};
    }
    if (command == "LEADERBOARD") {
        LeaderboardResult result = leaderboard(registry.allQuests(), fields);
        vector<string> lines = {"OK LEADERBOARD count=" + to_string(result.rows.size()) +
                                " metric=" + result.metric};
        for (size_t index = 0; index < result.rows.size(); ++index) {
            lines.push_back(renderRank(index + 1, result.rows[index], result.metric));
        }
        lines.push_back(renderStats(computeStats(registry.allQuests())));
        return CommandResult{lines, false};
    }
    if (command == "INSPECT") {
        requireOnly(fields, {"id"});
        requireFields(fields, {"id"});
        if (!validToken(fields.at("id"), 24)) {
            throw ProtocolError{"ID"};
        }
        const Quest* quest = registry.find(fields.at("id"));
        if (quest == nullptr) {
            throw ProtocolError{"NOT_FOUND"};
        }
        return CommandResult{{renderQuest(*quest, journal.historySize(fields.at("id")))}, false};
    }
    throw ProtocolError{"CMD"};
}

} // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            LexedLine parsed = lexLine(line);
            if (parsed.blank) {
                continue;
            }
            CommandResult result = handle(parsed.command, parsed.fields, registry, journal, engine);
            for (const string& output : result.lines) {
                cout << output << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR CMD" << '\n';
        }
    }
    return 0;
}
