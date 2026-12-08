#include "common.hpp"

namespace engine {
using namespace std;

void Registry::add(const Segment &segment) {
    if (items_.find(segment.id) != items_.end()) {
        throw ProtocolError(Status::Duplicate);
    }
    items_[segment.id] = segment;
}

const Segment *Registry::get(const string &segmentId) const {
    auto found = items_.find(segmentId);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

Segment Registry::remove(const string &segmentId) {
    auto found = items_.find(segmentId);
    if (found == items_.end()) {
        throw ProtocolError(Status::NotFound);
    }
    Segment segment = found->second;
    items_.erase(found);
    return segment;
}

void Registry::restore(const Segment &segment) {
    items_[segment.id] = segment;
}

vector<Segment> Registry::allSegments() const {
    vector<Segment> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(),
         [](const Segment &left, const Segment &right) {
             return left.id < right.id;
         });
    return result;
}

size_t Registry::count() const {
    return items_.size();
}

map<string, size_t> Registry::statusCounts() const {
    map<string, size_t> counts;
    counts["FREE"] = 0;
    counts["BUSY"] = 0;
    counts["HEAVY"] = 0;
    counts["GRIDLOCK"] = 0;
    for (const auto &entry : items_) {
        counts[entry.second.status] += 1;
    }
    return counts;
}

bool Registry::empty() const {
    return items_.empty();
}

}  // namespace engine
