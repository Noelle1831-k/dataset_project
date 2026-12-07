#ifndef FLEXI_APP_HPP
#define FLEXI_APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <cmath>
#include <utility>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

struct Task {
    int tid;
    std::string name;
    int dur;
    int prio;
    int fixed;
};

struct Snapshot {
    int work;
    int brk;
    std::vector<Task> tasks;
};

struct Store {
    std::vector<Task> tasks;
    int work;
    int brk;
    int applied;
    int limit;
    Store();
    int size() const;
    Task *find(int tid);
    bool has(int tid) const;
    bool insert(const Task &task);
    bool remove(int tid);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
    std::vector<int> idsSorted() const;
    int capacity() const;
};

struct History {
    std::vector<std::pair<std::string, Snapshot> > entries;
    int depthLimit;
    History();
    void push(const std::string &cmd, Store &store);
    bool empty() const;
    std::string undo(Store &store);
    int depth() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool isInt(const std::string &text);
bool toInt(const std::string &text, int &out);
bool parseRange(const std::string &text, int low, int high, int &out);
bool parsePositive(const std::string &text, int &out);
bool parseFlag(const std::string &text, int &out);
bool validName(const std::string &text);
std::string toUpper(const std::string &text);

std::string applySetday(Store &store, History &hist, const std::vector<std::string> &args);
std::string applyAdd(Store &store, History &hist, const std::vector<std::string> &args);
std::string applyUpd(Store &store, History &hist, const std::vector<std::string> &args);
std::string applyDel(Store &store, History &hist, const std::vector<std::string> &args);
std::string dispatchMutation(Store &store, History &hist, const std::string &cmd,
                             const std::vector<std::string> &args);
bool isMutation(const std::string &cmd);

std::vector<std::string> runQuery(Store &store, const std::vector<std::string> &args);
std::vector<std::string> formatRows(const std::vector<Task> &rows);

std::vector<Task> rankCandidates(Store &store);
bool fits(int work, int used, int brk, int dur, int placedCount);
std::vector<std::string> renderPlan(Store &store);
std::vector<Task> topK(Store &store, int k);

struct Summary {
    int active;
    int total;
    int mean;
    int maxDur;
    int fixed;
    int prioSum;
};

Summary summarize(Store &store);
std::string statsLine(Store &store);
std::string histLine(Store &store, History &hist);
std::vector<std::string> renderStats(Store &store, const std::string &mode);

#endif
