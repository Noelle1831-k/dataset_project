#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool containsValue(const vector<string>& values, const string& wanted) {
    return find(values.begin(), values.end(), wanted) != values.end();
}

const vector<string> CATEGORIES = {"COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION"};
const vector<string> STATUSES = {"ACTIVE", "PAUSED", "COMPLETE"};

} // namespace

i64 engine::progressOf(const Quest& quest) {
    return (quest.done * 10000) / quest.objectives;
}

i64 engine::scoreOf(const Quest& quest) {
    return quest.difficulty * 1000 + progressOf(quest);
}

string engine::tagText(const vector<string>& tags) {
    if (tags.empty()) {
        return "-";
    }
    string text;
    for (size_t index = 0; index < tags.size(); ++index) {
        if (index > 0) {
            text.push_back(',');
        }
        text += tags[index];
    }
    return text;
}

string engine::canonicalStatus(i64 done, i64 objectives, const string* requested) {
    if (done == objectives) {
        return COMPLETE;
    }
    if (requested != nullptr && *requested == COMPLETE) {
        throw ProtocolError{"STATE"};
    }
    if (requested != nullptr && *requested != ACTIVE && *requested != PAUSED) {
        throw ProtocolError{"ENUM"};
    }
    return requested == nullptr ? ACTIVE : *requested;
}

void engine::validateQuest(const Quest& quest) {
    if (quest.difficulty < 1 || quest.difficulty > 5) {
        throw ProtocolError{"RANGE"};
    }
    if (quest.objectives < 1 || quest.objectives > 20) {
        throw ProtocolError{"RANGE"};
    }
    if (quest.done < 0 || quest.done > quest.objectives) {
        throw ProtocolError{"RANGE"};
    }
    if (!containsValue(CATEGORIES, quest.category)) {
        throw ProtocolError{"ENUM"};
    }
    if (!containsValue(STATUSES, quest.status)) {
        throw ProtocolError{"ENUM"};
    }
    if (quest.done == quest.objectives && quest.status != COMPLETE) {
        throw ProtocolError{"STATE"};
    }
    if (quest.done < quest.objectives && quest.status == COMPLETE) {
        throw ProtocolError{"STATE"};
    }
}
