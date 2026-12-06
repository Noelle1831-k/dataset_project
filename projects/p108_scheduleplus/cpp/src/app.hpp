#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Task {
    std::string id;
    std::string title;
    int priority;
    int start;
    int duration;
};

struct HistoryRecord {
    std::string op;
    Task task;
};

struct Stats {
    int n;
    int minutes;
    int mean;
    int util;
    int hi;
    int lo;
};

struct PlanResult {
    int total;
    std::vector<Task> chosen;
};

class TaskStore {
public:
    std::map<std::string, Task> tasks;
    int seq;
    TaskStore();
    void clear();
    int size() const;
    bool has(const std::string &tid) const;
    Task *get(const std::string &tid);
    const Task *get(const std::string &tid) const;
    void put(const Task &task);
    bool remove(const std::string &tid);
    std::vector<Task> allTasks() const;
};

class HistoryStack {
public:
    std::vector<HistoryRecord> records;
    void push(const std::string &op, const Task &task);
    bool empty() const;
    HistoryRecord pop();
};

int endOf(const Task &task);
std::string tokenizeLine(const std::string &line, std::vector<std::string> &out);
bool parseIntStrict(const std::string &tok, int &out);
bool checkId(const std::string &tok);
bool checkTitle(const std::string &tok);
bool checkPriority(int value);
bool checkSlot(int start, int duration);
bool checkWindow(int start, int end);

std::vector<std::string> doAdd(TaskStore &store, HistoryStack &hist, const std::vector<std::string> &args);
std::vector<std::string> doUpdate(TaskStore &store, HistoryStack &hist, const std::vector<std::string> &args);
std::vector<std::string> doDelete(TaskStore &store, HistoryStack &hist, const std::vector<std::string> &args);
std::vector<std::string> doUndo(TaskStore &store, HistoryStack &hist);

std::vector<Task> listWindow(const TaskStore &store, int start, int end);
bool overlapPair(const Task &a, const Task &b);
std::vector<std::pair<std::string, std::string> > conflictPairs(const TaskStore &store);

int taskScore(const Task &task);
std::vector<Task> rankTopk(const TaskStore &store, int k);
PlanResult planWindow(const TaskStore &store, int start, int end);

Stats summarize(const TaskStore &store);
std::vector<std::string> statsLine(const TaskStore &store);
std::vector<std::string> runEngine(const std::string &text);

#endif
