#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_TASKS = 64;
const int MAX_HISTORY = 256;
const int ID_LIMIT = 16;
const int NAME_LIMIT = 24;
const int DAY_MINUTES = 1440;

struct Task {
    std::string id;
    std::string name;
    int priority;
    int duration;
    int slot;
};

struct Record {
    std::string kind;
    std::string id;
    bool hasPrev;
    Task prev;
};

struct Store {
    std::map<std::string, Task> tasks;
    std::vector<Record> history;
    long seq;
};

struct ScheduleItem {
    std::string id;
    int start;
    int end;
};

struct UndoResult {
    std::string problem;
    int done;
};

std::string trimText(const std::string &raw);
void splitTokens(const std::string &line, std::vector<std::string> &out);
bool isWord(const std::string &token, int limit);
bool isId(const std::string &token);
bool isName(const std::string &token);
bool parseIntStrict(const std::string &token, long long &out);
bool parseRanged(const std::string &token, int low, int high, int &out);

Store makeStore();
Task makeTask(const std::string &id, const std::string &name, int priority, int duration, int slot);
int taskCount(const Store &db);
bool hasTask(const Store &db, const std::string &id);
Task *getTask(Store &db, const std::string &id);
bool insertTask(Store &db, const Task &task);
bool removeTask(Store &db, const std::string &id);
std::vector<Task> allTasks(const Store &db);

std::string addTask(Store &db, const std::vector<std::string> &args);
std::string updateTask(Store &db, const std::vector<std::string> &args);
std::string deleteTask(Store &db, const std::vector<std::string> &args);

void record(Store &db, const Record &entry);
int historySize(const Store &db);
int projectedCount(Store &db, int count);
void applyInverse(Store &db, const Record &entry);
UndoResult undo(Store &db, int count);

void filterTasks(const Store &db, int minPriority, std::vector<Task> &out);
void plan(const Store &db, std::vector<ScheduleItem> &items, int &makespan);
bool overlapping(const Task &left, const Task &right);
int overlapPairs(const Store &db);

void topK(const Store &db, int limit, std::vector<Task> &out);

std::vector<std::string> statsLines(Store &db);

std::vector<std::string> errLines(const std::string &code);
std::vector<std::string> dispatch(Store &db, const std::vector<std::string> &tokens);
int run(std::istream &in);

#endif
