#include "app.hpp"

void historyClear(History &hist) {
    hist.entries.clear();
}

int historyDepth(const History &hist) {
    return static_cast<int>(hist.entries.size());
}

bool historyPush(History &hist, const Record &rec) {
    hist.entries.push_back(rec);
    if (static_cast<int>(hist.entries.size()) > MAX_HISTORY) {
        hist.entries.erase(hist.entries.begin());
    }
    return true;
}

bool historyCanUndo(const History &hist) {
    return !hist.entries.empty();
}

vector<Record> historyTake(History &hist, int count) {
    vector<Record> taken;
    int step = 0;
    while (step < count && !hist.entries.empty()) {
        taken.push_back(hist.entries.back());
        hist.entries.pop_back();
        step += 1;
    }
    return taken;
}
