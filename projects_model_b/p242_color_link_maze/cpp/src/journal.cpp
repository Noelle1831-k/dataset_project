#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    snapshots.clear();
    actions.clear();
}

void Journal::record(const string &action, const Registry &registry) {
    snapshots.push_back(registry);
    actions.push_back(action);
    if (static_cast<int>(snapshots.size()) > MAX_HISTORY) {
        snapshots.erase(snapshots.begin());
        actions.erase(actions.begin());
    }
}

bool Journal::undo(Registry &registry, string &action) {
    if (snapshots.empty()) return false;
    registry = snapshots.back();
    action = actions.back();
    snapshots.pop_back();
    actions.pop_back();
    return true;
}

vector<string> Journal::history() const { return actions; }

int Journal::size() const { return static_cast<int>(snapshots.size()); }
