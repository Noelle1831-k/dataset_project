#ifndef COLOR_SWAP_COMMON_HPP
#define COLOR_SWAP_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr int COLOR_COUNT = 6;
constexpr int MIN_SIZE = 3;
constexpr int MAX_SIZE = 10;
constexpr int EMPTY_CELL = 0;
constexpr int INT_LIMIT = 1000000;
constexpr int MAX_LINE_TOKENS = 300;
constexpr int MAX_SNAPSHOTS = 2000;

struct Board {
    int width;
    int height;
    std::vector<int> cells;

    Board();
    Board(int w, int h, const std::vector<int>& values);
    Board clone() const;
    int index(int x, int y) const;
    int get(int x, int y) const;
    void put(int x, int y, int value);
    void swapCells(int x1, int y1, int x2, int y2);
};

struct BoardBuild {
    Board board;
    bool ok;
    std::string error;
};

struct Snapshot {
    Board board;
    i64 movesLeft;
    i64 score;
    i64 cleared;
    i64 maxChain;
    bool active;
};

struct Registry {
    Board board;
    bool hasBoard;
    i64 movesLeft;
    i64 moveLimit;
    i64 target;
    i64 score;
    i64 cleared;
    i64 maxChain;
    bool active;
    i64 games;
    i64 attempts;
    i64 valid;
    i64 invalid;
    i64 undos;

    Registry();
    bool hasGame() const;
    void start(const Board& source, i64 moves, i64 targetValue);
    bool updateActive();
    void completeSwap(i64 movesUsed);
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);
    i64 cellCount(int color) const;
    i64 filledCount() const;
};

struct ParsedLine {
    bool blank;
    std::string command;
    std::vector<i64> args;
    std::string error;
};

struct InitInfo {
    i64 width;
    i64 height;
    i64 moves;
    i64 target;
};

struct SwapInfo {
    i64 chain;
    i64 cleared;
    i64 score;
    i64 moves;
};

struct UndoInfo {
    i64 moves;
    i64 score;
    i64 cleared;
};

struct StartResult {
    bool ok;
    std::string error;
    InitInfo info;
};

struct SwapResult {
    bool ok;
    std::string error;
    SwapInfo info;
};

struct UndoResult {
    bool ok;
    std::string error;
    UndoInfo info;
};

struct FilterResult {
    bool ok;
    std::string error;
    int color;
};

struct CellPos {
    int x;
    int y;
    int color;
};

struct ColorRank {
    int color;
    i64 count;
};

struct JournalLog {
    std::deque<Snapshot> entries;

    JournalLog();
    void clear();
    void record(const Snapshot& snapshot);
    bool restore(Registry& registry);
    std::size_t depth() const;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    StartResult start(const std::vector<i64>& args);
    SwapResult swap(i64 x1, i64 y1, i64 x2, i64 y2);
    UndoResult undo();
    FilterResult filterColor(i64 color);

private:
    bool validCoordinates(i64 x1, i64 y1, i64 x2, i64 y2) const;
    Registry& registry_;
    JournalLog& journal_;
};

ParsedLine parseLine(const std::string& line);
int commandArity(const std::string& command);
BoardBuild buildBoard(int width, int height, const std::vector<int>& values);
std::vector<bool> matchMask(const Board& board);
bool hasMatch(const Board& board);
int clearMatches(Board& board);
void applyGravity(Board& board);

std::vector<CellPos> filterPositions(const Board& board, int color);
std::vector<ColorRank> leaderboard(const Board& board, std::size_t limit);
std::vector<i64> columnLoads(const Board& board);

i64 progressBps(i64 cleared, i64 target);
std::string renderInit(const InitInfo& info);
std::string renderSwap(const SwapInfo& info);
std::string renderUndo(const UndoInfo& info);
std::vector<std::string> renderFilter(int color, const std::vector<CellPos>& positions);
std::vector<std::string> renderBoard(const Registry& registry);
std::string renderStats(const Registry& registry, const std::vector<ColorRank>& top);
} // namespace engine

#endif
