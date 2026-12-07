#ifndef BATTLEZONE_APP_HPP
#define BATTLEZONE_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

const int MAX_TANKS = 200;
const int MAX_POWERS = 100;
const int MAX_HISTORY = 512;
const int MIN_DIM = 2;
const int MAX_DIM = 80;

struct EngineError {
  std::string code;
  explicit EngineError(const std::string &value) : code(value) {}
};

struct ParsedCommand {
  std::string command;
  std::vector<std::string> args;
};

struct Tank {
  std::string id;
  std::string team;
  std::string type;
  int x;
  int y;
  int hp;
  int maxhp;
  int attack;
  int armor;
  int range;
  int ammo;
  int shield;
  int kills;
  int damage;
};

struct Power {
  std::string id;
  int x;
  int y;
  std::string kind;
};

struct World {
  int w;
  int h;
  bool initialized;
  std::vector<Tank> tanks;
  std::vector<Power> powers;
  int destroyed;
  int teamKills[2];
  int teamDamage[2];
};

struct HistoryEntry {
  World snapshot;
  std::string action;
};

struct History {
  std::vector<HistoryEntry> items;
};

std::string upperCopy(const std::string &text);
bool isIdToken(const std::string &text);
bool isIntToken(const std::string &text);
ParsedCommand splitLine(const std::string &line);
int parseBounded(const std::string &token, int low, int high);
std::string parseTeam(const std::string &token);
std::string parseType(const std::string &token);
std::string parseKind(const std::string &token);
void expectArgs(const std::vector<std::string> &args, std::size_t count);

World newWorld();
void initializeWorld(World &state, int width, int height);
void requireReady(const World &state);
int teamIndex(const std::string &team);
Tank makeTank(const std::string &id, const std::string &team,
              int x, int y, const std::string &type);
void addTank(World &state, const Tank &tank);
Tank *findTank(World &state, const std::string &id);
void removeTank(World &state, const std::string &id);
void addPower(World &state, const Power &power);
Power *findPower(World &state, const std::string &id);
void removePower(World &state, const std::string &id);
Tank *tankAt(World &state, int x, int y, const std::string &ignoreId);
Power *powerAt(World &state, int x, int y);
int teamAlive(const World &state, const std::string &team);
int teamHpTotal(const World &state);

std::string initArena(World &state, const std::vector<std::string> &args);
std::string deploy(World &state, const std::vector<std::string> &args);
std::string drop(World &state, const std::vector<std::string> &args);
std::string resolvePower(Tank &tank, const Power &power);
std::string move(World &state, const std::vector<std::string> &args);
std::string fire(World &state, const std::vector<std::string> &args);

void clearHistory(History &history);
void recordHistory(History &history, const World &snapshot,
                   const std::string &action);
bool replayHistory(History &history, World &state, std::string &action);
std::size_t journalSize(const History &history);

std::string queryTank(World &state, const std::vector<std::string> &args);
std::vector<Tank> selectTanks(const World &state, const std::string &team,
                              const std::string &type);

std::string parseFilter(const std::string &token,
                        const std::vector<std::string> &choices,
                        const std::string &code);
bool compareTanks(const Tank &left, const Tank &right);
std::string rankTanks(World &state, const std::vector<std::string> &args);

std::string pickTopTeam(const World &state);
std::string arenaStats(World &state, const std::vector<std::string> &args);

std::string actionLabel(const std::string &command,
                        const std::vector<std::string> &args);
bool handleLine(World &state, History &history, const std::string &line);

#endif
