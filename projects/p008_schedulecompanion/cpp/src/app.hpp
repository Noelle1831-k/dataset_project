#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Task {
    int id;
    std::string title;
    int priority;
    int duration;
    int slot;
    int progress;
};

struct Store {
    std::vector<Task> tasks;
};

struct History {
    std::deque<std::string> operations;
    std::deque<std::vector<Task>> snapshots;
};

struct Engine {
    Store store;
    History history;
    std::vector<std::string> output;

    void emit(const std::string &text);
};

std::vector<std::string> splitWs(const std::string &line);
bool parseInt(const std::string &token, int &value);
bool inRange(int value, int lo, int hi);
bool isStatusName(const std::string &name);
bool isFieldName(const std::string &name);

int taskEnd(const Task &task);
std::string taskStatus(const Task &task);
int findTask(const Store &store, int id);
Task *findTask(Store &store, int id);
void addTask(Store &store, const Task &task);
bool removeTask(Store &store, int id);
std::vector<Task *> orderedTasks(Store &store);
int freeSlot(const Store &store, int id, int start, int duration);

void historyPush(History &history, const Store &store, const std::string &op);
bool historyPop(History &history, Store &store, std::string &op);

void doAdd(Engine &engine, const std::vector<std::string> &args);
void doSet(Engine &engine, const std::vector<std::string> &args);
void doDel(Engine &engine, const std::vector<std::string> &args);
void doAlloc(Engine &engine, const std::vector<std::string> &args);
void doProgress(Engine &engine, const std::vector<std::string> &args);
void doQuery(Engine &engine, const std::vector<std::string> &args);
void doRecommend(Engine &engine, const std::vector<std::string> &args);
void doStats(Engine &engine, const std::vector<std::string> &args);
void doReport(Engine &engine, const std::vector<std::string> &args);
void doUndo(Engine &engine, const std::vector<std::string> &args);

void dispatch(Engine &engine, const std::string &command, const std::vector<std::string> &args);

#endif
