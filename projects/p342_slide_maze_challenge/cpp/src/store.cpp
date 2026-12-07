#include "app.hpp"

Level *store_find(Store &store, const std::string &ident) {
    for (Level &level : store.levels) {
        if (level.id == ident) {
            return &level;
        }
    }
    return nullptr;
}

int store_count(const Store &store) {
    return static_cast<int>(store.levels.size());
}

int store_add(Store &store, const std::string &ident, int rows, int cols,
              const std::vector<std::string> &cells) {
    if (store_count(store) >= 50) {
        return 2;
    }
    int players = 0;
    int exits = 0;
    int px = 0;
    int py = 0;
    for (int y = 0; y < rows; y += 1) {
        for (int x = 0; x < cols; x += 1) {
            char ch = cells[y][x];
            if (ch == 'P') {
                players += 1;
                px = x;
                py = y;
            } else if (ch == 'E') {
                exits += 1;
            }
        }
    }
    if (players != 1 || exits != 1) {
        return 1;
    }
    Level level;
    level.id = ident;
    level.rows = rows;
    level.cols = cols;
    level.grid = cells;
    level.px = px;
    level.py = py;
    level.status = "PLAYING";
    level.moves = 0;
    level.score = 0;
    level.stars = 0;
    level.traps = 0;
    store.levels.push_back(level);
    return 0;
}

bool store_delete(Store &store, const std::string &ident) {
    for (std::size_t index = 0; index < store.levels.size(); index += 1) {
        if (store.levels[index].id == ident) {
            store.levels.erase(store.levels.begin() + index);
            return true;
        }
    }
    return false;
}
