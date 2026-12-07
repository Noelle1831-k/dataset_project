#include "app.hpp"

namespace app {

void historyInit(History &hist, size_t limit) {
    hist.frames.clear();
    hist.limit = limit;
}

void historyRecord(History &hist, const std::vector<Ticket> &snapshot) {
    hist.frames.push_back(snapshot);
    if (hist.frames.size() > hist.limit) {
        hist.frames.erase(hist.frames.begin());
    }
}

bool historyUndo(History &hist, std::vector<Ticket> &snapshot) {
    if (hist.frames.empty()) {
        return false;
    }
    snapshot = hist.frames.back();
    hist.frames.pop_back();
    return true;
}

size_t historySize(const History &hist) {
    return hist.frames.size();
}

}  // namespace app
