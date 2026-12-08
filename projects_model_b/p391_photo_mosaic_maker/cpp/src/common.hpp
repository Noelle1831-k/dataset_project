#ifndef P391_PHOTO_MOSAIC_COMMON_HPP
#define P391_PHOTO_MOSAIC_COMMON_HPP

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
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

enum class Status { Ok = 0, BadArg, NotFound, Empty, Exists, NoStock, NoCell };

constexpr int kModeLuma = 0;
constexpr int kModeRgb = 1;
constexpr int kModeMix = 2;
constexpr int kMaxSide = 64;
constexpr int kMaxCells = 4096;
constexpr i64 kMaxStock = 900000;
constexpr int kMaxDelta = 765;
constexpr int kMaxTop = 50;
constexpr i64 kMaxRollback = 1000;

struct Tile {
    std::string tid;
    int r = 0;
    int g = 0;
    int b = 0;
    i64 stock = 0;

    std::array<int, 3> rgb() const;
};

struct Mosaic {
    std::string mid;
    int cols = 0;
    int rows = 0;
    int mode = 0;
    std::vector<std::string> cells;

    int count() const;
};

struct GridSpec {
    int cols = 0;
    int rows = 0;
};

struct TileSpec {
    int r = 0;
    int g = 0;
    int b = 0;
    i64 stock = 0;
};

struct WindowSpec {
    bool ok = false;
    std::string error;
    std::array<int, 6> bounds{{0, 0, 0, 0, 0, 0}};
    int top = 5;
};

std::string modeName(int mode);

std::vector<std::string> tokenize(const std::string& line);
bool isIdent(const std::string& token);
bool decodeUint(const std::string& token, i64& out);
bool decodeBounded(const std::string& token, i64 low, i64 high, i64& out);
bool decodeColour(const std::string& token, int& out);
bool decodeMode(const std::string& token, int& out);
bool decodeTileArgs(const std::vector<std::string>& args, TileSpec& out);
bool decodeGridArgs(const std::vector<std::string>& args, GridSpec& out);
WindowSpec decodeWindow(const std::vector<std::string>& args);
bool decodeRollback(const std::vector<std::string>& args, i64& out);

std::array<int, 3> cellTarget(int cols, int rows, int index);
int lumaValue(const std::array<int, 3>& rgb);
int deltaRgb(const std::array<int, 3>& target,
             const std::array<int, 3>& colour);
int channelFit(const std::array<int, 3>& target,
               const std::array<int, 3>& colour);
int lumaFit(const std::array<int, 3>& target,
            const std::array<int, 3>& colour);
int fitBp(int mode, const std::array<int, 3>& target,
          const std::array<int, 3>& colour);
bool validGrid(int cols, int rows);

class Registry {
public:
    Tile& putTile(const std::string& tid, int r, int g, int b, i64 stock);
    Tile* tile(const std::string& tid);
    const Tile* tile(const std::string& tid) const;
    Mosaic* mosaic(const std::string& mid);
    const Mosaic* mosaic(const std::string& mid) const;
    Mosaic& addMosaic(const std::string& mid, int cols, int rows, int mode);
    std::vector<std::string> tileIds() const;
    i64 totalTiles() const;
    i64 totalStock() const;
    int filledCount(const Mosaic& target) const;

private:
    std::unordered_map<std::string, Tile> tiles_;
    std::unordered_map<std::string, Mosaic> mosaics_;
};

struct JournalEntry {
    int cell = 0;
    std::string prev;
    std::string next;
};

class JournalLog {
public:
    void record(const std::string& mid, int cell, const std::string& prev,
                const std::string& next);
    std::size_t depth(const std::string& mid) const;
    bool erase(const std::string& mid);
    int rollback(Registry& registry, const std::string& mid, i64 limit);
    std::vector<JournalEntry> history(const std::string& mid) const;

private:
    std::unordered_map<std::string, std::deque<JournalEntry>> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);

    std::vector<std::string> registerTile(
        const std::vector<std::string>& tokens) const;
    std::vector<std::string> createMosaic(
        const std::vector<std::string>& tokens);
    std::vector<std::string> placeTile(
        const std::vector<std::string>& tokens);
    std::vector<std::string> clearCell(
        const std::vector<std::string>& tokens);
    std::vector<std::string> rollback(
        const std::vector<std::string>& tokens);

private:
    Status resolveMosaic(const std::string& mid, Mosaic*& out) const;

    Registry& registry_;
    JournalLog& journal_;
};

struct Hit {
    int dist = 0;
    std::string tid;
    i64 stock = 0;
};

std::vector<Hit> filterTiles(const Registry& registry,
                             const std::array<int, 6>& bounds, int top);

struct Report {
    std::string mid;
    i64 cells = 0;
    i64 filled = 0;
    i64 coverage = 0;
    int mode = 0;
    i64 mean = 0;
    i64 p50 = 0;
    i64 p90 = 0;
    i64 score = 0;
};

Report computeReport(const Registry& registry, const Mosaic& mosaic);
std::string formatReport(const Report& report);
std::vector<std::string> formatFilter(const std::vector<Hit>& hits,
                                      i64 totalTiles);

std::vector<std::string> filterCommand(const std::vector<std::string>& tokens,
                                       const Registry& registry);
std::vector<std::string> reportCommand(const std::vector<std::string>& tokens,
                                       const Registry& registry);
int runCli();

}  // namespace engine

#endif
