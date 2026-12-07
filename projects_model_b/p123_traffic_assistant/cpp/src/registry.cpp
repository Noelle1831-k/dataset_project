#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &sid) const {
    return items_.find(sid) != items_.end();
}

const Segment *Registry::find(const string &sid) const {
    auto it = items_.find(sid);
    return it == items_.end() ? nullptr : &it->second;
}

Segment *Registry::find(const string &sid) {
    auto it = items_.find(sid);
    return it == items_.end() ? nullptr : &it->second;
}

void Registry::put(const Segment &seg) {
    items_[seg.sid] = seg;
}

bool Registry::drop(const string &sid) {
    return items_.erase(sid) > 0;
}

size_t Registry::count() const {
    return items_.size();
}

vector<string> Registry::ids() const {
    vector<string> out;
    out.reserve(items_.size());
    for (const auto &entry : items_) {
        out.push_back(entry.first);
    }
    sort(out.begin(), out.end());
    return out;
}

vector<Segment> Registry::ordered() const {
    vector<Segment> out;
    vector<string> keys = ids();
    out.reserve(keys.size());
    for (const auto &key : keys) {
        out.push_back(items_.at(key));
    }
    return out;
}

i64 Registry::bump() {
    rev_ += 1;
    return rev_;
}

i64 Registry::revision() const {
    return rev_;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.rev = rev_;
    snap.segs = ordered();
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    rev_ = snap.rev;
    items_.clear();
    for (const auto &seg : snap.segs) {
        items_[seg.sid] = seg;
    }
}
