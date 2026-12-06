#include "app.hpp"
using namespace std;

namespace planner {
void History::record(const State &state) {
    if (static_cast<int>(frames.size()) >= MAX_HISTORY) {
        frames.erase(frames.begin());
    }
    frames.push_back(state);
}

int History::depth() const {
    return static_cast<int>(frames.size());
}

bool History::undo(State &state) {
    if (frames.empty()) {
        return false;
    }
    state = frames.back();
    frames.pop_back();
    return true;
}
}
