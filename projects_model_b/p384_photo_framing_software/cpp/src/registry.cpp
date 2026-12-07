#include "common.hpp"

using namespace std;

namespace engine {

int Registry::count() const {
    return static_cast<int>(frames_.size());
}

bool Registry::contains(const string& id) const {
    return frames_.count(id) != 0;
}

Frame Registry::get(const string& id) const {
    const auto found = frames_.find(id);
    if (found == frames_.end()) throw ProtocolError{Status::NotFound, "NOT_FOUND"};
    return found->second;
}

void Registry::add(const Frame& frame) {
    if (frames_.count(frame.frame_id) != 0) throw ProtocolError{Status::BadArg, "CONFLICT"};
    frames_.emplace(frame.frame_id, frame);
    ++additions_;
}

void Registry::replace(const Frame& frame) {
    const auto found = frames_.find(frame.frame_id);
    if (found == frames_.end()) throw ProtocolError{Status::NotFound, "NOT_FOUND"};
    found->second = frame;
}

void Registry::remove(const string& id) {
    const auto found = frames_.find(id);
    if (found == frames_.end()) throw ProtocolError{Status::NotFound, "NOT_FOUND"};
    frames_.erase(found);
    ++removals_;
}

vector<Frame> Registry::all_frames() const {
    vector<Frame> rows;
    rows.reserve(frames_.size());
    for (const auto& entry : frames_) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const Frame& left, const Frame& right) {
        return left.frame_id < right.frame_id;
    });
    return rows;
}

FrameMap Registry::snapshot() const {
    return frames_;
}

void Registry::restore(const FrameMap& saved) {
    frames_ = saved;
}

i64 Registry::additions() const {
    return additions_;
}

i64 Registry::removals() const {
    return removals_;
}

}  // namespace engine
