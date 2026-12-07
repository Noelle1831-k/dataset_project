#include "app.hpp"

namespace app {

int pushFrame(History &hist, const Game &game) {
    hist.frames.push_back(snapshot(game));
    if (static_cast<int>(hist.frames.size()) > MAX_DEPTH) {
        hist.frames.erase(hist.frames.begin());
    }
    return static_cast<int>(hist.frames.size());
}

bool popFrame(History &hist, Game &out) {
    if (hist.frames.empty()) {
        return false;
    }
    out = hist.frames.back();
    hist.frames.pop_back();
    return true;
}

void clearFrames(History &hist) {
    hist.frames.clear();
}

int depth(const History &hist) {
    return static_cast<int>(hist.frames.size());
}

std::string undoCommand(History &hist, Game &game) {
    Game frame;
    if (!popFrame(hist, frame)) {
        return ERR_EMPTY;
    }
    restore(game, frame);
    return "OK UNDO " + std::to_string(depth(hist));
}

}  // namespace app
