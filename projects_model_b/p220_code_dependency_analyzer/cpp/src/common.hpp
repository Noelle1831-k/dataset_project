#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <functional>
#include <iostream>
#include <istream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 MAX_LOC = 1000000;
constexpr i64 MAX_MODULES = 2000;
constexpr i64 MAX_EDGES = 20000;
constexpr i64 MAX_K = 10000;
constexpr i64 MAX_STEPS = 100000;

struct TokenError : public std::exception {
    std::string code;
    explicit TokenError(const std::string& value) : code(value) {}
    const char* what() const noexcept override { return code.c_str(); }
};

struct Result {
    bool ok;
    std::vector<std::string> lines;
};

struct Node {
    std::string name;
    i64 loc = 0;
    std::set<std::string> out;
    std::set<std::string> in;
};

using EdgePair = std::pair<std::string, std::string>;

struct Snapshot {
    std::string label;
    std::map<std::string, i64> nodes;
    std::vector<EdgePair> edges;
};

// lexer.cpp
std::vector<std::string> splitLine(const std::string& raw);
std::string decodeModule(const std::vector<std::string>& tokens, size_t index);
i64 decodeCount(const std::vector<std::string>& tokens, size_t index, i64 lo, i64 hi);
i64 decodeSigned(const std::vector<std::string>& tokens, size_t index, i64 lo, i64 hi);
i64 decodeOptionalCount(const std::vector<std::string>& tokens, size_t index,
                        i64 fallback, i64 lo, i64 hi);
void expectArity(const std::vector<std::string>& tokens, size_t exact);
void expectRangeArity(const std::vector<std::string>& tokens, size_t lo, size_t hi);
std::string canonicalCommand(const std::string& token);
std::vector<std::string> splitCsv(const std::string& text);

// domain.cpp
Node makeNode(const std::string& name, i64 loc);
bool makeEdge(const std::string& src, const std::string& dst);
bool isValidTransition(i64 before, i64 after);
i64 densityBp(i64 nodes, i64 edges);
std::string formatPair(const std::string& src, const std::string& dst);

// metrics.cpp (protocol rendering)
std::string renderOk(const std::vector<std::string>& parts);
std::string renderErr(const std::vector<std::string>& parts);
std::string renderHead(const std::string& head);

class Registry {
public:
    std::map<std::string, Node> nodes;
    std::set<EdgePair> edges;

    i64 nodeCount() const;
    i64 edgeCount() const;
    bool has(const std::string& name) const;
    Node* get(const std::string& name);
    const Node* get(const std::string& name) const;
    bool isEmpty() const;
    Node* addNode(const std::string& name, i64 loc);
    i64 dropNode(const std::string& name);
    bool addEdge(const std::string& src, const std::string& dst);
    bool dropEdge(const std::string& src, const std::string& dst);
    bool hasEdge(const std::string& src, const std::string& dst) const;
    std::vector<std::string> successors(const std::string& name) const;
    std::vector<std::string> predecessors(const std::string& name) const;
    std::vector<std::string> roots() const;
    std::vector<std::string> leaves() const;
    std::vector<std::string> sortedNames() const;
    void reset();
};

class OperationEngine {
public:
    explicit OperationEngine(Registry& registry);
    Result registerNode(const std::string& name, i64 loc);
    Result depend(const std::string& src, const std::string& dst);
    Result undepend(const std::string& src, const std::string& dst);
    Result removeNode(const std::string& name);
    Result analyze();
    bool reachable(const std::string& start, const std::string& goal) const;
    i64 rejectedEdges() const;
    i64 acceptedEdges() const;
    i64 cycleAttempts() const;

private:
    Registry& reg;
    i64 rejected = 0;
    i64 accepted = 0;
    i64 cycles = 0;
};

class JournalLog {
public:
    std::vector<Snapshot> frames;
    size_t limit;
    i64 applied;

    JournalLog();
    Snapshot capture(const Registry& registry, const std::string& label) const;
    void push(const Snapshot& snap);
    void restore(Registry& registry, const Snapshot& snap) const;
    i64 rollback(Registry& registry, i64 steps);
    size_t depth() const;
    std::string lastLabel() const;
    void clear();
};

// search.cpp
std::vector<const Node*> rankNodes(const Registry& registry, i64 k);
std::vector<std::string> impactSet(const Registry& registry, const std::string& name);
std::vector<std::string> scanByLoc(const Registry& registry, i64 lo, i64 hi);
std::vector<std::string> filterDegree(const Registry& registry, i64 minDegree);
Result leaderboardLines(const Registry& registry, i64 k);
Result impactLines(const Registry& registry, const std::string& name);

// metrics.cpp (statistics)
std::vector<i64> collectLoc(const Registry& registry);
i64 meanScaled(i64 total, i64 count);
i64 medianLoc(std::vector<i64> values);
i64 percentileLoc(std::vector<i64> values, i64 pct);
i64 outlierCount(const std::vector<i64>& values, i64 floorMean);
Result metricsLines(const Registry& registry);

}  // namespace engine
