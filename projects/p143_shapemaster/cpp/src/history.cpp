#include "app.hpp"

namespace {

const size_t HISTORY_CAPACITY = 32;

}  // namespace

bool historyPush(State &state) {
    std::map<long long, Shape> frame = snapshotShapes(state);
    if (state.history.size() >= HISTORY_CAPACITY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(frame);
    return true;
}

long long historyUndo(State &state) {
    if (state.history.empty()) {
        return -1;
    }
    std::map<long long, Shape> frame = state.history.back();
    state.history.pop_back();
    restoreShapes(state, frame);
    return static_cast<long long>(state.history.size());
}
