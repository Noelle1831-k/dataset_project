#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::has(const string &error_id) const {
    return items_.count(error_id) != 0;
}

bool Registry::add(const Record &record) {
    if (items_.count(record.id) != 0) return false;
    items_.emplace(record.id, record);
    projects_[record.project] += 1;
    order_.push_back(record.id);
    return true;
}

Record *Registry::get(const string &error_id) {
    auto found = items_.find(error_id);
    return found == items_.end() ? nullptr : &found->second;
}

const Record *Registry::get(const string &error_id) const {
    auto found = items_.find(error_id);
    return found == items_.end() ? nullptr : &found->second;
}

vector<Record> Registry::all() const {
    vector<Record> result;
    result.reserve(order_.size());
    for (const string &key : order_) {
        auto found = items_.find(key);
        if (found != items_.end()) result.push_back(found->second);
    }
    return result;
}

size_t Registry::count() const {
    return order_.size();
}

size_t Registry::project_total() const {
    return projects_.size();
}

i64 Registry::bump_tick() {
    tick_ += 1;
    return tick_;
}

i64 Registry::tick() const {
    return tick_;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.tick = tick_;
    state.records = all();
    return state;
}

void Registry::restore(const Snapshot &state) {
    items_.clear();
    projects_.clear();
    order_.clear();
    tick_ = state.tick;
    for (const Record &record : state.records) {
        items_.emplace(record.id, record);
        projects_[record.project] += 1;
        order_.push_back(record.id);
    }
}

}  // namespace engine
