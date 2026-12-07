#include "../src/app.hpp"

namespace app {

int tilePoints(const Tile &tile) {
    int value = tile.value;
    int kind = tile.kind;
    if (kind == 1) {
        return 8 + value;
    }
    if (kind == 2) {
        return 5 + value / 2;
    }
    if (kind == 3) {
        return -(6 + value);
    }
    if (kind == 4) {
        return 12 + value * 2;
    }
    return 0;
}

static bool rankLess(const std::pair<std::string, int> &left, const std::pair<std::string, int> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

std::vector<std::pair<std::string, int>> rankTiles(State &state, int k, int kind) {
    ensureReady(state);
    if (k < 1 || k > MAX_TILES) {
        throw AppError{"LIMIT"};
    }
    std::vector<std::pair<std::string, int>> scored;
    std::vector<std::pair<std::string, Tile>> tiles = filterTiles(state, kind);
    for (std::size_t i = 0; i < tiles.size(); i += 1) {
        scored.push_back(std::make_pair(tiles[i].first, tilePoints(tiles[i].second)));
    }
    std::sort(scored.begin(), scored.end(), rankLess);
    if (static_cast<int>(scored.size()) > k) {
        scored.resize(static_cast<std::size_t>(k));
    }
    return scored;
}

std::string formatTop(State &state, int k, int kind) {
    std::vector<std::pair<std::string, int>> scored = rankTiles(state, k, kind);
    if (scored.empty()) {
        return "TOP 0";
    }
    std::string output = "TOP " + std::to_string(scored.size());
    for (std::size_t i = 0; i < scored.size(); i += 1) {
        output += " " + scored[i].first + ":" + std::to_string(scored[i].second);
    }
    return output;
}

}
