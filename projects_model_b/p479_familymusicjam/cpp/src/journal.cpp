#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::record(const map<string, Track> &state) {
    snapshots_.push_back(state);
    ++revisions_;
}

size_t JournalLog::depth() const {
    return snapshots_.size();
}

i64 JournalLog::revisions() const {
    return revisions_;
}

map<string, Track> JournalLog::rewind(size_t steps) {
    map<string, Track> restored;
    if (steps == 0) {
        return restored;
    }
    for (size_t i = 0; i < steps; ++i) {
        restored = snapshots_.back();
        snapshots_.pop_back();
    }
    return restored;
}

}  // namespace engine
