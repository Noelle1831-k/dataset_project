#ifndef SHAPE_COMMON_HPP
#define SHAPE_COMMON_HPP

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;
using ShapeMap = std::map<std::string, struct Shape>;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Kind { Rect, Circle, Polygon };

struct Shape {
    std::string ident;
    Kind kind = Kind::Rect;
    i64 x = 0;
    i64 y = 0;
    i64 w = 0;
    i64 h = 0;
    i64 r = 0;
    int sides = 4;
    int scale = 100;
    int rot = 0;
    int skew = 0;
    int distort = 0;
    int transforms = 0;

    i64 nominalArea() const;
    i64 area() const;
    std::string status() const;
    Shape clone() const;
};

struct Command {
    std::string name;
    Args args;
};

const char *kindName(Kind kind);
Status buildShape(const Args &args, Shape &out, std::string &error);
Status parseInteger(const std::string &raw, i64 low, i64 high, i64 &out);
Status parseLine(const std::string &line, Command &out, std::string &error);
Status requireKeys(const Args &args, const std::vector<std::string> &allowed,
                   const std::vector<std::string> &required, std::string &error);

class Registry {
public:
    bool add(const Shape &shape);
    Shape *get(const std::string &ident);
    const Shape *get(const std::string &ident) const;
    bool remove(const std::string &ident);
    std::size_t count() const;
    std::vector<Shape> ordered() const;
    ShapeMap snapshot() const;
    void restore(const ShapeMap &snapshot);
    std::array<std::size_t, 3> typeCounts() const;
private:
    std::map<std::string, Shape> items_;
};

bool registryCanRegister(const Registry &registry, const std::string &ident);

class Journal {
public:
    Journal();
    std::size_t commit(const Registry &registry);
    std::size_t version() const;
    bool canRestore(std::size_t target) const;
    bool restore(Registry &registry, std::size_t target);
private:
    std::vector<ShapeMap> snapshots_;
    std::size_t version_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> registerShape(const Args &args);
    std::vector<std::string> transform(const Args &args);
    std::vector<std::string> removeShape(const Args &args);
    std::vector<std::string> rollback(const Args &args);
private:
    Registry &registry_;
    Journal &journal_;
};

struct Summary {
    i64 count = 0;
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 rect = 0;
    i64 circle = 0;
    i64 polygon = 0;
    i64 alerts = 0;
};

std::vector<Shape> leaderboard(const std::vector<Shape> &shapes, std::size_t count);
std::string filterShapes(const std::vector<Shape> &shapes, const Args &args,
                         std::vector<Shape> &rows);
Summary summarize(const std::vector<Shape> &shapes);
std::string formatReport(const Summary &summary, std::size_t version);
std::string formatShape(const Shape &shape);
std::string formatMatch(const Shape &shape);
std::string formatTop(std::size_t rank, const Shape &shape);

}  // namespace engine

#endif
