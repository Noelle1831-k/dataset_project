#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <cerrno>
#include <cctype>

const int MAX_TARGETS = 700;
const int MAX_HISTORY = 128;

class CommandError {
public:
    std::string code;
    explicit CommandError(const std::string &value) : code(value) {}
};

struct Target {
    std::string id;
    std::string zone;
    int difficulty;
    int value;
    int status;
    int attempts;

    Target() : difficulty(0), value(0), status(0), attempts(0) {}
    Target(const std::string &newId, const std::string &newZone, int diff, int reward)
        : id(newId), zone(newZone), difficulty(diff), value(reward), status(0), attempts(0) {}
};

struct GameState {
    std::vector<Target> targets;
    int score;
    int alert;
    int turn;
    int combo;

    GameState() : score(0), alert(0), turn(0), combo(0) {}
};

struct History {
    std::vector<GameState> states;
};

struct CommandResult {
    std::string text;
    bool quit;
};

std::vector<std::string> splitLine(const std::string &line);
bool validName(const std::string &token);
int parseInteger(const std::string &token);
int boundedInteger(const std::string &token, int low, int high, const std::string &code = "RANGE");
void requireCount(const std::vector<std::string> &tokens, std::size_t count);

void storeInit(GameState &state);
int storeFind(const GameState &state, const std::string &id);
Target *storeGet(GameState &state, const std::string &id);
void storeAdd(GameState &state, const std::string &id, const std::string &zone, int difficulty, int value);
void storeRemoveAt(GameState &state, int index);
std::string statusName(const Target &target);

void historyPush(History &history, const GameState &state);
bool historyUndo(History &history, GameState &state);
int historyDepth(const History &history);
void historyClear(History &history);

std::string addTarget(GameState &state, History &history, const std::string &id,
                      const std::string &zone, int difficulty, int value);
std::string updateTarget(GameState &state, History &history, const std::string &id,
                         const std::string &field, const std::string &rawValue);
std::string removeTarget(GameState &state, History &history, const std::string &id);
std::string strikeTarget(GameState &state, History &history, const std::string &id,
                         int power, int stealth);

std::vector<const Target *> selectTargets(const GameState &state, const std::string &zone,
                                          const std::string &status, int minValue);
std::string runQuery(const GameState &state, const std::string &zone,
                     const std::string &status, int minValue);

int targetPriority(const Target &target);
std::vector<const Target *> rankedActive(const GameState &state);
std::string runRank(const GameState &state, int limit);

std::vector<const Target *> activeTargets(const GameState &state);
std::string statsLine(const GameState &state);

#endif
