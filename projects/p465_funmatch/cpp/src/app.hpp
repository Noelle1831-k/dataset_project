#ifndef FUNMATCH_APP_HPP
#define FUNMATCH_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_GAMES = 200;
const int MAX_CARDS = 64;
const int HISTORY_LIMIT = 32;
const int RANK_LIMIT = 100;
const int INT_LIMIT = 1000000;

struct Snapshot {
    std::vector<int> state;
    long long score;
    int moves;
    int matches;
    int streak;
    int best;
    int pending;
    std::string status;
};

struct Game {
    std::string id;
    std::string theme;
    int rows;
    int cols;
    int count;
    std::vector<std::string> cards;
    std::vector<int> state;
    long long score;
    int moves;
    int matches;
    int streak;
    int best;
    int pending;
    std::string status;
    std::vector<Snapshot> history;
};

typedef std::map<std::string, Game> GameStore;

std::string trimLine(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool toInt(const std::string &text, int &value);
bool isId(const std::string &text);
bool expectArity(const std::vector<std::string> &args, int low, int high);
int parseIndex(const std::string &text, int limit);

bool themeExists(const std::string &theme);
bool validateDims(int rows, int cols);
long long seedFor(const std::string &gid, const std::string &theme, int count);
std::vector<std::string> buildDeck(const std::string &theme, int count);
void shuffleDeck(std::vector<std::string> &deck, long long seed);
Game createGame(const std::string &gid, const std::string &theme, int rows, int cols);
Game *findGame(GameStore &store, const std::string &gid);

std::string errLine(const std::string &code);
std::vector<std::string> handleCreate(GameStore &store, const std::vector<std::string> &args);
std::vector<std::string> handleFlip(GameStore &store, const std::vector<std::string> &args);
std::vector<std::string> handleUndo(GameStore &store, const std::vector<std::string> &args);
std::vector<std::string> handleRemove(GameStore &store, const std::vector<std::string> &args);

Snapshot snapshotGame(const Game &game);
void pushHistory(Game &game);
bool restoreHistory(Game &game);

std::vector<std::string> handleList(GameStore &store, const std::vector<std::string> &args);

std::vector<const Game *> collectRanked(const GameStore &store, const std::string &theme);
std::vector<std::string> handleRank(GameStore &store, const std::vector<std::string> &args);

int accuracyBp(int matches, int moves);
int pairsLeft(const Game &game);
std::string statsLine(const Game &game);
int medianScore(const std::vector<const Game *> &games);
std::string totalLine(const GameStore &store);
std::vector<std::string> handleStats(GameStore &store, const std::vector<std::string> &args);

#endif
