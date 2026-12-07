#include "common.hpp"

using namespace std;

namespace engine {

size_t Journal::depth() const {
    return snapshots_.size();
}

i64 Journal::revision() const {
    return revision_;
}

i64 Journal::bump() {
    ++revision_;
    return revision_;
}

void Journal::record(const FrameMap& snapshot) {
    snapshots_.push_back(snapshot);
}

FrameMap Journal::rewind(size_t steps) {
    FrameMap target;
    for (size_t count = 0; count < steps; ++count) {
        target = snapshots_.back();
        snapshots_.pop_back();
    }
    replayed_ += static_cast<i64>(steps);
    return target;
}

vector<string> Journal::history_rows() const {
    return {"history depth=" + to_string(depth()) + " revision="
            + to_string(revision_) + " replayed=" + to_string(replayed_)};
}

}  // namespace engine
