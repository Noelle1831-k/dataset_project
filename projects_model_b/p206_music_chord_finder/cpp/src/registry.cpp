#include "common.hpp"

namespace engine {

bool Registry::contains(i64 event_id) const {
    return events_.find(event_id) != events_.end();
}

std::optional<Event> Registry::get(i64 event_id) const {
    const auto found = events_.find(event_id);
    return found == events_.end() ? std::nullopt : std::optional<Event>(found->second);
}

void Registry::add(const Event &event) {
    events_[event.id] = event;
}

void Registry::replace(const Event &event) {
    events_[event.id] = event;
}

std::optional<Event> Registry::remove(i64 event_id) {
    const auto found = events_.find(event_id);
    if (found == events_.end()) {
        return std::nullopt;
    }
    const Event value = found->second;
    events_.erase(found);
    return value;
}

std::vector<Event> Registry::ordered() const {
    std::vector<Event> rows;
    for (const auto &pair : events_) {
        rows.push_back(pair.second);
    }
    return rows;
}

std::size_t Registry::count() const {
    return events_.size();
}

i64 Registry::total_beats() const {
    i64 total = 0;
    for (const auto &pair : events_) {
        total += pair.second.beats;
    }
    return total;
}

Snapshot Registry::snapshot() const {
    return events_;
}

void Registry::restore(const Snapshot &snapshot) {
    events_ = snapshot;
}

}  // namespace engine
