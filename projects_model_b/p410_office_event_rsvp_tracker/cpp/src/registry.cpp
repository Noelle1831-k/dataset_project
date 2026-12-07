#include "common.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace engine {

Status Registry::create(const std::string& id, i64 capacity) {
    if (events_.find(id) != events_.end()) return Status::Exists;
    ++sequence_;
    events_.emplace(id, make_event(id, capacity, sequence_));
    return Status::Ok;
}

Event* Registry::get(const std::string& id) {
    auto found = events_.find(id);
    return found == events_.end() ? nullptr : &found->second;
}

const Event* Registry::get(const std::string& id) const {
    auto found = events_.find(id);
    return found == events_.end() ? nullptr : &found->second;
}

bool Registry::has(const std::string& id) const {
    return events_.find(id) != events_.end();
}

void Registry::put(const Event& event) {
    events_[event.id] = event;
}

bool Registry::remove(const std::string& id) {
    return events_.erase(id) > 0;
}

std::vector<Event> Registry::all() const {
    std::vector<Event> result;
    for (const auto& item : events_) result.push_back(item.second);
    std::sort(result.begin(), result.end(),
              [](const Event& left, const Event& right) { return left.seq < right.seq; });
    return result;
}

}  // namespace engine
