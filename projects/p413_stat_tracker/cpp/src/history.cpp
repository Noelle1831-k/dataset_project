#include "app.hpp"

using namespace std;

History::History() {
    clear();
}

void History::clear() {
    snapshots.clear();
}

void History::record(const vector<Player> &snapshot) {
    snapshots.push_back(snapshot);
    if (snapshots.size() > 2000) {
        snapshots.erase(snapshots.begin(), snapshots.begin() + 1);
    }
}

int History::depth() const {
    return static_cast<int>(snapshots.size());
}

bool History::undo(vector<Player> &out) {
    if (snapshots.empty()) {
        return false;
    }
    out = snapshots.back();
    snapshots.pop_back();
    return true;
}
