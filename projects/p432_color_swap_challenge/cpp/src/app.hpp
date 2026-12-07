#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

struct Snapshot {
    std::vector<int> board;
    int seed;
    int moves;
    int score;
    int cleared;
    int combo;
    int maxCombo;
    int status;
};

struct Game {
    bool active;
    int w;
    int h;
    int colors;
    int seed;
    int movesLeft;
    int target;
    int score;
    int cleared;
    int combo;
    int maxCombo;
    int status;
    std::vector<int> board;
    std::vector<Snapshot> history;
};

struct Candidate {
    int r1;
    int c1;
    int r2;
    int c2;
    int matches;
};

struct SwapResult {
    std::string code;
    int removed;
    int gained;
    int chain;
    int score;
    int moves;
    int status;
    bool ok;
};

std::vector<std::string> tokenizeLine(const std::string &line);
bool parseIntToken(const std::string &token, int &value);
bool parseManyInts(const std::vector<std::string> &args, std::vector<int> &values);
std::string upperText(const std::string &text);

void resetGame(Game &game, int w, int h, int colors, int seed, int moves, int target);
int cellIndex(const Game &game, int r, int c);
bool inBounds(const Game &game, int r, int c);
int getCell(const Game &game, int r, int c);
void putCell(Game &game, int r, int c, int value);
int nextColor(Game &game);
Snapshot snapshotGame(const Game &game);
void restoreGame(Game &game, const Snapshot &snap);
std::vector<int> colorCounts(const Game &game);

void pushSnapshot(Game &game, const Snapshot &snap);
void recordSnapshot(Game &game);
int historyDepth(const Game &game);
bool hasUndo(const Game &game);
std::string undoGame(Game &game);

std::vector<int> markMatches(const std::vector<int> &board, int w, int h);
int countMatches(const std::vector<int> &board, int w, int h);
std::vector<Candidate> availableSwaps(const Game &game);

Candidate bestSwap(const std::vector<Candidate> &candidates);
std::vector<int> rankColors(const std::vector<int> &counts);
int topColor(const std::vector<int> &counts);

void updateStatus(Game &game);
void resolveCascades(Game &game, int &removed, int &gained, int &chain);
std::string attemptSwap(Game &game, int r1, int c1, int r2, int c2, SwapResult &result);
std::string paintCell(Game &game, int r, int c, int color);

std::string statusName(int code);
std::vector<std::string> stateLines(const Game &game);
std::vector<std::string> statsLines(const Game &game);
std::string scanLine(const std::vector<Candidate> &candidates);

#endif
