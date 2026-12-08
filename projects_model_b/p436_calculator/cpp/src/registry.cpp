#include "common.hpp"

using namespace std;

namespace engine {

Registry::Registry() = default;

i64 Registry::allocate() {
    issued_ += 1;
    return issued_;
}

Record *Registry::get(i64 rid) {
    auto found = by_id_.find(rid);
    if (found == by_id_.end()) {
        return nullptr;
    }
    return &found->second;
}

const Record *Registry::get(i64 rid) const {
    auto found = by_id_.find(rid);
    if (found == by_id_.end()) {
        return nullptr;
    }
    return &found->second;
}

Record *Registry::find(const std::string &name) {
    auto found = by_name_.find(name);
    if (found == by_name_.end()) {
        return nullptr;
    }
    return get(found->second);
}

void Registry::insert(const Record &record) {
    by_id_[record.rid] = record;
    by_name_[record.name] = record.rid;
    if (record.rid > issued_) {
        issued_ = record.rid;
    }
}

bool Registry::drop(i64 rid) {
    auto found = by_id_.find(rid);
    if (found == by_id_.end()) {
        return false;
    }
    const std::string name = found->second.name;
    by_id_.erase(found);
    auto named = by_name_.find(name);
    if (named != by_name_.end() && named->second == rid) {
        by_name_.erase(named);
    }
    return true;
}

void Registry::rename(Record &record, const std::string &new_name) {
    auto named = by_name_.find(record.name);
    if (named != by_name_.end() && named->second == record.rid) {
        by_name_.erase(named);
    }
    record.name = new_name;
    by_name_[new_name] = record.rid;
}

std::vector<Record> Registry::records() const {
    std::vector<Record> all;
    all.reserve(by_id_.size());
    for (const auto &pair : by_id_) {
        all.push_back(pair.second);
    }
    return all;
}

std::vector<Record> Registry::active() const {
    std::vector<Record> live;
    for (const auto &pair : by_id_) {
        if (pair.second.status == STATUS_ACTIVE) {
            live.push_back(pair.second);
        }
    }
    return live;
}

i64 Registry::count(const std::string &status) const {
    if (status.empty()) {
        return static_cast<i64>(by_id_.size());
    }
    i64 total = 0;
    for (const auto &pair : by_id_) {
        if (pair.second.status == status) {
            total += 1;
        }
    }
    return total;
}

void Registry::totals(i64 &live, i64 &archived, i64 &issued) const {
    live = count(STATUS_ACTIVE);
    archived = count(STATUS_ARCHIVED);
    issued = issued_;
}

}  // namespace engine
