#pragma once

#include <string>
#include <vector>

struct Player {
    int pid;
    int pos;
    int energy;
    int score;
    int laps;
    int moves;
    Player();
    Player clone() const;
};

struct GameState {
    bool initialized;
    int target;
    std::vector<Player> players;
    GameState();
    void reset(int player_count, int new_target);
    Player *find(int pid);
    const Player *find(int pid) const;
    void remove(int pid);
    int count() const;
    std::vector<Player> playerList() const;
};

struct MovePlan {
    int from;
    int to;
    int gain;
    int lap;
    int energy;
    int score;
    int steps;
    int invest;
};

struct MutationResult {
    bool ok;
    std::string error;
    MovePlan plan;
    int pid;
    MutationResult();
};

struct Snapshot {
    std::string action;
    bool initialized;
    int target;
    std::vector<Player> players;
};

struct StrategyTip {
    int steps;
    int invest;
    int score;
    int energy;
    std::string code;
};

struct Stats {
    int count;
    int target;
    int leader;
    int best;
    int sum;
    int avg;
    int median;
    int energy;
    int completed;
};

namespace parser {
struct ParsedLine {
    std::string command;
    std::vector<std::string> args;
};

ParsedLine parseCommand(const std::string &line);
bool parseInteger(const std::string &token, int low, int high, int &value);
bool parsePair(const std::vector<std::string> &args, int low_a, int high_a,
               int low_b, int high_b, int &first, int &second);
bool parseSingle(const std::vector<std::string> &args, int low, int high,
                 int &value);
bool hasNoArgs(const std::vector<std::string> &args);
}  // namespace parser

namespace store {
constexpr int BOARD_SIZE = 24;
int boardScore(int index);
int boardEnergy(int index);
}  // namespace store

namespace mutations {
void initGame(GameState &state, int player_count, int target);
bool simulateMove(const Player &player, int steps, int invest, MovePlan &plan);
MutationResult applyMove(GameState &state, int pid, int steps, int invest);
MutationResult dropPlayer(GameState &state, int pid);
}  // namespace mutations

namespace history {
Snapshot capture(const GameState &state, const std::string &action);
void push(std::vector<Snapshot> &snapshots, const Snapshot &snapshot);
void restore(GameState &state, const Snapshot &snapshot);
bool undo(std::vector<Snapshot> &snapshots, GameState &state, std::string &action);
void clear(std::vector<Snapshot> &snapshots);
}  // namespace history

namespace query {
std::vector<Player> allRanked(const GameState &state);
std::vector<Player> scoreAtLeast(const GameState &state, int minimum);
std::vector<Player> topRanked(const GameState &state, int amount);
std::string formatRow(const Player &player);
}  // namespace query

namespace ranking {
std::vector<Player> sortPlayers(std::vector<Player> players);
bool comparePlans(const MovePlan &left, const MovePlan &right, int target);
bool chooseStrategy(const GameState &state, int pid, StrategyTip &tip);
}  // namespace ranking

namespace analytics {
int integerAverage(int total, int count);
Stats computeStats(const GameState &state);
std::string formatStats(const Stats &stats);
}  // namespace analytics
