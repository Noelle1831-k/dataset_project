#include "common.hpp"
using namespace std;
using namespace engine;

constexpr size_t MAX_FRAMES = 256;

size_t Journal::depth() const {
    return frames.size();
}

bool Journal::empty() const {
    return frames.empty();
}

size_t Journal::checkpoint() const {
    return frames.size();
}

void Journal::record(const Registry& registry) {
    if (frames.size() >= MAX_FRAMES) frames.erase(frames.begin());
    frames.push_back(registry.snapshot());
}

int Journal::rollback(Registry& registry, int count) {
    const size_t start = frames.size() - static_cast<size_t>(count);
    const vector<Expression> frame = frames[start];
    frames.erase(frames.begin() + static_cast<long>(start), frames.end());
    registry.restore(frame);
    return count;
}
