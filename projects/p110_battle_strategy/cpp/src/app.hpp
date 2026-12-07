#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_UNITS = 128;
const int MAX_SECTORS = 64;
const int ACTIVE = 0;
const int DEFEATED = 1;
const int MAX_HISTORY = 64;

struct Unit {
  int id;
  std::string name;
  int power;
  int sector;
  int cost;
  int status;
};

struct World {
  bool ready;
  int sectors;
  int supplyTotal;
  int supplyLeft;
  std::vector<Unit> units;
};

struct Snapshot {
  bool ready;
  int sectors;
  int supplyTotal;
  int supplyLeft;
  std::vector<Unit> units;
};

/* parser */
std::vector<std::string> tokenize(const std::string &line);
bool parseNumber(const std::string &text, int *out);
bool parsePositive(const std::string &text, int *out);
bool parseNonNegative(const std::string &text, int *out);
bool validName(const std::string &text);

/* store */
void initWorld(World &world);
void resetWorld(World &world, int sectors, int supply);
Unit *findUnit(World &world, int unitId);
Unit *addUnit(World &world, int unitId, const std::string &name, int power, int sector, int cost);
int countStatus(const World &world, int status);
int distinctSectors(const World &world);
const char *statusName(int status);

/* mutations */
std::string deploy(World &world, const std::vector<std::string> &tokens);
std::string moveUnit(World &world, const std::vector<std::string> &tokens);
std::string act(World &world, const std::vector<std::string> &tokens);
std::string resolveCombat(Unit &attacker, Unit &target);

/* history */
Snapshot snapshot(const World &world);
void restore(World &world, const Snapshot &snap);
void pushSnapshot(std::vector<Snapshot> &log, const World &world);
int undo(World &world, std::vector<Snapshot> &log);

/* query */
std::vector<std::string> queryCommand(const World &world, const std::vector<std::string> &tokens);

/* ranking */
std::vector<std::string> rankCommand(const World &world, const std::vector<std::string> &tokens);

/* analytics */
std::vector<std::string> statsCommand(const World &world, const std::vector<std::string> &tokens);

#endif
