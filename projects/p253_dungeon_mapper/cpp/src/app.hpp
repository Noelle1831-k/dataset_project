#ifndef DUNGEON_APP_HPP
#define DUNGEON_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <utility>
#include <algorithm>

namespace app {

const int MAX_TILES = 64;
const int MAX_EDGES = 256;
const int MAX_HISTORY = 40;
const int MAX_DIM = 50;

struct AppError {
    std::string code;
};

struct Tile {
    int kind;
    int x;
    int y;
    int value;
};

struct Edge {
    std::string first;
    std::string second;
};

struct Snapshot {
    bool ready;
    int w;
    int h;
    std::map<std::string, Tile> tiles;
    std::vector<Edge> edges;
};

struct State {
    bool ready;
    int w;
    int h;
    std::map<std::string, Tile> tiles;
    std::vector<Edge> edges;
    std::vector<Snapshot> history;
};

struct ScoreInfo {
    int total;
    int tiles;
    int links;
    int components;
    int largest;
};

struct StatsInfo {
    int count;
    int value;
    int mean;
    int maxValue;
    int counts[4];
    int links;
    int components;
    int largest;
};

std::vector<std::string> splitLine(const std::string &line);
int parseIntToken(const std::string &token);
bool validId(const std::string &token);
int parseKind(const std::string &token);
std::string kindName(int kind);

State newState();
void ensureReady(const State &state);
void initState(State &state, int w, int h);
Tile *findTile(State &state, const std::string &tileId);
std::string positionOwner(const State &state, int x, int y);
Snapshot snapshotMap(const State &state);
void restoreMap(State &state, const Snapshot &snap);

std::string addTile(State &state, const std::string &tileId, int kind, int x, int y, int value);
std::string editTile(State &state, const std::string &tileId, int x, int y, int value);
std::string deleteTile(State &state, const std::string &tileId);
std::pair<std::string, std::string> linkTiles(State &state, const std::string &first, const std::string &second);

bool historyEmpty(const State &state);
int historyTrim(State &state);
int historyRecord(State &state);
void undo(State &state);
int historyDepth(const State &state);

std::vector<std::pair<std::string, Tile>> filterTiles(State &state, int kind);
std::pair<int, int> componentStats(State &state);

int tilePoints(const Tile &tile);
std::vector<std::pair<std::string, int>> rankTiles(State &state, int k, int kind);
std::string formatTop(State &state, int k, int kind);

ScoreInfo scoreState(State &state);
std::string scoreReport(State &state);
StatsInfo statsState(State &state);
std::string statsReport(State &state);

}

#endif
