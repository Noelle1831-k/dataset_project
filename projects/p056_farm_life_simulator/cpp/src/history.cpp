#include "app.hpp"

using namespace std;

static const int MAX_HISTORY = 20;

void historyPush(History &history, const Farm &farm) {
    history.items.push_back(farm);
    if (static_cast<int>(history.items.size()) > MAX_HISTORY) {
        history.items.erase(history.items.begin());
    }
}

bool historyUndo(History &history, Farm &farm) {
    if (history.items.empty()) {
        return false;
    }
    farm = history.items.back();
    history.items.pop_back();
    return true;
}

void historyClear(History &history) {
    history.items.clear();
}

int historyDepth(const History &history) {
    return static_cast<int>(history.items.size());
}
