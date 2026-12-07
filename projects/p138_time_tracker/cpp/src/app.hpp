#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_TS = 1000000;
const int MAX_BUDGET = 1000000;
const int MAX_NAME_LEN = 16;
const int MAX_ALARMS = 8;
const int HISTORY_DEPTH = 64;
const int RANK_LIMIT = 1000000;

struct Task {
    int tid;
    std::string name;
    long long budget;
    long long elapsed;
    long long since;
    std::vector<long long> alarms;
};

struct Store {
    std::map<int, Task> tasks;
};

struct History {
    std::vector<std::map<int, Task> > stack;
};

struct Result {
    bool ok;
    std::string line;
};

Result okResult(const std::string &line);
Result errResult(const std::string &code);

void tokenizeLine(const std::string &line, std::vector<std::string> &tokens);
bool toInt(const std::string &text, long long &out);
bool parseRange(const std::string &text, long long low, long long high,
                long long &out, std::string &err);
bool parseId(const std::string &text, int &out, std::string &err);
bool validName(const std::string &text);

long long usageBps(const Task &task);
void storeAdd(Store &store, const Task &task);
Task *storeGet(Store &store, int tid);
bool storeRemove(Store &store, int tid);
std::vector<Task *> storeOrdered(Store &store);
Store storeSnapshot(Store &store);

Result createTask(Store &store, const std::vector<std::string> &args);
Result deleteTask(Store &store, const std::vector<std::string> &args);
Result startTimer(Store &store, const std::vector<std::string> &args);
Result stopTimer(Store &store, const std::vector<std::string> &args);
Result addAlarm(Store &store, const std::vector<std::string> &args);

void historyPush(History &history, const Store &snapshot);
void historyRecord(History &history, Store &store);
Result historyUndo(History &history, Store &store);
int historyDepth(const History &history);

Result runQuery(Store &store, const std::vector<std::string> &args);
Result runRank(Store &store, const std::vector<std::string> &args);
Result runStats(Store &store, const std::vector<std::string> &args);

int runEngine(std::istream &input, std::ostream &output);
