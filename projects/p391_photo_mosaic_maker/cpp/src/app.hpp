#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

constexpr int MAX_SIDE = 96;
constexpr int HISTORY_LIMIT = 512;

struct IntResult {
    bool ok;
    int value;
    std::string error;
};

struct Tile {
    std::string id;
    int color;
    int width;
    int height;
    int focus;
};

struct Snapshot {
    std::vector<std::vector<int>> colors;
    std::vector<std::vector<int>> owners;
};

struct Canvas {
    int width;
    int height;
    int style;
    std::vector<std::vector<int>> colors;
    std::vector<std::vector<int>> owners;
    std::vector<Tile> tiles;
    std::map<std::string, int> tileIndex;
    std::vector<Snapshot> history;
    Canvas(int w, int h, int s);
    int cellCount() const;
    bool inBounds(int x, int y) const;
};

struct Engine {
    std::unique_ptr<Canvas> canvas;
    Engine();
    bool hasCanvas() const;
    Canvas &getCanvas();
    Canvas &reset(int width, int height, int style);
};

std::string trimText(const std::string &text);
std::string upperText(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
IntResult parseInteger(const std::string &text, int low, int high);
bool parseIdentifier(const std::string &text);
IntResult parseStyle(const std::string &text);
int parseScaledSpan(int size, int scale);
bool clipInterval(int start, int span, int limit, int &lo, int &hi);

void pushSnapshot(Canvas &canvas);
void restoreSnapshot(Canvas &canvas, const Snapshot &snapshot);
std::vector<std::string> commandUndo(Engine &state, const std::vector<std::string> &args);

int applyStyle(int color, int style);
std::vector<std::string> commandCanvas(Engine &state, const std::vector<std::string> &args);
std::vector<std::string> commandTile(Engine &state, const std::vector<std::string> &args);
std::vector<std::string> commandPlace(Engine &state, const std::vector<std::string> &args);
std::vector<std::string> commandErase(Engine &state, const std::vector<std::string> &args);

int coveredTotal(const Canvas &canvas);
std::map<int, int> colorHistogram(const Canvas &canvas);
std::map<int, int> tileAreas(const Canvas &canvas);
int usedTileCount(const Canvas &canvas);

struct RankRow {
    std::string id;
    int area;
    int focus;
    int share;
};

std::vector<RankRow> buildRanking(const Canvas &canvas, int limit);
std::vector<std::string> commandRank(Engine &state, const std::vector<std::string> &args);

struct Stats {
    int cells;
    int covered;
    int coverageBp;
    int tiles;
    int meanColor;
    int medianColor;
    int dominantColor;
    int style;
};

Stats summarize(const Canvas &canvas);
std::vector<std::string> commandStats(Engine &state, const std::vector<std::string> &args);

std::vector<std::string> dispatch(Engine &state, const std::string &line);
void run(std::istream &input);

#endif
