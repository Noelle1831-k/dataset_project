#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int COLOR_COUNT = 5;
const int MAX_CASCADES = 64;

struct CascadeRecord {
    int move;
    int combo;
    int cleared;
    int gain;
};

struct Snapshot {
    std::vector<std::vector<int>> board;
    int score;
    int moves;
    int totalCleared;
    int maxCombo;
    std::string status;
    int validSwaps;
    int invalidSwaps;
    std::vector<int> colorCounts;
    int fillId;
    std::size_t cascadeLen;
};

struct Game {
    int rows;
    int cols;
    int moves;
    int level;
    int seed;
    int target;
    std::vector<std::vector<int>> board;
    int score;
    int totalCleared;
    int maxCombo;
    std::string status;
    int validSwaps;
    int invalidSwaps;
    std::vector<int> colorCounts;
    int fillId;
    std::vector<Snapshot> snapshots;
    std::vector<CascadeRecord> cascades;
};

struct SwapData {
    int gain;
    int score;
    int moves;
    int combo;
    int cleared;
};

struct SwapResult {
    std::string code;
    SwapData data;
    bool ok;
};

struct ResolveResult {
    int gain;
    int removed;
    int combo;
};

struct DispatchResult {
    std::string text;
    bool stop;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInts(const std::vector<std::string> &tokens, int count,
    std::vector<int> &out);
std::string tokenError(const std::vector<std::string> &tokens, int count);
bool validInit(int rows, int cols, int moves, int level, int seed);
bool validRank(int k);

Game createGame(int rows, int cols, int moves, int level, int seed);
bool inBounds(const Game &game, int r, int c);
int getCell(const Game &game, int r, int c);
void setCell(Game &game, int r, int c, int color);
bool isActive(const Game &game);
std::string statusText(const Game &game);

Snapshot makeSnapshot(const Game &game);
void pushSnapshot(Game &game);
void discardLast(Game &game);
void restoreSnapshot(Game &game, const Snapshot &snap);
bool undo(Game &game);
void recordCascade(Game &game, int moveNo, int combo, int cleared, int gain);

bool adjacent(int r1, int c1, int r2, int c2);
int detectMatches(const Game &game, std::vector<std::vector<bool>> &marks);
int removeMarked(Game &game, const std::vector<std::vector<bool>> &marks,
    int count);
void collapseAndFill(Game &game);
ResolveResult resolve(Game &game, int moveNo);
SwapResult applySwap(Game &game, int r1, int c1, int r2, int c2);

std::string boundsError(const Game &game, int r, int c);
std::string cellQuery(const Game &game, int r, int c);
std::string stateQuery(const Game &game);

std::vector<CascadeRecord> topRecords(const Game &game, int limit);
std::string formatRank(const std::vector<CascadeRecord> &records);
std::string rankQuery(const Game &game, int limit);

int averageScore(const Game &game);
std::string colorSummary(const Game &game);
std::string statsText(const Game &game);

DispatchResult dispatch(Game &game, bool &hasGame,
    const std::vector<std::string> &tokens);
