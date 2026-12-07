#include "app.hpp"

namespace city {

void historyClear(History &h) {
    h.frames.clear();
}

void historyRecord(History &h, const City &c) {
    h.frames.push_back(cloneCity(c));
    if (static_cast<int>(h.frames.size()) > MAX_HISTORY) {
        h.frames.erase(h.frames.begin());
    }
}

bool historyRollback(History &h, City &c) {
    if (h.frames.empty()) {
        return false;
    }
    City snapshot = h.frames.back();
    h.frames.pop_back();
    restoreCity(c, snapshot);
    return true;
}

}  // namespace city
