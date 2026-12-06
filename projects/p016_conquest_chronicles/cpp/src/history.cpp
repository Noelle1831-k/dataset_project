#include "app.hpp"

#include <algorithm>

using namespace std;

namespace history {

void record(Store &store) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(store.snapshot());
}

int undo(Store &store, int steps) {
    if (steps <= 0) {
        return -1;
    }
    int available = static_cast<int>(store.history.size());
    if (available == 0) {
        return 0;
    }
    int bounded = min(steps, MAX_HISTORY);
    int actual = min(bounded, available);
    int position = available - actual;
    Snapshot state = store.history[position];
    store.restore(state);
    store.history.erase(store.history.begin() + position, store.history.end());
    return actual;
}

int size(const Store &store) {
    return static_cast<int>(store.history.size());
}

}
