#include "app.hpp"
using namespace std;

namespace history {

void clear(History &history) {
    history.snapshots.clear();
}

void push(History &history, const store::Town &snapshot) {
    history.snapshots.push_back(snapshot);
    if (static_cast<int>(history.snapshots.size()) > MAX_HISTORY) {
        history.snapshots.erase(history.snapshots.begin());
    }
}

bool undo(History &history, store::Town &restored) {
    if (history.snapshots.empty()) {
        return false;
    }
    restored = history.snapshots.back();
    history.snapshots.pop_back();
    return true;
}

int depth(const History &history) {
    return static_cast<int>(history.snapshots.size());
}

}  // namespace history
