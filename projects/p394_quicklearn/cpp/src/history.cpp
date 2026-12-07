#include "app.hpp"

static void dropOldest(std::vector<std::vector<Card> > &snapshots) {
    if (snapshots.empty()) {
        return;
    }
    snapshots.erase(snapshots.begin());
}

History::History() : snapshots() {
}

void History::push(const std::vector<Card> &cards) {
    /* Deep copy: std::vector<Card> already owns its strings. */
    snapshots.push_back(cards);
    while (static_cast<int>(snapshots.size()) > HISTORY_LIMIT) {
        dropOldest(snapshots);
    }
}

bool History::pop(std::vector<Card> *out) {
    if (snapshots.empty()) {
        return false;
    }
    *out = snapshots.back();
    snapshots.pop_back();
    return true;
}

int History::depth() const {
    return static_cast<int>(snapshots.size());
}
