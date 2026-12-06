#ifndef FITBUDDY_APP_HPP
#define FITBUDDY_APP_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace fb {

struct Exercise {
  std::string exid;
  std::string name;
  std::string muscle;
  int equip;
  int intensity;
  int minutes;
  int sets;
  int cal;
};

struct Log {
  int day;
  std::string exid;
  int minutes;
  int kcal;
};

struct HistRecord {
  int kind;
  std::string exid;
  std::string name;
  std::string muscle;
  std::string goal;
  int equip;
  int intensity;
  int minutes;
  int sets;
  int cal;
  int level;
  int gEquip;
  Log log;
};

struct Store {
  std::vector<Exercise> exercises;
  std::vector<Log> logs;
  std::vector<HistRecord> history;
  std::string goal;
  int level;
  int equip;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &tok, long long &out);
bool inRange(long long value, long long low, long long high);
bool validId(const std::string &text);
bool parseMuscle(const std::string &text, std::string &out);
bool parseEquip(const std::string &text, int &out);
bool parseLevel(const std::string &text, int &out);
bool parseGoal(const std::string &text, std::string &out);
int intensityCap(int level);

/* store.cpp */
void initStore(Store &st);
int findEx(const Store &st, const std::string &exid);
void addEx(Store &st, const Exercise &ex);
bool removeEx(Store &st, const std::string &exid);
std::vector<std::string> sortedIds(const Store &st);
std::vector<std::string> eligibleIds(const Store &st);
void applyGoal(Store &st, const std::string &goal, int level, int equip);

/* mutations.cpp */
std::vector<std::string> cmdAddEx(Store &st, const std::vector<std::string> &t);
std::vector<std::string> cmdUpdEx(Store &st, const std::vector<std::string> &t);
std::vector<std::string> cmdDelEx(Store &st, const std::vector<std::string> &t);
std::vector<std::string> cmdSetGoal(Store &st, const std::vector<std::string> &t);
std::vector<std::string> cmdLog(Store &st, const std::vector<std::string> &t);

/* history.cpp */
void pushRecord(Store &st, const HistRecord &rec);
void undoOne(Store &st);
std::vector<std::string> cmdUndo(Store &st, const std::vector<std::string> &t);

/* query.cpp */
bool filterIds(const Store &st, const std::string &field, const std::string &value,
               std::vector<std::string> &out, std::string &err);
std::vector<std::string> cmdList(Store &st, const std::vector<std::string> &t);

/* ranking.cpp */
long long goalScore(const std::string &goal, const Exercise &ex);
int metricValue(const Exercise &ex, const std::string &metric);
std::vector<std::string> cmdRank(Store &st, const std::vector<std::string> &t);
std::vector<std::string> cmdPlan(Store &st, const std::vector<std::string> &t);

/* analytics.cpp */
std::vector<std::string> cmdStats(Store &st, const std::vector<std::string> &t);

/* main.cpp */
std::vector<std::string> dispatch(Store &st, const std::vector<std::string> &t);

}  // namespace fb

#endif
