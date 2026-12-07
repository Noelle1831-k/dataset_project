#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

JournalLog::JournalLog(const State &initial) {
    frames_.push_back({"init", initial});
}

void JournalLog::record(const string &label, const State &state) {
    frames_.push_back({label, state});
}

size_t JournalLog::depth() const {
    return frames_.size() - 1;
}

int JournalLog::rollback(i64 steps, Registry &registry) {
    if (steps < 1 || static_cast<size_t>(steps) > depth()) return 0;
    size_t target = frames_.size() - 1 - static_cast<size_t>(steps);
    registry.restore(frames_[target].second);
    frames_.resize(target + 1);
    return static_cast<int>(steps);
}

} // namespace engine
