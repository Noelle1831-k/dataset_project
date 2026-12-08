#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const Quest& quest) {
    histories_[quest.id].push_back(quest);
}

size_t JournalLog::historySize(const string& questId) const {
    auto it = histories_.find(questId);
    return it == histories_.end() ? 0 : it->second.size();
}

Quest JournalLog::rollback(const string& questId, i64 steps) {
    auto it = histories_.find(questId);
    if (it == histories_.end() || steps <= 0) {
        throw ProtocolError{"HISTORY"};
    }
    vector<Quest>& history = it->second;
    i64 length = static_cast<i64>(history.size());
    if (steps >= length) {
        throw ProtocolError{"HISTORY"};
    }
    history.erase(history.end() - static_cast<size_t>(steps), history.end());
    return history.back();
}

vector<string> JournalLog::checkpointIds() const {
    vector<string> ids;
    for (const auto& entry : histories_) {
        if (!entry.second.empty()) {
            ids.push_back(entry.first);
        }
    }
    return ids;
}
