#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Player {
    int pid;
    std::string name;
    long long tokens;
    long long score;
    int rolls;
};

struct RollRecord {
    int pid;
    int d1;
    int d2;
    long long gain;
};

struct Game {
    long long seed;
    std::vector<int> tiers;
    std::vector<Player> players;
    std::vector<RollRecord> rolls;
    std::map<int, int> index;
};

struct History {
    std::vector<Game> frames;
};

struct Stats {
    int count;
    int rolls;
    long long total;
    long long high;
    long long low;
    long long mean;
    long long median;
};

namespace app {
const char *const ERR_UNKNOWN = "ERR UNKNOWN_CMD";
const char *const ERR_ARGS = "ERR ARGS";
const char *const ERR_NUM = "ERR NUM";
const char *const ERR_NOT_FOUND = "ERR NOT_FOUND";
const char *const ERR_NO_INIT = "ERR NO_INIT";
const char *const ERR_EMPTY = "ERR EMPTY";
const char *const ERR_CAP = "ERR CAP";
const char *const ERR_DUP = "ERR DUP";
const char *const ERR_FUNDS = "ERR FUNDS";
const char *const ERR_NOTOWER = "ERR NOTOWER";
constexpr int MAX_TIERS = 8;
constexpr int MAX_PLAYERS = 64;
constexpr int MAX_DEPTH = 256;

std::vector<std::string> tokenize(const std::string &line);
bool isBlank(const std::string &line);
bool parseInt10(const std::string &text, long long &value);
bool requireRange(const std::string &text, long long low, long long high, long long &value);
bool parseName(const std::string &text, std::string &value);
std::string upperCopy(const std::string &text);

bool hasPlayer(const Game &game, int pid);
Player *getPlayer(Game &game, int pid);
Player *addPlayer(Game &game, int pid, const std::string &name);
int addTier(Game &game, int value);
long long tierSum(const Game &game);
bool capacityOk(const Game &game);
int recordRoll(Game &game, const RollRecord &record);
int nextDie(Game &game);
Game snapshot(const Game &game);
void restore(Game &game, const Game &state);

std::string cmdTier(Game &game, History &hist, const std::vector<std::string> &args);
std::string cmdAdd(Game &game, History &hist, const std::vector<std::string> &args);
std::string cmdRoll(Game &game, History &hist, const std::vector<std::string> &args);
std::string cmdStep(Game &game, History &hist, const std::vector<std::string> &args);
long long totalScore(const std::vector<Player> &players);

int pushFrame(History &hist, const Game &game);
bool popFrame(History &hist, Game &out);
void clearFrames(History &hist);
int depth(const History &hist);
std::string undoCommand(History &hist, Game &game);

std::string cmdQuery(const Game &game, const std::vector<std::string> &args);
std::vector<Player> filterByScore(const std::vector<Player> &players, long long minimum);
std::string tierReport(const Game &game);
std::string reportState(const Game &game, const History &hist);

bool better(const Player &a, const Player &b);
std::vector<Player> rankPlayers(const std::vector<Player> &players);
std::vector<Player> topK(const std::vector<Player> &players, int k);
const Player *upsertBest(const Player *best, const Player &candidate);
std::string cmdRank(const Game &game, const std::vector<std::string> &args);

long long meanScore(long long total, int count);
long long medianScore(const std::vector<Player> &players);
void scoreExtremes(const std::vector<Player> &players, long long &high, long long &low);
Stats buildStats(const Game &game);
std::string statsLine(const Game &game);
}  // namespace app

#endif
