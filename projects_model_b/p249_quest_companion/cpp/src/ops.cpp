#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

string upperText(const string& raw) {
    string text;
    text.reserve(raw.size());
    for (char ch : raw) {
        text.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return text;
}

bool inList(const vector<string>& values, const string& wanted) {
    return find(values.begin(), values.end(), wanted) != values.end();
}

} // namespace

void engine::requireOnly(const map<string, string>& fields, const vector<string>& allowed) {
    for (const auto& entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError{"ARG"};
        }
    }
}

void engine::requireFields(const map<string, string>& fields, const vector<string>& names) {
    for (const string& name : names) {
        if (fields.find(name) == fields.end()) {
            throw ProtocolError{"ARG"};
        }
    }
}

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {
}

Quest OperationEngine::registerQuest(const map<string, string>& fields) {
    requireOnly(fields, {"id", "name", "category", "difficulty", "objectives", "tags"});
    requireFields(fields, {"id", "name", "category", "difficulty", "objectives"});
    const string& questId = fields.at("id");
    if (!validToken(questId, 24)) {
        throw ProtocolError{"ID"};
    }
    if (!validToken(fields.at("name"), 32, true)) {
        throw ProtocolError{"ID"};
    }
    string category = upperText(fields.at("category"));
    if (!inList({"COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION"}, category)) {
        throw ProtocolError{"ENUM"};
    }
    i64 difficulty = decodeNonNegative(fields.at("difficulty"));
    i64 objectives = decodeNonNegative(fields.at("objectives"));
    if (difficulty < 1 || difficulty > 5 || objectives < 1 || objectives > 20) {
        throw ProtocolError{"RANGE"};
    }
    vector<string> tags;
    if (hasField(fields, "tags")) {
        tags = splitTags(fields.at("tags"));
    }
    if (registry_.has(questId)) {
        throw ProtocolError{"EXISTS"};
    }
    Quest quest;
    quest.id = questId;
    quest.name = fields.at("name");
    quest.category = category;
    quest.difficulty = difficulty;
    quest.objectives = objectives;
    quest.done = 0;
    quest.status = ACTIVE;
    quest.tags = tags;
    validateQuest(quest);
    registry_.insert(quest);
    journal_.record(quest);
    return quest;
}

Quest OperationEngine::update(const map<string, string>& fields) {
    requireOnly(fields, {"id", "done", "status"});
    requireFields(fields, {"id"});
    if (!hasField(fields, "done") && !hasField(fields, "status")) {
        throw ProtocolError{"ARG"};
    }
    const string& questId = fields.at("id");
    if (!validToken(questId, 24)) {
        throw ProtocolError{"ID"};
    }
    Quest* current = registry_.find(questId);
    if (current == nullptr) {
        throw ProtocolError{"NOT_FOUND"};
    }
    i64 done = current->done;
    if (hasField(fields, "done")) {
        done = decodeNonNegative(fields.at("done"));
        if (done < 0 || done > current->objectives) {
            throw ProtocolError{"RANGE"};
        }
    }
    bool hasRequested = false;
    string requested;
    if (hasField(fields, "status")) {
        requested = upperText(fields.at("status"));
        if (!inList({"ACTIVE", "PAUSED", "COMPLETE"}, requested)) {
            throw ProtocolError{"ENUM"};
        }
        hasRequested = true;
    } else if (current->status != COMPLETE) {
        requested = current->status;
        hasRequested = true;
    }
    string status = canonicalStatus(done, current->objectives, hasRequested ? &requested : nullptr);
    Quest updated = *current;
    updated.done = done;
    updated.status = status;
    validateQuest(updated);
    registry_.replace(updated);
    journal_.record(updated);
    return updated;
}

RollbackResult OperationEngine::rollback(const map<string, string>& fields) {
    requireOnly(fields, {"id", "steps"});
    requireFields(fields, {"id", "steps"});
    const string& questId = fields.at("id");
    if (!validToken(questId, 24)) {
        throw ProtocolError{"ID"};
    }
    i64 steps = decodeNonNegative(fields.at("steps"));
    if (steps <= 0) {
        throw ProtocolError{"RANGE"};
    }
    if (registry_.find(questId) == nullptr) {
        throw ProtocolError{"NOT_FOUND"};
    }
    Quest restored = journal_.rollback(questId, steps);
    registry_.replace(restored);
    return RollbackResult{restored, steps};
}
