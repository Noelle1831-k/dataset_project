#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry(size_t capacity) : capacity_(capacity) {}

bool Registry::has(const string &cid) const {
    return items_.find(cid) != items_.end();
}

Creature *Registry::find(const string &cid) {
    auto it = items_.find(cid);
    return it == items_.end() ? nullptr : &it->second;
}

const Creature *Registry::peek(const string &cid) const {
    auto it = items_.find(cid);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::full() const {
    return order_.size() >= capacity_;
}

size_t Registry::size() const {
    return order_.size();
}

void Registry::add(const Creature &creature) {
    items_[creature.cid] = creature;
    order_.push_back(creature.cid);
}

bool Registry::remove(const string &cid) {
    if (items_.find(cid) == items_.end()) {
        return false;
    }
    items_.erase(cid);
    auto it = std::find(order_.begin(), order_.end(), cid);
    if (it != order_.end()) {
        order_.erase(it);
    }
    return true;
}

vector<Creature> Registry::all() const {
    vector<Creature> rows;
    rows.reserve(order_.size());
    for (const string &cid : order_) {
        auto it = items_.find(cid);
        if (it != items_.end()) {
            rows.push_back(it->second);
        }
    }
    return rows;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.ids = order_;
    state.records = items_;
    return state;
}

void Registry::restore(const Snapshot &state) {
    order_ = state.ids;
    items_ = state.records;
}

vector<pair<string, i64>> Registry::species_counts() const {
    map<string, i64> counts;
    for (const Creature &creature : all()) {
        counts[creature.species] += 1;
    }
    vector<pair<string, i64>> rows;
    for (const auto &entry : counts) {
        rows.push_back({entry.first, entry.second});
    }
    return rows;
}
