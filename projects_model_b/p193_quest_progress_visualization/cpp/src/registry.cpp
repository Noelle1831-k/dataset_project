#include "common.hpp"
using namespace std;
using namespace engine;

int Registry::size() const { return static_cast<int>(items_.size()); }
bool Registry::empty() const { return items_.empty(); }

void Registry::add(Quest quest) {
    if (index_.count(quest.id) != 0) throw EngineError(Status::Duplicate);
    if (size() >= MAX_QUESTS) throw EngineError(Status::Full);
    index_[quest.id] = size();
    items_.push_back(std::move(quest));
}

Quest* Registry::find(const string& id) {
    auto position = index_.find(id);
    if (position == index_.end()) return nullptr;
    return &items_[static_cast<size_t>(position->second)];
}

const Quest* Registry::find(const string& id) const {
    auto position = index_.find(id);
    if (position == index_.end()) return nullptr;
    return &items_[static_cast<size_t>(position->second)];
}

Quest& Registry::require(const string& id) {
    Quest* item = find(id);
    if (item == nullptr) throw EngineError(Status::NotFound);
    return *item;
}

const Quest& Registry::require(const string& id) const {
    const Quest* item = find(id);
    if (item == nullptr) throw EngineError(Status::NotFound);
    return *item;
}

const vector<Quest>& Registry::all() const { return items_; }

i64 Registry::status_count(QuestState state) const {
    i64 total = 0;
    for (const Quest& quest : items_) {
        if (quest.status == state) total += 1;
    }
    return total;
}

i64 Registry::reward_total() const {
    i64 total = 0;
    for (const Quest& quest : items_) total += quest.reward;
    return total;
}
