#include "../src/app.hpp"

namespace app {

std::string addTile(State &state, const std::string &tileId, int kind, int x, int y, int value) {
    ensureReady(state);
    if (findTile(state, tileId) != NULL) {
        throw AppError{"EXISTS"};
    }
    if (static_cast<int>(state.tiles.size()) >= MAX_TILES) {
        throw AppError{"CAPACITY"};
    }
    if (x < 0 || x >= state.w || y < 0 || y >= state.h) {
        throw AppError{"RANGE"};
    }
    if (value < 0 || value > 999) {
        throw AppError{"RANGE"};
    }
    std::string owner = positionOwner(state, x, y);
    if (!owner.empty()) {
        throw AppError{"POS"};
    }
    historyRecord(state);
    Tile tile;
    tile.kind = kind;
    tile.x = x;
    tile.y = y;
    tile.value = value;
    state.tiles[tileId] = tile;
    return tileId;
}

std::string editTile(State &state, const std::string &tileId, int x, int y, int value) {
    ensureReady(state);
    Tile *tile = findTile(state, tileId);
    if (tile == NULL) {
        throw AppError{"MISSING"};
    }
    if (x < 0 || x >= state.w || y < 0 || y >= state.h) {
        throw AppError{"RANGE"};
    }
    if (value < 0 || value > 999) {
        throw AppError{"RANGE"};
    }
    std::string owner = positionOwner(state, x, y);
    if (!owner.empty() && owner != tileId) {
        throw AppError{"POS"};
    }
    historyRecord(state);
    tile->x = x;
    tile->y = y;
    tile->value = value;
    return tileId;
}

std::string deleteTile(State &state, const std::string &tileId) {
    ensureReady(state);
    if (findTile(state, tileId) == NULL) {
        throw AppError{"MISSING"};
    }
    historyRecord(state);
    state.tiles.erase(tileId);
    std::vector<Edge> kept;
    for (std::size_t i = 0; i < state.edges.size(); i += 1) {
        if (state.edges[i].first != tileId && state.edges[i].second != tileId) {
            kept.push_back(state.edges[i]);
        }
    }
    state.edges = kept;
    return tileId;
}

std::pair<std::string, std::string> linkTiles(State &state, const std::string &first, const std::string &second) {
    ensureReady(state);
    if (findTile(state, first) == NULL || findTile(state, second) == NULL) {
        throw AppError{"MISSING"};
    }
    if (first == second) {
        throw AppError{"DUP"};
    }
    if (static_cast<int>(state.edges.size()) >= MAX_EDGES) {
        throw AppError{"CAPACITY"};
    }
    for (std::size_t i = 0; i < state.edges.size(); i += 1) {
        const Edge &edge = state.edges[i];
        bool same = edge.first == first && edge.second == second;
        bool swapped = edge.first == second && edge.second == first;
        if (same || swapped) {
            throw AppError{"DUP"};
        }
    }
    historyRecord(state);
    Edge edge;
    edge.first = first;
    edge.second = second;
    state.edges.push_back(edge);
    return std::make_pair(first, second);
}

}
