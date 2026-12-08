#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Quest& quest) {
    return items_.emplace(quest.qid, quest).second;
}

optional<Quest> Registry::get(const string& qid) const {
    const auto found = items_.find(qid);
    if (found == items_.end()) return nullopt;
    return found->second;
}

bool Registry::replace(const Quest& quest) {
    const auto found = items_.find(quest.qid);
    if (found == items_.end()) return false;
    found->second = quest;
    return true;
}

optional<Quest> Registry::remove(const string& qid) {
    const auto found = items_.find(qid);
    if (found == items_.end()) return nullopt;
    Quest removed = found->second;
    items_.erase(found);
    return removed;
}

vector<Quest> Registry::all() const {
    vector<Quest> quests;
    quests.reserve(items_.size());
    for (const auto& item : items_) quests.push_back(item.second);
    return quests;
}

size_t Registry::count() const {
    return items_.size();
}
