#pragma once
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Duplicate, Full, Empty };

struct Shape {
    i64 id = 0;
    std::string kind;
    i64 width = 0;
    i64 height = 0;
    i64 fill = 0;
};

i64 areaOf(const Shape& shape);
Shape cloneShape(const Shape& shape);
std::string shapeLine(const Shape& shape);
bool validateId(i64 value);
bool validateKind(const std::string& kind);
bool validateField(const std::string& field);
bool validateValue(const std::string& field, i64 value);
bool buildShape(i64 id, const std::string& kind, i64 width, i64 height,
                i64 fill, Shape& out);

struct Decoded {
    bool ok = true;
    std::string name;
    std::vector<std::string> args;
};
std::vector<std::string> tokenize(const std::string& line);
bool parseIntStrict(const std::string& token, i64& value);
Decoded decodeLine(const std::string& line);

struct Registry {
    std::unordered_map<i64, Shape> items;
    bool add(const Shape& shape);
    Shape* find(i64 id);
    const Shape* find(i64 id) const;
    bool remove(i64 id);
    std::vector<Shape> allShapes() const;
    std::unordered_map<i64, Shape> snapshot() const;
    void restore(const std::unordered_map<i64, Shape>& state);
    std::vector<i64> counters() const;
};

struct Journal {
    std::deque<std::unordered_map<i64, Shape>> snapshots;
    void record(const Registry& repo);
    void discardLast();
    std::size_t depth() const;
    bool undo(Registry& repo, int steps);
};

struct OperationEngine {
    Registry repo;
    Journal journal;
    Status define(i64 id, const std::string& kind, i64 width, i64 height, i64 fill);
    Status update(i64 id, const std::string& field, i64 value);
    Status remove(i64 id);
    Status rollback(int steps);
};

struct FilterResult {
    i64 total = 0;
    std::vector<std::string> lines;
};
FilterResult filterByKind(const Registry& repo, const std::string& kind, int limit);

struct LeaderboardResult {
    int selected = 0;
    std::vector<std::string> lines;
};
LeaderboardResult selectLeaderboard(const Registry& repo, int count);

struct Metrics {
    i64 count = 0;
    i64 totalArea = 0;
    i64 meanArea = 0;
    i64 medianArea = 0;
    i64 maxArea = 0;
    i64 minArea = 0;
    i64 totalFill = 0;
};
Metrics evaluateMetrics(const Registry& repo);
std::string renderReport(const Registry& repo);
}  // namespace engine
