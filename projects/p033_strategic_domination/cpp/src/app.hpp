#ifndef APP_HPP
#define APP_HPP
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

inline const int MAX_PROV = 200;
inline const int MAX_HISTORY = 100;
inline const int ATK[3] = {100, 110, 80};
inline const int DEF[3] = {100, 130, 120};
inline const char *TERRAIN_NAMES[3] = {"PLAIN", "HILL", "FOREST"};

struct Province {
    int pid = 0;
    char owner = 'E';
    int terrain = 0;
    int garrison = 0;
    int fort = 0;
    int value = 0;
};

struct GameState {
    int n = 0;
    int gold = 0;
    int manpower = 0;
    int turns = 0;
    std::vector<Province> provinces;
};

struct History {
    std::vector<GameState> frames;
};

bool tokenize(const std::string &line, std::vector<std::string> &tokens);
bool parseUint(const std::string &text, int &value);
void parseCommand(const std::string &line, std::string &command,
                  std::vector<std::string> &args);
bool requireArity(const std::vector<std::string> &args, std::size_t count);
std::string upperCopy(const std::string &text);

Province makeProvince(int pid);
GameState newGame(int n);
bool validId(const GameState &state, int pid);
Province *getProvince(GameState &state, int pid);
int provinceScore(const Province &province);
char ownerName(const std::string &token);
int terrainIndex(const std::string &token);

std::string recruit(GameState &state, History &history, int pid, int units);
std::string attack(GameState &state, History &history, int sourceId,
                   int targetId, int units);
std::string fortify(GameState &state, History &history, int pid, int points);

void clearHistory(History &history);
void recordHistory(History &history, const GameState &state);
bool undoHistory(History &history, GameState &state);

std::string queryId(const GameState &state, int pid);
std::string dispatchQuery(const GameState &state,
                          const std::vector<std::string> &args);

std::string rankCommand(const GameState &state, int k);
std::string statsCommand(const GameState &state);
std::string handleCommand(GameState &state, History &history,
                          const std::string &command,
                          const std::vector<std::string> &args);
int main();

#endif
