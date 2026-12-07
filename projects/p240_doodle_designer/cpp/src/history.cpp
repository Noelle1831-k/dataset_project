#include "app.hpp"

void remember(Doodle &doodle) {
    Snapshot snap = doodle.snapshot();
    if (static_cast<int>(doodle.history.size()) >= MAX_HISTORY) {
        doodle.history.erase(doodle.history.begin());
        doodle.history.push_back(snap);
        return;
    }
    doodle.history.push_back(snap);
}

const char *undo(Doodle &doodle) {
    int count = static_cast<int>(doodle.history.size());
    if (count == 0) {
        return "EMPTY_HISTORY";
    }
    Snapshot snap = doodle.history.back();
    doodle.history.pop_back();
    doodle.restore(snap);
    return nullptr;
}

int depth(const Doodle &doodle) {
    int total = 0;
    for (const Snapshot &item : doodle.history) {
        if (item.width >= 0) {
            total += 1;
        }
    }
    return total;
}
