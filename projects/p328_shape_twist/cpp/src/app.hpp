#ifndef SHAPE_TWIST_APP_HPP
#define SHAPE_TWIST_APP_HPP

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace app {

struct Piece {
    std::string id;
    std::string kind;
    int rot;
    int flip;
    std::vector<std::pair<int, int>> cells;
    bool placed;
};

struct Record {
    std::string id;
    std::vector<std::pair<int, int>> cells;
};

struct Engine {
    int w;
    int h;
    std::string mask;
    std::vector<std::vector<bool>> target;
    std::vector<std::vector<bool>> occupied;
    std::vector<Piece> pieces;
    std::vector<Record> history;
};

struct RectStats {
    int targets;
    int covered;
    int gaps;
    int free;
    int covBp;
};

struct RankRow {
    std::string id;
    std::string kind;
    int fits;
    int bestX;
    int bestY;
};

struct RankResult {
    std::vector<RankRow> rows;
    int candidates;
};

struct Stats {
    int pieces;
    int placed;
    int remaining;
    int target;
    int covered;
    int coverage;
    int history;
    int sCount;
    int tCount;
    int cCount;
    int meanCells;
};

std::string toUpper(const std::string &text);
std::vector<std::string> splitTokens(const std::string &line);
bool parseIntStrict(const std::string &token, long long *out);
bool parseBounded(const std::string &token, int low, int high, int *out);
bool validId(const std::string &token);
bool parseKind(const std::string &token, std::string *out);
bool parseMask(const std::string &token, std::string *out);
bool parseRect(const std::vector<std::string> &tokens, size_t start,
               int width, int height, int box[4]);

std::vector<std::pair<int, int>> orientCells(const std::string &kind,
                                             int rot, int flip);
std::vector<std::vector<bool>> buildMask(int width, int height,
                                         const std::string &mask);
Engine createEngine(int width, int height, const std::string &mask);
bool inBounds(const Engine &engine, int x, int y);
bool isTarget(const Engine &engine, int x, int y);
bool isFree(const Engine &engine, int x, int y);
int targetCount(const Engine &engine);
int coveredCount(const Engine &engine);
Piece *findPiece(Engine &engine, const std::string &id);

std::string registerPiece(Engine &engine, const std::string &id,
                          const std::string &kind, int rot, int flip);
std::string placementError(const Engine &engine,
                           const std::vector<std::pair<int, int>> &cells,
                           int anchorX, int anchorY);
bool placePiece(Engine &engine, const std::string &id,
                int anchorX, int anchorY, std::string &error);

void recordPlace(Engine &engine, const std::string &id,
                 const std::vector<std::pair<int, int>> &cells);
int historyDepth(const Engine &engine);
bool undoSteps(Engine &engine, int steps, int *left);

RectStats scanRect(const Engine &engine, int x1, int y1, int x2, int y2);
int countFits(const Engine &engine,
              const std::vector<std::pair<int, int>> &cells,
              int *bestX, int *bestY);
RankResult rankCandidates(const Engine &engine, int limit);

Stats computeStats(const Engine &engine);
std::string formatStats(const Stats &stats);

}  // namespace app

#endif
