#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int MIN_DIM = 2;
const int MAX_ROWS = 20;
const int MAX_COLS = 20;
const int MIN_VALUE = 1;
const int MAX_VALUE = 99;
const int HISTORY_CAP = 256;
const int INF_COST = 1 << 30;
const int SCENARIO_MIN = 1;
const int SCENARIO_MAX = 5;

struct Board {
    int rows = 0;
    int cols = 0;
    int scenario = 0;
    int cost[MAX_ROWS][MAX_COLS] = {};
    int tok[MAX_ROWS][MAX_COLS] = {};
    int vis[MAX_ROWS][MAX_COLS] = {};
    int pr = 0;
    int pc = 0;
    int energy = 0;
    int turn = 0;
    int score = 0;
    int placed = 0;
    int collected = 0;
    int undos = 0;
};

struct Cell {
    int r = 0;
    int c = 0;
    int cost = 0;
};

struct History {
    std::vector<Board> frames;
    void clear();
    int depth() const;
    bool push(const Board &board);
    bool pop(Board &out);
    std::string undo(Board &board);
};

// parser
std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &text, int &out);
bool parseArgs(const std::vector<std::string> &tokens, size_t expected,
               std::vector<int> &out);
std::string verbOf(const std::vector<std::string> &tokens);
bool inBoard(int rows, int cols, int r, int c);
int clampInt(int value, int low, int high);
bool validDimension(int value, int maximum);
bool validValue(int value);

// store
int cellCost(int r, int c, int scenario);
int startEnergy(int scenario);
int cellCount(const Board &board);
void initBoard(Board &board, int scenario, int rows, int cols);
int visitedCount(const Board &board);
int totalCost(const Board &board);
int maxCost(const Board &board);

// mutations
std::string validatePlace(const Board &board, int r, int c, int value);
std::string doPlace(Board &board, History &hist, int r, int c, int value);
std::string validateMove(const Board &board, int dr, int dc);
int collectToken(Board &board, int r, int c);
std::string doMove(Board &board, History &hist, int dr, int dc);
bool missionComplete(const Board &board);

// query
std::string rangeQuery(const Board &board, int r1, int c1, int r2, int c2);
std::string shortestPath(const Board &board, int tr, int tc);

// ranking
bool compareCells(const Cell &left, const Cell &right);
std::vector<Cell> collectRanked(const Board &board);
int clampRank(int k, int total);
std::string rankQuery(const Board &board, int k);

// analytics
int progressPercent(const Board &board);
int averageCost(const Board &board);
std::string statusOf(const Board &board);
std::string statsLine(const Board &board);

#endif
