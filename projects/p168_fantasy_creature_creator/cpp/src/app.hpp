#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Creature {
  string cid;
  string name;
  int quality[4];
  int color;
  int pattern;
  int cost;
  int power;
  int agility;
  int charm;
  int total;
  Creature();
};

struct HistoryEntry {
  string kind;
  string cid;
  int slot;
  int oldQuality;
  int oldCost;
  Creature snapshot;
  HistoryEntry();
};

struct World {
  bool initialized;
  int capacity;
  int budget;
  int totalCost;
  vector<Creature> items;
  vector<HistoryEntry> history;
  World();
  void reset(int cap, int bud);
  Creature *find(const string &cid);
  bool insert(const Creature &creature);
  bool remove(const string &cid, Creature &out);
  size_t count() const;
  int freeBudget() const;
  bool isFull() const;
  vector<Creature *> allCreatures();
  int sumOf(const string &metric);
};

vector<string> tokenize(const string &line);
bool parseUint(const string &tok, long long &out);
bool validId(const string &tok);
bool validName(const string &tok);
bool parsePartChecked(const string &tok, string &name, int &quality, string &code);
int slotIndex(const string &tok);
int colorIndex(const string &tok);
int patternIndex(const string &tok);
int metricIndex(const string &tok);
bool inRange(long long value, long long lo, long long hi);

int tierOf(int total);
void derive(Creature &creature);
void rewriteQuality(Creature &creature, int slot, int quality);
int medianCost(const vector<Creature *> &creatures);
vector<string> cmdStats(World &world);

vector<string> cmdInit(World &world, const vector<string> &toks);
vector<string> cmdAdd(World &world, const vector<string> &toks);
vector<string> cmdUpdate(World &world, const vector<string> &toks);
vector<string> cmdDelete(World &world, const vector<string> &toks);

void pushEntry(World &world, const HistoryEntry &entry);
bool undoOne(World &world);
vector<string> cmdUndo(World &world, const vector<string> &toks);

vector<string> cmdList(World &world, const vector<string> &toks);

int metricValue(const Creature &creature, int metric);
vector<string> cmdTop(World &world, const vector<string> &toks);

#endif
