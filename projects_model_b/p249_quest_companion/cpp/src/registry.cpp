#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::insert(const Quest& quest) {
    if (items_.count(quest.id) > 0) {
        throw ProtocolError{"EXISTS"};
    }
    items_[quest.id] = quest;
    order_.push_back(quest.id);
}

bool Registry::has(const string& questId) const {
    return items_.find(questId) != items_.end();
}

Quest* Registry::find(const string& questId) {
    auto it = items_.find(questId);
    return it == items_.end() ? nullptr : &it->second;
}

const Quest* Registry::find(const string& questId) const {
    auto it = items_.find(questId);
    return it == items_.end() ? nullptr : &it->second;
}

void Registry::replace(const Quest& quest) {
    auto it = items_.find(quest.id);
    if (it == items_.end()) {
        throw ProtocolError{"NOT_FOUND"};
    }
    it->second = quest;
}

vector<Quest> Registry::allQuests() const {
    vector<Quest> result;
    result.reserve(order_.size());
    for (const string& id : order_) {
        auto it = items_.find(id);
        if (it != items_.end()) {
            result.push_back(it->second);
        }
    }
    return result;
}

size_t Registry::size() const {
    return order_.size();
}

Stats Registry::statusCounts() const {
    Stats stats;
    stats.count = static_cast<i64>(order_.size());
    for (const Quest& quest : allQuests()) {
        if (quest.status == ACTIVE) {
            stats.active += 1;
        } else if (quest.status == PAUSED) {
            stats.paused += 1;
        } else if (quest.status == COMPLETE) {
            stats.complete += 1;
        }
    }
    return stats;
}
