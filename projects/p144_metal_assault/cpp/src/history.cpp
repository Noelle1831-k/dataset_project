#include "app.hpp"

using namespace std;

namespace app {

const int HISTORY_LIMIT = 64;

void pushHistory(vector<Snapshot> &stack, const World &world) {
    stack.push_back(snapshot(world));
    if ((int)stack.size() > HISTORY_LIMIT) {
        stack.erase(stack.begin());
    }
}

bool popHistory(vector<Snapshot> &stack, Snapshot &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    return true;
}

string undoAction(World &world, vector<Snapshot> &stack) {
    if (stack.empty()) {
        return err("UNDO_EMPTY");
    }
    Snapshot snap = stack.back();
    stack.pop_back();
    restore(world, snap);
    return "OK UNDO restored=" + to_string((int)stack.size());
}

void clearHistory(vector<Snapshot> &stack) {
    while (!stack.empty()) {
        stack.pop_back();
    }
}

}  // namespace app
