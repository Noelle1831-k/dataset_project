#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Athlete {
    std::string athId;
    std::string name;
    std::string sport;

    Athlete() : athId(""), name(""), sport("") {}
    Athlete(const std::string &id, const std::string &label, const std::string &game)
        : athId(id), name(label), sport(game) {}
};

struct PerformanceRecord {
    int rid;
    std::string athId;
    int goals;
    int assists;
    int minutes;
    int shots;

    PerformanceRecord() : rid(0), athId(""), goals(0), assists(0), minutes(0), shots(0) {}
    PerformanceRecord(int id, const std::string &owner, int g, int a, int m, int s)
        : rid(id), athId(owner), goals(g), assists(a), minutes(m), shots(s) {}
};

struct UndoAction {
    std::string kind;
    std::string athId;
    int rid;
    int prevGoals;
    int prevAssists;
    int prevMinutes;
    int prevShots;
    PerformanceRecord snap;

    UndoAction()
        : kind(""), athId(""), rid(0), prevGoals(0), prevAssists(0), prevMinutes(0), prevShots(0), snap() {}
};

struct Summary {
    std::string athId;
    std::string name;
    long long total;
    int goals;
    int records;

    Summary() : athId(""), name(""), total(0), goals(0), records(0) {}
};

struct Stats {
    int records;
    long long total;
    int mean;
    int median;
    int maxValue;
    int minValue;
    int elite;
    int goals;

    Stats() : records(0), total(0), mean(0), median(0), maxValue(0), minValue(0), elite(0), goals(0) {}
};

struct Store {
    std::string sport;
    int capacity;
    bool initialized;
    std::map<std::string, Athlete> athletes;
    std::map<int, PerformanceRecord> records;
    std::vector<int> order;
    std::vector<UndoAction> history;

    Store();
    void reset(const std::string &game, int slots);
    Athlete *findAthlete(const std::string &athId);
    PerformanceRecord *findRecord(int rid);
    int rosterSize() const;
    int recordSize() const;
    void attachRecord(const PerformanceRecord &rec);
    void detachRecord(int rid);
    std::vector<PerformanceRecord> athleteRecords(const std::string &athId) const;
    std::vector<Athlete> athletesOfSport(const std::string &game) const;
};

std::vector<std::string> tokenize(const std::string &line);
std::string trimText(const std::string &line);
bool isWord(const std::string &text, int maxLen);
bool parseInteger(const std::string &text, long long &value);
bool parseId(const std::string &text, int &value);
std::string commandOf(const std::vector<std::string> &tokens);

int bonusOf(int goals, int shots);
int penaltyOf(int minutes);
int scoreOf(int goals, int assists, int minutes, int shots);
std::string tierOf(int score);
int meanOf(const std::vector<int> &values);
int medianOf(std::vector<int> values);
Stats statsOf(const std::vector<PerformanceRecord> &records);
std::string formatStats(int athletes, const Stats &agg);

std::string initSession(Store &store, const std::vector<std::string> &tokens);
std::string addAthlete(Store &store, const std::vector<std::string> &tokens);
std::string addRecord(Store &store, const std::vector<std::string> &tokens);
std::string editRecord(Store &store, const std::vector<std::string> &tokens);
std::string deleteRecord(Store &store, const std::vector<std::string> &tokens);

void pushAction(Store &store, const UndoAction &action);
std::string undoLast(Store &store);

Summary athleteSummary(Store &store, const Athlete &athlete);
std::vector<Summary> candidates(Store &store, long long minTotal);
std::vector<PerformanceRecord> recordsOfSport(Store &store);

std::vector<Summary> sortRows(std::vector<Summary> rows);
std::vector<Summary> topRows(Store &store, long long minTotal, int limit);
std::string formatTop(const std::vector<Summary> &rows);

std::string handleLine(Store &store, const std::string &line);
int run();

#endif
