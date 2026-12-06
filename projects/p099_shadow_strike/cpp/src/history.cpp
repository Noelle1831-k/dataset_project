#include "app.hpp"

using namespace std;

void historyPush(History &history, const GameState &state) {
    history.states.push_back(state);
    if (static_cast<int>(history.states.size()) > MAX_HISTORY) {
        history.states.erase(history.states.begin());
    }
}

bool historyUndo(History &history, GameState &state) {
    if (history.states.empty()) {
        return false;
    }
    state = history.states.back();
    history.states.pop_back();
    return true;
}

int historyDepth(const History &history) {
    return static_cast<int>(history.states.size());
}

void historyClear(History &history) {
    history.states.clear();
}
