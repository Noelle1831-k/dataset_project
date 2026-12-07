#include "common.hpp"

namespace engine {

using namespace std;

size_t Registry::size() const {
    return items_.size();
}

bool Registry::contains(const string &id) const {
    return items_.find(id) != items_.end();
}

optional<Sample> Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) return nullopt;
    return found->second;
}

bool Registry::add(const Sample &sample) {
    auto inserted = items_.emplace(sample.id, sample);
    return inserted.second;
}

bool Registry::replace(const Sample &sample) {
    auto found = items_.find(sample.id);
    if (found == items_.end()) return false;
    found->second = sample;
    return true;
}

bool Registry::remove(const string &id) {
    return items_.erase(id) != 0;
}

vector<Sample> Registry::all_samples() const {
    vector<Sample> values;
    values.reserve(items_.size());
    for (const auto &entry : items_) values.push_back(entry.second);
    return values;
}

Counters Registry::counters() const {
    Counters result;
    result.count = items_.size();
    for (const auto &entry : items_) {
        result.total_value += entry.second.value;
        result.total_weight += entry.second.weight;
    }
    return result;
}

}  // namespace engine
