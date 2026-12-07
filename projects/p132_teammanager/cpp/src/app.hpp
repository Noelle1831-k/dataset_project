#ifndef TEAMMANAGER_APP_HPP
#define TEAMMANAGER_APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_PLAYERS = 30;
const int MAX_DEPTH = 100;

struct Player {
    std::string id;
    std::string role;
    int skill;
    int fatigue;
    int salary;
};

struct Snapshot {
    int budget;
    int rosterLimit;
    int tick;
    int points;
    int wins;
    int draws;
    int losses;
    int matches;
    std::vector<Player> players;
};

struct TeamState {
    int budget;
    int rosterLimit;
    int tick;
    int points;
    int wins;
    int draws;
    int losses;
    int matches;
    std::vector<Player> players;
    std::vector<Snapshot> undoStack;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string& line);
bool parseArg(const std::string& text, int low, int high, int& out);
bool parseRole(const std::string& text, std::string& out);
bool validId(const std::string& text);
bool arity(const std::vector<std::string>& tokens, std::size_t count);

/* store.cpp */
void newState(TeamState& state, int budget, int rosterLimit);
Player* findPlayer(TeamState& state, const std::string& pid);
const Player* findPlayer(const TeamState& state, const std::string& pid);
Player makePlayer(const std::string& pid, const std::string& role, int skill, int salary);
int roleWeight(const std::string& role);
int playerPower(const Player& player);
int teamPower(const TeamState& state);
int roleCount(const TeamState& state, const std::string& role);
Snapshot cloneState(const TeamState& state);

/* history.cpp */
void historyReset(TeamState& state);
void historyPush(TeamState& state);
bool historyPop(TeamState& state, Snapshot& out);
int historyRestore(TeamState& state, const Snapshot& snap);
int historyDepth(const TeamState& state);

/* mutations.cpp */
std::vector<std::string> cmdInit(TeamState& state, const std::vector<std::string>& tokens);
std::vector<std::string> cmdSign(TeamState& state, const std::vector<std::string>& tokens);
std::vector<std::string> cmdTrain(TeamState& state, const std::vector<std::string>& tokens);
std::vector<std::string> cmdRelease(TeamState& state, const std::vector<std::string>& tokens);
std::vector<std::string> cmdMatch(TeamState& state, const std::vector<std::string>& tokens);
std::vector<std::string> cmdUndo(TeamState& state, const std::vector<std::string>& tokens);

/* query.cpp */
std::string renderPlayer(const Player& player);
std::vector<std::string> listing(const std::vector<Player>& players);
std::vector<std::string> cmdQuery(TeamState& state, const std::vector<std::string>& tokens);
std::vector<std::string> cmdState(TeamState& state, const std::vector<std::string>& tokens);

/* ranking.cpp */
bool better(const Player& left, const Player& right);
std::vector<Player> selectTop(std::vector<Player> pool, int limit);
std::vector<std::string> rankingView(const TeamState& state, int limit);

/* analytics.cpp */
std::vector<std::string> cmdStats(TeamState& state, const std::vector<std::string>& tokens);

#endif
