#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::contains(const string &id) const {
    return frames_.count(id) != 0;
}

const Frame *Registry::get(const string &id) const {
    auto found = frames_.find(id);
    return found == frames_.end() ? nullptr : &found->second;
}

void Registry::put(const Frame &frame) {
    frames_[frame.id] = frame;
}

void Registry::remove(const string &id) {
    frames_.erase(id);
}

i64 Registry::count() const {
    return static_cast<i64>(frames_.size());
}

vector<Frame> Registry::ordered() const {
    vector<Frame> result;
    for (const auto &entry : frames_) result.push_back(entry.second);
    return result;
}

map<string, i64> Registry::aggregate() const {
    map<string, i64> counts{{"active", 0}, {"retired", 0}};
    for (const auto &entry : frames_) counts[entry.second.status] += 1;
    return counts;
}

vector<Frame> Registry::snapshot() const {
    return ordered();
}

void Registry::restore(const vector<Frame> &frames) {
    frames_.clear();
    for (const Frame &frame : frames) frames_[frame.id] = frame;
}

} // namespace engine
