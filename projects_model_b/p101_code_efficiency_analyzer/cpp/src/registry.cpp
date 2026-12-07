#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::contains(i64 rid) const {
    return items_.find(rid) != items_.end();
}

bool Registry::add(const Record &record) {
    if (items_.find(record.rid) != items_.end()) {
        return false;
    }
    items_.emplace(record.rid, record);
    if (record.seq > seq_) {
        seq_ = record.seq;
    }
    return true;
}

bool Registry::replace(const Record &record) {
    auto slot = items_.find(record.rid);
    if (slot == items_.end()) {
        return false;
    }
    slot->second = record;
    return true;
}

const Record *Registry::get(i64 rid) const {
    auto slot = items_.find(rid);
    return slot == items_.end() ? nullptr : &slot->second;
}

Record *Registry::get_mut(i64 rid) {
    auto slot = items_.find(rid);
    return slot == items_.end() ? nullptr : &slot->second;
}

bool Registry::remove(i64 rid) {
    auto slot = items_.find(rid);
    if (slot == items_.end()) {
        return false;
    }
    items_.erase(slot);
    return true;
}

vector<Record> Registry::records() const {
    vector<Record> ordered;
    ordered.reserve(items_.size());
    for (const auto &entry : items_) {
        ordered.push_back(entry.second);
    }
    sort(ordered.begin(), ordered.end(),
         [](const Record &left, const Record &right) { return left.seq < right.seq; });
    return ordered;
}

size_t Registry::size() const {
    return items_.size();
}

i64 Registry::next_seq() {
    seq_ += 1;
    return seq_;
}

}  // namespace engine
