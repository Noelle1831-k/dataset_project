#include "common.hpp"

using namespace std;

namespace engine {

size_t Registry::count() const {
    return items_.size();
}

const Quest *Registry::find(const string &qid) const {
    const auto found = items_.find(qid);
    return found == items_.end() ? nullptr : &found->second;
}

Quest *Registry::find(const string &qid) {
    auto found = items_.find(qid);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string &qid) const {
    return items_.find(qid) != items_.end();
}

void Registry::put(const Quest &quest) {
    items_[quest.qid] = quest;
}

bool Registry::erase(const string &qid) {
    return items_.erase(qid) > 0;
}

vector<Quest> Registry::quests() const {
    vector<string> ids;
    ids.reserve(items_.size());
    for (const auto &pair : items_) {
        ids.push_back(pair.first);
    }
    sort(ids.begin(), ids.end());
    vector<Quest> result;
    result.reserve(ids.size());
    for (const string &qid : ids) {
        result.push_back(items_.at(qid));
    }
    return result;
}

vector<i64> Registry::tierCounts() const {
    vector<i64> totals(TIERS.size(), 0);
    for (const auto &pair : items_) {
        const string label = pair.second.tier();
        for (size_t index = 0; index < TIERS.size(); ++index) {
            if (TIERS[index] == label) {
                totals[index] += 1;
                break;
            }
        }
    }
    return totals;
}

}  // namespace engine
