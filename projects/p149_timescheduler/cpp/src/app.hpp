#ifndef TIMESCHEDULER_APP_HPP
#define TIMESCHEDULER_APP_HPP

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

const int CAPACITY = 500;
const int HISTORY_LIMIT = 50;

struct Task {
    std::string id;
    std::string name;
    int priority;
    int duration;
    int deadline;
    int status;
    int start;
    int end;
};

struct HistoryEntry {
    std::string command;
    std::vector<Task> tasks;
    int lastStart;
    int lastEnd;
    int lastUsed;
    bool hasPlan;
};

struct State {
    std::vector<Task> tasks;
    std::vector<HistoryEntry> history;
    int lastStart;
    int lastEnd;
    int lastUsed;
    bool hasPlan;
};

Task makeTask(const std::string &id, const std::string &name, int priority,
              int duration, int deadline);
State createState();
int findIndex(const State &state, const std::string &id);
Task *findTask(State &state, const std::string &id);
bool insertTask(State &state, const Task &task);
bool removeTask(State &state, const std::string &id);
void clearSchedule(State &state);
std::vector<Task> cloneTasks(const std::vector<Task> &tasks);
void restoreState(State &state, const HistoryEntry &entry);

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
bool parseUint(const std::string &text, long long low, long long high,
               long long &value);
bool validId(const std::string &text);
bool validTitle(const std::string &text);
bool validAddArgs(const std::vector<std::string> &tokens);
bool parseWindow(const std::vector<std::string> &tokens, int &start, int &end);

void recordHistory(State &state, const std::string &command);
bool undoHistory(State &state, std::string &command);

bool isPending(const Task &task);
bool isDone(const Task &task);
bool isScheduled(const Task &task);
std::vector<Task *> pendingTasks(State &state);
std::vector<Task *> doneTasks(State &state);
std::vector<Task *> scheduleOrder(State &state);
int countScheduled(const State &state);

long long urgencyScore(const Task &task);
std::vector<std::string> rankCommand(State &state,
                                     const std::vector<std::string> &tokens);

std::vector<std::string> addTask(State &state,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> updateTask(State &state,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> deleteTask(State &state,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> completeTask(State &state,
                                      const std::vector<std::string> &tokens);
std::vector<std::string> planDay(State &state,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> statsCommand(State &state,
                                      const std::vector<std::string> &tokens);

#endif
