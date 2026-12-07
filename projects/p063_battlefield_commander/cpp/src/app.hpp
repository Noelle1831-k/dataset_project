#ifndef BATTLEFIELD_APP_HPP
#define BATTLEFIELD_APP_HPP

#include <array>
#include <map>
#include <string>
#include <vector>

const int SECTOR_COUNT = 9;
const int MAX_HISTORY = 128;
extern const std::array<std::string, SECTOR_COUNT> TERRAIN;

struct Unit {
    std::string id;
    std::string kind;
    int attack;
    int defense;
    int troops;
    int sector;
    bool active;
};

struct Snapshot {
    bool initialized;
    long long gold;
    long long supply;
    int morale;
    int turn;
    int battles;
    int wins;
    int losses;
    std::map<std::string, Unit> units;
};

struct GameState {
    bool initialized;
    long long gold;
    long long supply;
    int morale;
    int turn;
    int battles;
    int wins;
    int losses;
    std::map<std::string, Unit> units;
    std::vector<Snapshot> history;
};

std::string fail(const std::string &code);
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long low, long long high, long long &out);
bool parseId(const std::string &token);
bool parseKind(const std::string &token);
bool parseSector(const std::string &token, int &out);

GameState newState();
std::string terrainOf(int sector);
int terrainFactor(int sector, const std::string &kind);
Unit *findUnit(GameState &state, const std::string &unitId);
std::vector<Unit *> activeUnits(GameState &state);
std::vector<Unit *> sectorUnits(GameState &state, int sector);
long long unitPower(const Unit &unit);
long long armyPower(GameState &state, int sector);

void pushSnapshot(GameState &state);
std::string undo(GameState &state, int count);

std::string initGame(GameState &state, const std::vector<std::string> &args);
std::string recruit(GameState &state, const std::vector<std::string> &args);
std::string moveUnit(GameState &state, const std::vector<std::string> &args);
std::string engage(GameState &state, const std::vector<std::string> &args);

std::string unitLine(const Unit &unit);
std::string runQuery(GameState &state, const std::vector<std::string> &args);
std::string runTop(GameState &state, const std::vector<std::string> &args);
std::string runStats(GameState &state, const std::vector<std::string> &args);
std::string dispatch(GameState &state, const std::vector<std::string> &tokens);

#endif
