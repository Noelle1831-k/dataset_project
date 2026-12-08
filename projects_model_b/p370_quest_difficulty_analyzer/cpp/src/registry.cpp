#include "common.hpp"

namespace engine {
using namespace std;

i64 Registry::count() const { return static_cast<i64>(quests_.size()); }

const Quest &Registry::get(const string &id) const {
    auto found = quests_.find(id);
    if (found == quests_.end()) throw DomainError("NOT_FOUND", "unknown quest " + id);
    return found->second;
}

Quest &Registry::get(const string &id) {
    auto found = quests_.find(id);
    if (found == quests_.end()) throw DomainError("NOT_FOUND", "unknown quest " + id);
    return found->second;
}

const Quest *Registry::find(const string &id) const {
    auto found = quests_.find(id);
    return found == quests_.end() ? nullptr : &found->second;
}

Quest *Registry::find(const string &id) {
    auto found = quests_.find(id);
    return found == quests_.end() ? nullptr : &found->second;
}

void Registry::add(const Quest &quest) {
    if (quests_.count(quest.id)) throw DomainError("DUPLICATE", "quest " + quest.id + " exists");
    quests_.emplace(quest.id, quest);
    registered_ += 1;
}

void Registry::replace(const Quest &quest) {
    auto found = quests_.find(quest.id);
    if (found == quests_.end()) throw DomainError("NOT_FOUND", "unknown quest " + quest.id);
    found->second = quest;
}

Quest Registry::remove(const string &id) {
    Quest old = get(id);
    quests_.erase(id);
    removed_ += 1;
    return old;
}

vector<Quest> Registry::all() const {
    vector<Quest> rows;
    for (const auto &entry : quests_) rows.push_back(entry.second);
    return rows;
}

void Registry::restore(const Quest &quest) { quests_[quest.id] = quest; }
void Registry::clear() { quests_.clear(); }
} // namespace engine
