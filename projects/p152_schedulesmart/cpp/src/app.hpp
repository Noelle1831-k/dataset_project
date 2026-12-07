#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_TASKS = 512;
const int HISTORY_LIMIT = 96;
const int DAY_CAPACITY = 480;
const int HORIZON_DAYS = 365;
const int DURATION_LIMIT = 1440;

struct Task {
    std::string id;
    std::string name;
    int dur;
    int deadline;
    int prio;
};

struct Store {
    std::vector<Task> items;
};

struct Snapshot {
    std::vector<Task> items;
};

struct History {
    std::vector<Snapshot> frames;
};

struct Slot {
    int day;
    int start;
    int end;
    std::string id;
};

struct PlanResult {
    std::vector<Slot> assignments;
    std::vector<Task> late;
    int usedDays;
};

struct Scored {
    int score;
    std::string id;
};

struct Tightest {
    std::string id;
    int slack;
    bool found;
};

struct LoadInfo {
    int heavy;
    int urgent;
};

std::vector<std::string> splitTokens(const std::string &line);
bool parseStrictInt(const std::string &text, int &out);
bool isValidId(const std::string &text);
bool isValidName(const std::string &text);
bool inRange(int value, int low, int high);

int storeCount(const Store &store);
int storeIndexOf(const Store &store, const std::string &id);
Task *storeFind(Store &store, const std::string &id);
bool storeIsFull(const Store &store);
void storeAdd(Store &store, const std::string &id, const std::string &name, int dur, int deadline, int prio);
void storeRemoveAt(Store &store, int position);
Snapshot storeSnapshot(const Store &store);
void storeRestore(Store &store, const Snapshot &snap);

void historyRecord(History &history, const Store &store);
bool historyUndo(History &history, Store &store);
int historyDepth(const History &history);
void historyClear(History &history);

std::vector<std::string> cmdAdd(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdUpdate(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdDelete(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdUndo(Store &store, History &history, const std::vector<std::string> &args);

int sumDurations(const std::vector<Task> &items);
std::vector<int> sortedDurations(const std::vector<Task> &items);
void priorityCounts(const std::vector<Task> &items, int counts[5]);
Tightest tightestSlack(const std::vector<Task> &items);
LoadInfo classifyLoad(const std::vector<Task> &items);
int nextFreeDay(const std::vector<int> &used, int deadline, int dur, int capacity);

int compositeScore(const Task &task);
bool urgencyLess(const Task &first, const Task &second);
std::vector<Scored> ranked(const std::vector<Task> &items, int limit);
PlanResult planSchedule(const std::vector<Task> &items, int capacity);

int medianOf(const std::vector<int> &values);
int daysRequired(int total);
std::vector<std::string> statsLines(const std::vector<Task> &items);

std::vector<std::string> dispatchCommand(Store &store, History &history, const std::vector<std::string> &tokens);
int main(void);

#endif
