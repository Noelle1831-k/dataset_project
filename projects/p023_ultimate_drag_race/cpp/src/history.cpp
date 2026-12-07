#include "app.hpp"

bool pushSnapshot(Engine &eng, const std::string &label) {
    while (static_cast<int>(eng.history.size()) >= MAX_HISTORY) {
        eng.history.erase(eng.history.begin());
    }
    Snapshot snap = cloneState(eng);
    snap.label = label;
    eng.history.push_back(snap);
    return true;
}

std::string dropSnapshot(Engine &eng) {
    if (eng.history.empty()) {
        return "";
    }
    std::string label = eng.history.back().label;
    eng.history.pop_back();
    return label;
}

std::string undoLast(Engine &eng) {
    if (eng.history.empty()) {
        return "";
    }
    Snapshot snap = eng.history.back();
    eng.history.pop_back();
    std::string label = snap.label;
    restoreState(eng, snap);
    return label;
}

int historyDepth(const Engine &eng) {
    int total = 0;
    for (std::size_t i = 0; i < eng.history.size(); i += 1) {
        total += 1;
    }
    return total;
}
