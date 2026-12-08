#ifndef SHAPE_TWIST_COMMON_HPP
#define SHAPE_TWIST_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Cell = std::pair<int, int>;
using Pairs = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Bounds, Kind, Duplicate,
    Collision, NoInit, Mask };

struct Shape {
    std::string id;
    char kind = 'S';
    int rot = 0;
    int flip = 0;
    int x = 0;
    int y = 0;
    int n = 0;
    std::vector<Cell> cells;
};

struct Snapshot {
    int rows = 0;
    int cols = 0;
    int turn = 0;
    std::vector<std::vector<int>> mask;
    std::unordered_map<std::string, Shape> shapes;
};

struct Registry {
    std::unordered_map<std::string, Shape> shapes;
    void clear();
    Shape *find(const std::string &id);
    const Shape *find(const std::string &id) const;
    void add(const Shape &shape);
    bool remove(const std::string &id);
    int count() const;
    int usedCells() const;
    bool collides(const std::vector<Cell> &cells, const std::string &ignoreId) const;
    std::vector<Shape> sortedShapes() const;
};

struct Journal {
    std::deque<Snapshot> stack;
    void clear();
    void record(const Snapshot &snapshot);
    int depth() const;
    bool rollback(int steps, Snapshot &chosen, int &applied);
};

struct Engine {
    bool initialized = false;
    int rows = 0;
    int cols = 0;
    int turn = 0;
    std::vector<std::vector<int>> mask;
    Registry registry;
    Journal journal;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
    std::string initialize(int nextRows, int nextCols,
                           const std::vector<std::vector<int>> &nextMask);
    std::string place(const std::string &id, char kind, int rot, int flip,
                      int x, int y);
    std::string twist(const std::string &id, bool hasRot, int rot,
                      bool hasFlip, int flip);
    std::string remove(const std::string &id);
    std::string evaluate() const;
    std::string undo(int steps);
    std::vector<std::string> stateLines() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool decodePairs(const std::vector<std::string> &tokens, Pairs &pairs);
Status parseInt(const std::string &value, int low, int high, int &out);
Status parseId(const std::string &value, std::string &out);

bool isKind(char kind);
Status parseMask(const std::string &text, int rows, int cols,
                 std::vector<std::vector<int>> &grid);
int targetCount(const std::vector<std::vector<int>> &mask);
std::vector<Cell> shapeCells(char kind, int rot, int flip, int x, int y);
bool cellsInBounds(const std::vector<Cell> &cells, int rows, int cols);

std::string cellKey(int x, int y);
std::vector<Shape> sortShapes(std::vector<Shape> shapes);
std::set<std::string> collectCells(const std::vector<Shape> &shapes);
std::vector<std::string> scanSilhouette(const std::vector<std::vector<int>> &mask);
std::vector<Shape> filterByKind(const std::vector<Shape> &shapes, char kind);
std::vector<Shape> rankBySize(std::vector<Shape> shapes, int limit);

std::string evaluateMetrics(const std::vector<std::vector<int>> &mask,
                            const std::vector<Shape> &shapes, int placed);
std::string shapeLine(const Shape &shape);
std::vector<std::string> renderState(int rows, int cols,
                                     const std::vector<std::vector<int>> &mask,
                                     const std::vector<Shape> &shapes, int turn,
                                     int history);
}
#endif
