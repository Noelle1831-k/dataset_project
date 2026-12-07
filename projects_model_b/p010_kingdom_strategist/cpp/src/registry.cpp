#include "common.hpp"

namespace engine {

void Registry::add(const Kingdom& kingdom) {
    const auto inserted = items_.insert_or_assign(kingdom.kid, kingdom);
    if (inserted.second) {
        order_.push_back(kingdom.kid);
    }
    ++created_;
}

Status Registry::locate(const std::string& kid, Kingdom*& result) {
    const auto found = items_.find(kid);
    if (found == items_.end()) {
        result = nullptr;
        return Status::NotFound;
    }
    result = &found->second;
    return Status::Ok;
}

bool Registry::has(const std::string& kid) const {
    return items_.find(kid) != items_.end();
}

Snapshot Registry::snapshot() const {
    Snapshot records;
    records.reserve(order_.size());
    for (const std::string& kid : order_) {
        records.push_back(items_.at(kid));
    }
    return records;
}

void Registry::restore(const Snapshot& records) {
    items_.clear();
    order_.clear();
    for (const Kingdom& kingdom : records) {
        const auto inserted = items_.insert_or_assign(kingdom.kid, kingdom);
        if (inserted.second) {
            order_.push_back(kingdom.kid);
        }
    }
    ++mutations_;
}

std::size_t Registry::count() const {
    return items_.size();
}

std::size_t Registry::active_count() const {
    std::size_t active = 0;
    for (const std::string& kid : order_) {
        if (items_.at(kid).status == kActive) {
            ++active;
        }
    }
    return active;
}

std::size_t Registry::created() const {
    return created_;
}

std::size_t Registry::mutations() const {
    return mutations_;
}

}  // namespace engine
