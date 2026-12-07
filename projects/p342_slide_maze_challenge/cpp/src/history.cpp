#include "app.hpp"

#include <cstddef>

static Snapshot capture(const Level &level) {
    Snapshot saved;
    saved.grid = level.grid;
    saved.px = level.px;
    saved.py = level.py;
    saved.status = level.status;
    saved.moves = level.moves;
    saved.score = level.score;
    saved.stars = level.stars;
    saved.traps = level.traps;
    return saved;
}

void push_history(Level &level) {
    if (level.history.size() >= 100) {
        level.history.erase(level.history.begin());
    }
    level.history.push_back(capture(level));
}

bool undo_level(Level &level) {
    if (level.history.empty()) {
        return false;
    }
    Snapshot saved = level.history.back();
    level.history.pop_back();
    level.grid = saved.grid;
    level.px = saved.px;
    level.py = saved.py;
    level.status = saved.status;
    level.moves = saved.moves;
    level.score = saved.score;
    level.stars = saved.stars;
    level.traps = saved.traps;
    return true;
}
