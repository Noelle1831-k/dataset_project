#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

const int MAX_TASKS = 128;
const int HISTORY_LIMIT = 256;
const long long DAY_LIMIT = 1000000000LL;
const long long UNIT_LIMIT = 1000000LL;

struct Task {
    int tid;
    int deadline;
    int priority;
    int effort;
    int progress;
    int done_day;

    Task();
    Task(int id, int due, int prio, int work, int done_progress = 0, int finished = -1);
    std::string status(int today) const;
};

struct Store {
    int today;
    std::map<int, Task> tasks;

    Store();
    void reset(int start_day);
    int count() const;
    Task *get(int tid);
    bool insert(const Task &task);
    bool remove(int tid);
    std::vector<Task> ordered() const;
};

struct StoreSnapshot {
    int today;
    std::map<int, Task> tasks;
};

StoreSnapshot take_snapshot(const Store &store);
void restore_snapshot(Store &store, const StoreSnapshot &snap);

struct History {
    std::vector<StoreSnapshot> frames;

    History();
    void clear();
    void record(Store &store);
    std::size_t depth() const;
    bool undo(Store &store);
};

std::vector<std::string> tokenize(const std::string &line);
bool is_int_token(const std::string &token);
bool parse_integer(const std::string &token, long long &value);
bool parse_bounded(const std::string &token, long long low, long long high, long long &value);
bool valid_arity(const std::vector<std::string> &tokens, std::size_t expected);
std::string to_upper(std::string text);
std::string to_lower(std::string text);

std::string cmd_init(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_add(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_log(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_del(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_day(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_undo(Store &store, History &history, const std::vector<std::string> &tokens);

std::string task_line(const Task &task, int today);
std::vector<std::string> report_all(Store &store);
std::vector<std::string> report_open(Store &store);
std::vector<std::string> report_done(Store &store);
std::vector<std::string> report_overdue(Store &store);
std::vector<std::string> report_due(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> report_task(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> report_top(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> report_stats(Store &store);

std::vector<std::string> handle_command(Store &store, History &history,
    const std::vector<std::string> &tokens, bool &ready);

#endif
