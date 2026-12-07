#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int ROLE_COUNT = 5;
const int STAT_MIN = 0;
const int STAT_MAX = 999;
const int ID_MAX = 12;
const int NAME_LIMIT = 16;
const int K_MIN = 1;
const int K_MAX = 5;
const int MAX_HEROES = 12;
const int HISTORY_MAX = 64;
const int INT_LIMIT = 1000000;

extern const char *ROLE_NAMES[ROLE_COUNT];

struct Hero {
    std::string hid;
    std::string role;
    int atk;
    int dfn;
    int util;
    std::string name;
};

struct Breakdown {
    int score;
    int stats;
    int cover;
    int distinct;
    int synergy;
    int penalty;
};

struct Store {
    std::vector<Hero> heroes;
    std::vector<std::string> formation;
    int formationScore;
    bool hasFormation;
};

struct History {
    std::vector<std::vector<Hero> > frames;
};

struct ParseInt {
    bool ok;
    int value;
};

std::vector<std::string> tokenize(const std::string &line);
ParseInt parseInteger(const std::string &token);
bool validId(const std::string &token);
bool validName(const std::string &token);
bool validRole(const std::string &token);
int roleIndex(const std::string &token);
bool validMetric(const std::string &token);
bool validField(const std::string &token);
bool statOk(int value);

int heroTotal(const Hero &hero);
void storeReset(Store &store);
void clearFormation(Store &store);
Hero *storeFind(Store &store, const std::string &hid);
bool storeAdd(Store &store, const Hero &hero);
bool storeRemove(Store &store, const std::string &hid);
std::vector<Hero> sortedHeroes(const Store &store);
std::vector<int> roleCounts(const Store &store);
std::vector<Hero> snapshot(const Store &store);
void restoreSnapshot(Store &store, const std::vector<Hero> &snap);

void historyReset(History &history);
int historyDepth(const History &history);
void historyRecord(History &history, const Store &store);
int historyUndo(History &history, Store &store, int steps);

std::vector<std::string> addHero(Store &store, History &history,
                                 const std::vector<std::string> &args);
std::vector<std::string> updateHero(Store &store, History &history,
                                    const std::vector<std::string> &args);
std::vector<std::string> deleteHero(Store &store, History &history,
                                    const std::vector<std::string> &args);
std::vector<std::string> undoCommand(Store &store, History &history,
                                     const std::vector<std::string> &args);

std::string formatHero(const Hero &hero);
std::vector<std::string> queryCommand(Store &store,
                                      const std::vector<std::string> &args);

int metricValue(const Hero &hero, const std::string &metric);
int popcount(int mask);
Breakdown breakdown(const std::vector<Hero> &heroes);
bool bestFormation(const Store &store, int k, std::vector<std::string> &ids,
                   Breakdown &info);

int medianOf(const std::vector<int> &values);
std::vector<std::string> statsLines(const Store &store);
std::vector<std::string> evalLines(const Breakdown &info);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens);
int run();

#endif
