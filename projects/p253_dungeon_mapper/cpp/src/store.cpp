#include "../src/app.hpp"

namespace app {

State newState() {
    State state;
    state.ready = false;
    state.w = 0;
    state.h = 0;
    state.tiles.clear();
    state.edges.clear();
    state.history.clear();
    return state;
}

void ensureReady(const State &state) {
    if (!state.ready) {
        throw AppError{"NOINIT"};
    }
}

void initState(State &state, int w, int h) {
    state.ready = true;
    state.w = w;
    state.h = h;
    state.tiles.clear();
    state.edges.clear();
    state.history.clear();
}

Tile *findTile(State &state, const std::string &tileId) {
    std::map<std::string, Tile>::iterator it = state.tiles.find(tileId);
    if (it == state.tiles.end()) {
        return NULL;
    }
    return &it->second;
}

std::string positionOwner(const State &state, int x, int y) {
    for (std::map<std::string, Tile>::const_iterator it = state.tiles.begin(); it != state.tiles.end(); ++it) {
        if (it->second.x == x && it->second.y == y) {
            return it->first;
        }
    }
    return "";
}

Snapshot snapshotMap(const State &state) {
    Snapshot snap;
    snap.ready = state.ready;
    snap.w = state.w;
    snap.h = state.h;
    snap.tiles = state.tiles;
    snap.edges = state.edges;
    return snap;
}

void restoreMap(State &state, const Snapshot &snap) {
    state.ready = snap.ready;
    state.w = snap.w;
    state.h = snap.h;
    state.tiles = snap.tiles;
    state.edges = snap.edges;
}

}
