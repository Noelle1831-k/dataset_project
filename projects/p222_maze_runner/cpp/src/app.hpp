#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_DIM = 60;
const int UNREACHABLE = -1;
const int OPEN = 0;
const int WALL = 1;
const int STAR = 2;
const int EXIT = 3;
const int MAX_HISTORY = 8192;

struct Game {
    bool inited;
    int level;
    int rows;
    int cols;
    int pr;
    int pc;
    int score;
    int ticks;
    int moves;
    int blocked;
    int totTicks;
    int totMoves;
    int totBlocked;
    int totStars;
    int stars;
    bool completed;
    std::vector<int> grid;

    Game();
    int index(int r, int c) const;
    bool inBounds(int r, int c) const;
    int cell(int r, int c) const;
    void put(int r, int c, int kind);
    void resetLevel(int newRows, int newCols);
    int countStars() const;
    void exitPos(int *row, int *col) const;
    std::vector<int> distances() const;
};

struct Entry {
    int pr;
    int pc;
    int score;
    int ticks;
    int moves;
    int blocked;
    bool completed;
    int stars;
    int totTicks;
    int totMoves;
    int totBlocked;
    int totStars;
    int cr;
    int cc;
    int ct;
};

struct History {
    std::vector<Entry> entries;

    History();
    void clear();
    void record(const Game &game, int cr = -1, int cc = -1, int ct = -1);
    bool undo(Game &game, std::string &out);
};

struct StarHit {
    int dist;
    int r;
    int c;
};

typedef std::vector<std::string> Tokens;

Tokens splitLine(const std::string &line);
bool parseIntToken(const std::string &token, int &value);
bool parsePair(const Tokens &tokens, int &a, int &b);
bool parseDir(const std::string &token, int &dr, int &dc);
int parseCellType(const std::string &token);

std::string cmdInit(Game &game, History &history, const Tokens &tokens);
std::string cmdSet(Game &game, const Tokens &tokens);
std::string cmdMove(Game &game, History &history, const Tokens &tokens);
std::string cmdNext(Game &game, History &history, const Tokens &tokens);

std::string cmdState(const Game &game, const Tokens &tokens);
std::string cmdPath(const Game &game, const Tokens &tokens);
std::vector<StarHit> reachableStars(const Game &game);

std::vector<StarHit> rankStars(const Game &game);
std::string formatNearest(const std::vector<StarHit> &items);
std::string cmdNearest(const Game &game, const Tokens &tokens);

int averageTicks(const Game &game);
int starsLeft(const Game &game);
std::string formatStats(const Game &game);
std::string cmdStats(const Game &game, const Tokens &tokens);

#endif
