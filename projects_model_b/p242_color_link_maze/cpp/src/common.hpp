#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
constexpr int MAX_DIM = 64;
constexpr int MAX_ID = 9999;
constexpr int MAX_TOP = 64;
constexpr int MAX_HISTORY = 256;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Block {
    int id;
    int color;
    int row;
    int col;
};

struct Link {
    int a;
    int b;
    int color;
};

struct Registry {
    int width = 0;
    int height = 0;
    std::vector<Block> blocks;
    std::vector<Link> links;
    void reset(int w, int h);
    const Block *find(int id) const;
    Block *find(int id);
    bool occupied(int row, int col) const;
    bool hasLink(int a, int b) const;
    void addBlock(const Block &block);
    void addLink(const Link &link);
    std::map<int, int> colorCounts() const;
    std::vector<std::vector<int>> components() const;
    std::map<int, int> degrees() const;
};

struct Journal {
    std::vector<Registry> snapshots;
    std::vector<std::string> actions;
    void clear();
    void record(const std::string &action, const Registry &registry);
    bool undo(Registry &registry, std::string &action);
    std::vector<std::string> history() const;
    int size() const;
};

struct OperationEngine {
    Registry &registry;
    Journal &journal;
    OperationEngine(Registry &reg, Journal &jrn) : registry(reg), journal(jrn) {}
    std::vector<std::string> init(const std::vector<std::string> &tokens);
    std::vector<std::string> place(const std::vector<std::string> &tokens);
    std::vector<std::string> link(const std::vector<std::string> &tokens);
    std::vector<std::string> undo();
};

struct EvalData {
    int blocks;
    int links;
    int groups;
    int complete;
    i64 score;
};

struct StatsData {
    int blocks;
    int links;
    int degree_sum;
    int mean_bp;
    int median;
    int maximum;
    int colors;
    int groups;
    int outliers;
};

struct RankRow {
    std::string color;
    int links;
    i64 score;
};

std::vector<std::string> tokenize(const std::string &line);
bool lexInt(const std::string &token, i64 lo, i64 hi, i64 &out);
bool lexPos(const std::string &token, int &out);
bool lexId(const std::string &token, int &out);
std::string commandOf(const std::vector<std::string> &tokens);

std::optional<int> parseColor(const std::string &token);
std::string colorName(int code);
Block makeBlock(int id, int color, int row, int col);
Link makeLink(int first, int second, int color);
bool adjacent(const Block &first, const Block &second);
bool inBounds(int row, int col, int width, int height);
bool blockLess(const Block &left, const Block &right);

std::vector<Block> filterBlocks(const Registry &registry, std::optional<int> color);
std::vector<Link> scanLinks(const Registry &registry);
std::vector<RankRow> leaderboard(const Registry &registry, int limit);

EvalData evaluate(const Registry &registry);
StatsData rollup(const Registry &registry);
std::vector<std::string> renderEval(const EvalData &data);
std::vector<std::string> renderStats(const StatsData &data);
}  // namespace engine
