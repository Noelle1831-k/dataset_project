#include "app.hpp"

namespace {
constexpr std::size_t kHistoryLimit = 64;
}  // namespace

void History::record(const std::vector<Task> &state) {
    if (frames.size() >= kHistoryLimit) {
        frames.erase(frames.begin());
    }
    frames.push_back(state);
}

bool History::undo(Store &store) {
    if (frames.empty()) {
        return false;
    }
    std::vector<Task> state = frames.back();
    frames.pop_back();
    store.restore(state);
    return true;
}

std::size_t History::depth() const {
    return frames.size();
}
