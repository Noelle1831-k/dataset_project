#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Journal::Journal(Registry *owner) : registry(owner) {}

size_t Journal::record(const string &label) {
    (void)label;
    frames.push_back(registry->snapshot());
    ++appliedTotal;
    if (frames.size() > limit) frames.erase(frames.begin());
    return frames.size();
}

size_t Journal::available() const { return frames.size(); }

bool Journal::rollback(i64 steps, size_t &remaining) {
    if (steps < 1 || frames.empty() || steps > static_cast<i64>(frames.size())) return false;
    i64 target = static_cast<i64>(frames.size()) - steps - 1;
    unordered_map<string, Character> snapshotState;
    if (target >= 0) snapshotState = frames[static_cast<size_t>(target)];
    frames.resize(static_cast<size_t>(target + 1));
    registry->restore(snapshotState);
    remaining = frames.size();
    return true;
}

} // namespace engine
