#include "app.hpp"

History new_history() {
    return {};
}

void history_clear(History &history) {
    history.states.clear();
}

void history_push(History &history, const Game &game) {
    if (history.states.size() >= 40) {
        history.states.erase(history.states.begin());
    }
    history.states.push_back(game);
}

bool history_undo(History &history, Game &restored) {
    if (history.states.empty()) {
        return false;
    }
    restored = history.states.back();
    history.states.pop_back();
    return true;
}

bool history_discard(History &history) {
    if (history.states.empty()) {
        return false;
    }
    history.states.pop_back();
    return true;
}

int history_size(const History &history) {
    return static_cast<int>(history.states.size());
}
