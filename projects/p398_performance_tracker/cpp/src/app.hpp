#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

constexpr int CAPACITY = 500;
constexpr int SPEED = 0;
constexpr int AGILITY = 1;
constexpr int ACCURACY = 2;
constexpr int TOTAL = 3;
constexpr int INT_MIN_VALUE = -2147483648;
constexpr int INT_MAX_VALUE = 2147483647;

struct Athlete {
    int id = 0;
    std::string name;
    int speed = 0;
    int agility = 0;
    int accuracy = 0;

    int total() const {
        return speed + agility + accuracy;
    }
};

struct Store {
    std::vector<Athlete> athletes;
};

struct Action {
    std::string kind;
    int athleteId = 0;
    int metric = -1;
    int oldValue = -1;
    Athlete snapshot;
    bool hasSnapshot = false;
};

struct History {
    std::vector<Action> actions;
};

struct RankRow {
    int value = 0;
    Athlete athlete;
};

struct Stats {
    std::string metric;
    int count = 0;
    int sum = 0;
    int min = 0;
    int max = 0;
    int mean = 0;
    int median = 0;
    int above75 = 0;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &token, int &value);
bool parseBounded(const std::string &token, int low, int high, int &value);
bool parseMetric(const std::string &token, int &metric, bool allowTotal = true);
std::string metricName(int metric);
int metricLimit(int metric);
bool validName(const std::string &name);

int metricValue(const Athlete &athlete, int metric);
std::string metricField(int metric);
Athlete *findAthlete(Store &store, int athleteId);
const Athlete *findAthlete(const Store &store, int athleteId);
bool addAthleteRecord(Store &store, const Athlete &athlete);
bool removeAthleteRecord(Store &store, int athleteId);
bool restoreAthleteRecord(Store &store, const Athlete &athlete);
Athlete *setAthleteMetric(Store &store, int athleteId, int metric, int value);
std::vector<Athlete> allAthletes(const Store &store);

void historyRecord(History &history, const std::string &kind, int athleteId,
                   int metric = -1, int oldValue = -1,
                   const Athlete *snapshot = nullptr);
bool historyPop(History &history, Action &action);
bool historyEmpty(const History &history);
std::size_t historySize(const History &history);

std::string addMutation(Store &store, History &history, int athleteId,
                        const std::string &name, int speed, int agility,
                        int accuracy);
std::string setMutation(Store &store, History &history, int athleteId,
                       int metric, int value);
std::string deleteMutation(Store &store, History &history, int athleteId);
bool undoMutation(Store &store, History &history, std::string &kind,
                  int &athleteId);

std::vector<Athlete> queryList(const Store &store, int metric, int minimum,
                               bool filtered);
std::vector<Athlete> queryByName(const Store &store, const std::string &prefix);
std::vector<Athlete> queryPage(const std::vector<Athlete> &records, int offset,
                               int limit);

std::vector<RankRow> buildRanking(const Store &store, int metric);
std::vector<RankRow> topRanking(const Store &store, int limit, int metric);
int rankOf(const Store &store, int athleteId, int metric);

Stats summarize(const Store &store, int metric);
std::string formatStats(const Stats &stats);

#endif
