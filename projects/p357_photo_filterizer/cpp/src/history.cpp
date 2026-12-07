#include "app.hpp"

using namespace std;

bool pushSnapshot(Store &store, Image &image) {
    vector<Snapshot> *stack = storeStack(store, image.ident);
    if (stack == NULL) {
        return false;
    }
    if (static_cast<int>(stack->size()) >= MAX_HISTORY) {
        return false;
    }
    stack->push_back(takeSnapshot(image));
    return true;
}

bool undoSnapshot(Store &store, Image &image, int &remaining) {
    vector<Snapshot> *stack = storeStack(store, image.ident);
    if (stack == NULL || stack->empty()) {
        return false;
    }
    Snapshot snap = stack->back();
    stack->pop_back();
    restoreSnapshot(image, snap);
    remaining = static_cast<int>(stack->size());
    return true;
}
