#ifndef TACTICAL_APP_HPP
#define TACTICAL_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

struct Unit {
  std::string uid;
  int side;
  int kind;
  int x;
  int y;
  int hp;
  int atk;
  int mov;
  int active;
  Unit();
  Unit(const std::string &id, int sd, int kd, int ux, int uy,
       int h, int a, int m);
  int score() const;
};

struct Battlefield {
  int width;
  int height;
  int capacity;
  std::vector<Unit> units;
  int tick;
  int kills;
  bool initialized;
  Battlefield();
  void reset(int w, int h, int cap, bool init);
  int size() const;
  Unit *get(const std::string &uid);
  bool exists(const std::string &uid) const;
  void add(const Unit &unit);
  bool remove(const std::string &uid);
  void restore(const Unit &snap);
  Unit *occupants(int x, int y);
  std::vector<Unit> live() const;
};

struct Record {
  int tag;
  std::string uid;
  Unit snap;
  int px;
  int py;
  int pactive;
  bool killed;
  int attackerActive;
  Record();
};

struct History {
  std::vector<Record> records;
  void clear();
  void push(const Record &record);
  bool empty() const;
  int depth() const;
};

struct MutResult {
  std::string line;
  bool hasRecord;
  Record record;
  MutResult();
};

struct Aggregate {
  int alive;
  int allies;
  int enemies;
  int hpTotal;
  int hpAvg;
  int atkTotal;
  int atkAvg;
  int kills;
  int tick;
};

std::vector<std::string> tokenize(const std::string &line);
bool isInt(const std::string &tok);
bool parseUInt(const std::string &tok, long long &out);
int parseSide(const std::string &tok);
int parseKind(const std::string &tok);
bool validId(const std::string &tok);
bool inBounds(long long value, long long lo, long long hi);
int chebyshev(int x0, int y0, int x1, int y1);
bool checkArity(const std::vector<std::string> &tokens, std::size_t expected);

int terrainBonus(int x, int y);
MutResult recruit(Battlefield &bf, const std::vector<std::string> &args);
MutResult moveUnit(Battlefield &bf, const std::vector<std::string> &args);
MutResult act(Battlefield &bf, const std::vector<std::string> &args);

bool replay(Battlefield &bf, const Record &record);
std::string undo(Battlefield &bf, History &history);

bool matches(const Unit &unit, int side, int kind, const int *box);
std::vector<std::string> rangeScan(Battlefield &bf,
                                   const std::vector<std::string> &args);
int countSide(const Battlefield &bf, int side);

int scoreOf(const Unit &unit);
bool compareUnits(const Unit &a, const Unit &b);
std::vector<Unit> sortUnits(const std::vector<Unit> &units);
std::vector<std::string> rankUnits(Battlefield &bf,
                              const std::vector<std::string> &args);

Aggregate aggregate(const Battlefield &bf);
std::vector<int> kindHistogram(const Battlefield &bf);
std::vector<std::string> stats(const Battlefield &bf);

std::vector<std::string> cmdInit(Battlefield &bf, History &hist,
                                 const std::vector<std::string> &args);
std::vector<std::string> dispatch(Battlefield &bf, History &hist,
                                  const std::vector<std::string> &tokens);
int run();

#endif
