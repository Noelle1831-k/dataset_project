#include "common.hpp"

using namespace std;

namespace engine {

Status OperationEngine::registerQuest(const vector<string> &fields, Quest &created) {
    if (!exactArity(fields, 6)) return Status::Syntax;
    const string &qid = fields[0];
    if (!isIdentifier(qid)) return Status::Id;
    i64 base = 0;
    i64 enemy = 0;
    i64 skills = 0;
    i64 minutes = 0;
    i64 risk = 0;
    if (!boundedInteger(fields[1], 1, 100, base) ||
        !boundedInteger(fields[2], 0, 1000, enemy) ||
        !boundedInteger(fields[3], 0, 10, skills) ||
        !boundedInteger(fields[4], 1, 1440, minutes) ||
        !boundedInteger(fields[5], 0, 100, risk)) {
        return Status::Arg;
    }
    if (registry.contains(qid)) return Status::Duplicate;
    Quest quest;
    if (!buildQuest(qid, base, enemy, skills, minutes, risk, quest)) {
        return Status::Arg;
    }
    registry.put(quest);
    journal.record("REGISTER", nullptr, &quest);
    created = quest;
    return Status::Ok;
}

Status OperationEngine::updateQuest(const vector<string> &fields, Quest &updated) {
    if (!exactArity(fields, 4)) return Status::Syntax;
    const string &qid = fields[0];
    if (!isIdentifier(qid)) return Status::Id;
    i64 enemy = 0;
    i64 skills = 0;
    i64 minutes = 0;
    if (!boundedInteger(fields[1], 0, 1000, enemy) ||
        !boundedInteger(fields[2], 0, 10, skills) ||
        !boundedInteger(fields[3], 1, 1440, minutes)) {
        return Status::Arg;
    }
    const Quest *current = registry.find(qid);
    if (current == nullptr) return Status::NotFound;
    const Quest before = *current;
    updated = before.withDynamic(enemy, skills, minutes);
    registry.put(updated);
    journal.record("UPDATE", &before, &updated);
    return Status::Ok;
}

Status OperationEngine::removeQuest(const vector<string> &fields, Quest &removed) {
    if (!exactArity(fields, 1)) return Status::Syntax;
    const string &qid = fields[0];
    if (!isIdentifier(qid)) return Status::Id;
    const Quest *current = registry.find(qid);
    if (current == nullptr) return Status::NotFound;
    removed = *current;
    registry.erase(qid);
    journal.record("REMOVE", &removed, nullptr);
    return Status::Ok;
}

Status OperationEngine::evaluateQuest(const vector<string> &fields, Quest &quest,
                                      bool &alert) {
    if (!exactArity(fields, 1)) return Status::Syntax;
    const string &qid = fields[0];
    if (!isIdentifier(qid)) return Status::Id;
    const Quest *current = registry.find(qid);
    if (current == nullptr) return Status::NotFound;
    quest = *current;
    alert = quest.score() >= 4500;
    return Status::Ok;
}

Status OperationEngine::rollback(const vector<string> &fields, i64 &undone) {
    if (!exactArity(fields, 1)) return Status::Syntax;
    i64 step = 0;
    if (!boundedInteger(fields[0], 1, 64, step)) return Status::Arg;
    if (static_cast<size_t>(step) > journal.available()) return Status::NoHistory;
    for (i64 index = 0; index < step; ++index) {
        journal.undoLast(registry);
    }
    undone = step;
    return Status::Ok;
}

}  // namespace engine
