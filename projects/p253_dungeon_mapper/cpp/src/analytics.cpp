#include "../src/app.hpp"

namespace app {

ScoreInfo scoreState(State &state) {
    ensureReady(state);
    std::vector<std::pair<std::string, Tile>> tiles = filterTiles(state, 0);
    int tileTotal = 0;
    for (std::size_t i = 0; i < tiles.size(); i += 1) {
        tileTotal += tilePoints(tiles[i].second);
    }
    std::pair<int, int> graph = componentStats(state);
    ScoreInfo info;
    info.links = static_cast<int>(state.edges.size());
    info.components = graph.first;
    info.largest = graph.second;
    info.tiles = static_cast<int>(tiles.size());
    info.total = tileTotal + 3 * info.links + 5 * info.largest;
    return info;
}

std::string scoreReport(State &state) {
    ScoreInfo info = scoreState(state);
    return "SCORE " + std::to_string(info.total) +
           " tiles=" + std::to_string(info.tiles) +
           " links=" + std::to_string(info.links) +
           " components=" + std::to_string(info.components) +
           " largest=" + std::to_string(info.largest);
}

StatsInfo statsState(State &state) {
    ensureReady(state);
    std::vector<std::pair<std::string, Tile>> tiles = filterTiles(state, 0);
    StatsInfo info;
    for (int i = 0; i < 4; i += 1) {
        info.counts[i] = 0;
    }
    int valueTotal = 0;
    int valueMax = 0;
    for (std::size_t i = 0; i < tiles.size(); i += 1) {
        int kind = tiles[i].second.kind;
        int value = tiles[i].second.value;
        if (kind >= 1 && kind <= 4) {
            info.counts[kind - 1] += 1;
        }
        valueTotal += value;
        if (value > valueMax) {
            valueMax = value;
        }
    }
    info.count = static_cast<int>(tiles.size());
    info.value = valueTotal;
    info.mean = info.count > 0 ? valueTotal / info.count : 0;
    info.maxValue = valueMax;
    info.links = static_cast<int>(state.edges.size());
    std::pair<int, int> graph = componentStats(state);
    info.components = graph.first;
    info.largest = graph.second;
    return info;
}

std::string statsReport(State &state) {
    StatsInfo info = statsState(state);
    return "STATS tiles=" + std::to_string(info.count) +
           " value=" + std::to_string(info.value) +
           " mean=" + std::to_string(info.mean) +
           " max=" + std::to_string(info.maxValue) +
           " rooms=" + std::to_string(info.counts[0]) +
           " corridors=" + std::to_string(info.counts[1]) +
           " traps=" + std::to_string(info.counts[2]) +
           " treasures=" + std::to_string(info.counts[3]) +
           " links=" + std::to_string(info.links) +
           " components=" + std::to_string(info.components) +
           " largest=" + std::to_string(info.largest);
}

}
