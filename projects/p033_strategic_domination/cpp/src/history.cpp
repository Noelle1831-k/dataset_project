#include "app.hpp"

void clearHistory(History &history) {
    history.frames.clear();
}

static void dropOldestFrame(History &history) {
    for (std::size_t index = 1; index < history.frames.size(); ++index) {
        history.frames[index - 1] = history.frames[index];
    }
    history.frames.pop_back();
}

void recordHistory(History &history, const GameState &state) {
    if (static_cast<int>(history.frames.size()) >= MAX_HISTORY) {
        dropOldestFrame(history);
    }
    history.frames.push_back(state);
}

bool undoHistory(History &history, GameState &state) {
    if (history.frames.empty()) {
        return false;
    }
    state = history.frames.back();
    history.frames.pop_back();
    return true;
}

