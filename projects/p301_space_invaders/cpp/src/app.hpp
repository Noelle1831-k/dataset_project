#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ENTITIES = 500;
const int MAX_PROJECTILES = 200;
const int MAX_UNDO_DEPTH = 64;

struct Entity {
  std::string eid;
  std::string kind;
  int x;
  int y;
  int hp;
  int score;
  int active;
};

struct Shot {
  int pid;
  std::string owner;
  int x;
  int y;
  int dy;
  int power;
};

struct World {
  int inited;
  int width;
  int height;
  long long tick;
  std::vector<Entity> entities;
  std::vector<Shot> shots;
  long long score;
  long long kills;
  long long losses;
  int nextPid;
};

struct Snapshot {
  int width;
  int height;
  long long tick;
  long long score;
  long long kills;
  long long losses;
  int nextPid;
  std::vector<Entity> entities;
  std::vector<Shot> shots;
};

struct History {
  std::vector<Snapshot> stack;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool isInt(const std::string &tok);
long long parseIntTok(const std::string &tok);
bool parseIntArg(const std::vector<std::string> &tokens, int idx, long long lo, long long hi, long long &out);
bool validId(const std::string &tok);
bool validKind(const std::string &tok);

// store.cpp
void worldReset(World &w, int width, int height);
Entity *worldFind(World &w, const std::string &eid);
Shot *worldFindShot(World &w, int pid);
int activeCount(World &w);
int kindCount(World &w, const std::string &kind);
int clampX(World &w, int val);
int clampY(World &w, int val);

// mutations.cpp
std::string addEntity(World &w, const std::vector<std::string> &tokens);
std::string moveEntity(World &w, const std::vector<std::string> &tokens);
std::string shoot(World &w, const std::vector<std::string> &tokens);
Entity *pickTarget(World &w, const Shot &shot);
void resolveStep(World &w);
std::string step(World &w, const std::vector<std::string> &tokens);

// history.cpp
void historyPush(History &h, World &w);
int historyDepth(History &h);
void historyClear(History &h);
void historyRestore(World &w, const Snapshot &snap);
std::string undoCommand(World &w, History &h, long long n);

// query.cpp
std::vector<std::string> queryEntity(World &w, const std::vector<std::string> &tokens);
std::vector<Entity *> sortIds(std::vector<Entity *> rows);
std::vector<std::string> queryKind(World &w, const std::vector<std::string> &tokens);
bool inBox(const Entity &ent, int x0, int y0, int x1, int y1);
std::vector<std::string> queryRange(World &w, const std::vector<std::string> &tokens);
std::vector<std::string> dispatchQuery(World &w, const std::vector<std::string> &tokens);

// ranking.cpp
bool better(const Entity &a, const Entity &b);
std::vector<Entity *> selectionSort(std::vector<Entity *> rows);
std::vector<std::string> rankCommand(World &w, const std::vector<std::string> &tokens);
Entity *topOne(World &w);

// analytics.cpp
long long meanHp(World &w);
Entity *bestScore(World &w);
std::vector<std::string> statsReport(World &w, History &h);
std::vector<std::string> stateReport(World &w, History &h);
long long capacity(World &w);

// main.cpp
std::vector<std::string> dispatch(World &w, History &h, const std::vector<std::string> &tokens);
