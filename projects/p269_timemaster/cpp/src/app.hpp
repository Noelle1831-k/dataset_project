#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Task {
    std::string id;
    int prio;
    int minutes;
    int deadline;
    std::string tag;
    int spent;
    int rem;
    std::string state;
};

struct Snapshot {
    int capacity;
    int day;
    int score;
    int used;
    std::vector<Task> tasks;
};

struct Entry {
    std::string label;
    Snapshot saved;
};

struct State {
    int capacity;
    int day;
    int score;
    int used;
    std::vector<Task> tasks;
};

bool isBlank(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool isId(const std::string &text);
bool isTag(const std::string &text);
bool parseInteger(const std::string &text, int lo, int hi, int &out);
bool parseTagFilter(const std::string &text);

State newState(int capacity);
Task *findTask(State &st, const std::string &id);
Task makeTask(const std::string &id, int prio, int minutes, int deadline,
              const std::string &tag);
Snapshot snapshot(const State &st);
void restore(State &st, const Snapshot &saved);
std::vector<Task *> activeTasks(State &st);
int countState(const State &st, const std::string &wanted);

void pushHistory(std::vector<Entry> &stack, State &st, const std::string &label);
std::vector<std::string> undoHistory(State &st, std::vector<Entry> &stack);
void clearHistory(std::vector<Entry> &stack);
int historyDepth(const std::vector<Entry> &stack);

bool taskLess(const Task *a, const Task *b);
std::vector<Task *> sortTasks(const std::vector<Task *> &tasks);
std::vector<Task *> orderActive(State &st);
std::vector<std::string> rankReport(State &st, int k);

std::vector<std::string> addTask(State &st, std::vector<Entry> &stack,
                                 const std::vector<std::string> &args);
std::vector<std::string> updateTask(State &st, std::vector<Entry> &stack,
                                    const std::vector<std::string> &args);
std::vector<std::string> deleteTask(State &st, std::vector<Entry> &stack,
                                    const std::vector<std::string> &args);
std::vector<std::string> stepDays(State &st, std::vector<Entry> &stack,
                                  const std::vector<std::string> &args);

std::vector<std::string> listReport(State &st, const std::string &filter);
std::string summarizeState(State &st, int depth);

std::string statsReport(State &st);
std::vector<std::string> tagsReport(State &st);

#endif
