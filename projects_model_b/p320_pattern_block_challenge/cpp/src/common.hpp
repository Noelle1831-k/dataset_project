#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };

struct LexError {
    std::string code;
    explicit LexError(std::string value) : code(std::move(value)) {}
};

struct Args {
    std::unordered_map<std::string, std::string> values;
    bool has(const std::string& key) const;
    const std::string& at(const std::string& key) const;
};

struct Parsed {
    std::string command;
    Args args;
};

struct Block {
    int id = 0;
    std::string kind;
    int rot = 0;
    int row = 0;
    int col = 0;
    std::string status = "placed";
    int area = 0;
};

struct Snapshot {
    int level = 0;
    int rows = 0;
    int cols = 0;
    std::vector<Block> blocks;
};

class Registry {
public:
    void clear();
    void add(const Block& block);
    bool has(int id) const;
    Block* find(int id);
    const Block* find(int id) const;
    std::vector<Block> all() const;
    std::vector<Block> placed() const;
    int coverage() const;
    int placedCount() const;
    int removedCount() const;
    std::set<std::pair<int, int>> occupied(int ignoreId = -1) const;
    void restore(const std::vector<Block>& blocks);
private:
    std::unordered_map<int, Block> index_;
    std::vector<int> order_;
};

class Journal {
public:
    void clear();
    void push(const Snapshot& snapshot);
    std::optional<Snapshot> pop();
    int depth() const;
private:
    std::vector<Snapshot> stack_;
};

struct Game {
    bool initialized = false;
    int level = 0;
    int rows = 0;
    int cols = 0;
    Registry registry;
    Journal journal;
};

struct ReportQuery {
    std::string kind = "all";
    std::string status = "all";
    std::string sort = "id";
    int limit = 0;
    int hint = 0;
};

struct QueryResult {
    std::vector<Block> rows;
    int hint = 0;
    std::pair<int, int> empty = {-1, -1};
};

std::optional<Parsed> tokenizeLine(const std::string& line);
int decodeInt(const std::string& text);
int needInt(const Args& args, const std::string& key);
int needIntDefault(const Args& args, const std::string& key, int fallback);
std::string needText(const Args& args, const std::string& key);
std::string textOr(const Args& args, const std::string& key, const std::string& fallback);
std::string needEnum(const Args& args, const std::string& key, const std::vector<std::string>& allowed);
std::string enumOr(const Args& args, const std::string& key, const std::vector<std::string>& allowed, const std::string& fallback);
void noArgs(const Args& args);

bool kindExists(const std::string& kind);
int kindArea(const std::string& kind);
int levelRows(int level);
int levelCols(int level);
std::vector<std::pair<int, int>> rotateOffsets(const std::string& kind, int rot);
std::vector<std::pair<int, int>> footprint(const std::string& kind, int rot, int row, int col);
bool isFit(const std::vector<std::pair<int, int>>& cells, int rows, int cols);
std::pair<int, int> firstEmpty(int rows, int cols, const std::set<std::pair<int, int>>& occupied);
Block makeBlock(int id, const std::string& kind, int rot, int row, int col, const std::string& status = "placed");

std::string actionInit(Game& game, const Args& args);
std::string actionPlace(Game& game, const Args& args);
std::string actionMove(Game& game, const Args& args);
std::string actionRemove(Game& game, const Args& args);
std::string undo(Game& game, const Args& args);

Snapshot capture(const Game& game);
void restore(Game& game, const Snapshot& snapshot);
ReportQuery parseReport(const Args& args);
std::vector<Block> filterBlocks(const Game& game, const ReportQuery& query);
std::vector<Block> sortBlocks(std::vector<Block> blocks, const std::string& mode);
QueryResult queryReport(const Game& game, const Args& args);

int scaledMean(const std::vector<Block>& blocks);
int scaledMedian(const std::vector<Block>& blocks);
int countOutliers(const std::vector<Block>& blocks, int meanScaled);
std::vector<std::string> renderReport(const Game& game, const std::vector<Block>& blocks, int hint, std::pair<int, int> empty);
} // namespace engine
