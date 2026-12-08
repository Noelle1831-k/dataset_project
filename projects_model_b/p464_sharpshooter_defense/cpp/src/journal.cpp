#include "common.hpp"

using namespace std;
using namespace engine;

static const int MAX_HISTORY = 200;

void Journal::reset() {
    history.clear();
}

void Journal::record(const Registry& registry) {
    history.push_back(registry.snapshot());
    if (static_cast<int>(history.size()) > MAX_HISTORY) {
        history.pop_front();
    }
}

bool Journal::rollback(Registry& registry, int steps) {
    if (steps <= 0 || steps > static_cast<int>(history.size())) {
        return false;
    }
    int target = static_cast<int>(history.size()) - steps;
    registry.restore(history[target]);
    history.erase(history.begin() + target, history.end());
    return true;
}

int Journal::depth() const {
    return static_cast<int>(history.size());
}
