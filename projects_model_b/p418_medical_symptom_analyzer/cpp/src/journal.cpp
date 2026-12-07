#include "common.hpp"

using namespace std;
using namespace engine;

int Journal::depth() const {
    return static_cast<int>(frames.size());
}

void Journal::record(const Registry& registry) {
    frames.push_back(registry.snapshot());
    if (static_cast<int>(frames.size()) > JOURNAL_CAP) frames.pop_front();
}

int Journal::rollback(Registry& registry, int steps) {
    if (frames.empty() || steps <= 0) return 0;
    int size = static_cast<int>(frames.size());
    int applied = steps < size ? steps : size;
    vector<Condition> frame = frames[size - applied];
    frames.erase(frames.begin() + (size - applied), frames.end());
    registry.restore(frame);
    return applied;
}

void Journal::clear() {
    frames.clear();
}
