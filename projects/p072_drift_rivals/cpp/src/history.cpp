#include "app.hpp"

using namespace std;

// Undo stack recording snapshots and replaying inverse transitions.

void History::clear() {
    items.clear();
}

void History::push(const World &w) {
    items.push_back(w);
    if (items.size() > 2000) {
        items.erase(items.begin());
    }
}

size_t History::depth() const {
    return items.size();
}

bool History::rollback(World &w, int k) {
    if (k <= 0 || static_cast<size_t>(k) > items.size()) {
        return false;
    }
    World target;
    for (int step = 0; step < k; step += 1) {
        target = items.back();
        items.pop_back();
    }
    w = target;
    return true;
}
