#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 Registry::allocate_seq() {
    const i64 value = next_seq_;
    next_seq_ += 1;
    return value;
}

void Registry::add(const Segment &segment) {
    if (segments_.count(segment.sid) != 0) {
        throw EngineError("DUPLICATE");
    }
    segments_.emplace(segment.sid, segment);
}

const Segment &Registry::get(const string &sid) const {
    const auto found = segments_.find(sid);
    if (found == segments_.end()) {
        throw EngineError("NOT_FOUND");
    }
    return found->second;
}

void Registry::drop(const string &sid) {
    if (segments_.erase(sid) == 0) {
        throw EngineError("NOT_FOUND");
    }
}

void Registry::restore(const Segment &segment) {
    segments_[segment.sid] = segment;
}

bool Registry::contains(const string &sid) const {
    return segments_.count(sid) != 0;
}

vector<Segment> Registry::values() const {
    vector<Segment> result;
    for (const auto &item : segments_) {
        result.push_back(item.second);
    }
    return result;
}

size_t Registry::count() const {
    return segments_.size();
}

i64 Registry::total_volume() const {
    i64 total = 0;
    for (const auto &item : segments_) {
        total += item.second.volume_vph;
    }
    return total;
}

i64 Registry::total_capacity() const {
    i64 total = 0;
    for (const auto &item : segments_) {
        total += item.second.capacity_vph;
    }
    return total;
}

i64 Registry::open_count() const {
    i64 total = 0;
    for (const auto &item : segments_) {
        if (item.second.status == OPEN) {
            total += 1;
        }
    }
    return total;
}

}  // namespace engine
