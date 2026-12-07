#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool id_order(const Segment& left, const Segment& right) {
    return left.sid < right.sid;
}

}  // namespace

bool Registry::add(const Segment& segment) {
    if (items_.find(segment.sid) != items_.end()) {
        return false;
    }
    items_.emplace(segment.sid, segment);
    return true;
}

Segment* Registry::lookup(const string& sid) {
    auto found = items_.find(sid);
    return found == items_.end() ? nullptr : &found->second;
}

const Segment* Registry::lookup(const string& sid) const {
    auto found = items_.find(sid);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string& sid) {
    return items_.erase(sid) > 0;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

i64 Registry::open_count() const {
    i64 total = 0;
    for (const auto& entry : items_) {
        if (entry.second.status == "OPEN") {
            total += 1;
        }
    }
    return total;
}

vector<Segment> Registry::segments() const {
    vector<Segment> rows;
    for (const auto& entry : items_) {
        rows.push_back(entry.second);
    }
    std::sort(rows.begin(), rows.end(), id_order);
    return rows;
}

vector<Segment> Registry::open_segments() const {
    vector<Segment> rows;
    for (const Segment& segment : segments()) {
        if (segment.status == "OPEN") {
            rows.push_back(segment);
        }
    }
    return rows;
}

vector<Segment> Registry::in_corridor(const string& corridor) const {
    vector<Segment> rows;
    for (const Segment& segment : segments()) {
        if (segment.corridor == corridor) {
            rows.push_back(segment);
        }
    }
    return rows;
}

vector<Segment> Registry::snapshot() const {
    return segments();
}

void Registry::restore(const vector<Segment>& rows) {
    items_.clear();
    for (const Segment& segment : rows) {
        items_.emplace(segment.sid, segment);
    }
}
