#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Task {
    int id;
    int priority;
    int duration;
    int deadline;
    bool done;
    std::string title;
};

struct Store {
    std::map<int, Task> tasks;
    int count;

    Store() : count(0) {}
};

struct Snapshot {
    bool valid;
    Task task;

    Snapshot() : valid(false), task() {}
};

struct Record {
    std::string kind;
    int id;
    Snapshot snapshot;

    Record() : kind(""), id(0) {}
};

struct History {
    std::vector<Record> stack;
};

struct Stats {
    int total;
    int todo;
    int done;
    int duration_sum;
    int avg_priority;
    int median_duration;
    int min_deadline;

    Stats() : total(0), todo(0), done(0), duration_sum(0), avg_priority(0), median_duration(0), min_deadline(-1) {}
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &out);
bool in_range(int value, int low, int high);
bool normalize_title(const std::vector<std::string> &parts, std::string &out);
bool parse_add(const std::vector<std::string> &args, Task &out);
bool parse_update(const std::vector<std::string> &args, int &id, int &priority, int &duration, int &deadline);
bool parse_id_arg(const std::vector<std::string> &args, int &out);
std::string parse_status(const std::string &token);

bool has_task(const Store &db, int id);
Task *find_task(Store &db, int id);
bool insert_task(Store &db, const Task &task);
bool remove_task(Store &db, int id, Task &out);
bool replace_task(Store &db, const Task &task);
std::vector<int> sort_ids(const Store &db);

std::string add_task(Store &db, History &hist, const std::vector<std::string> &args);
std::string update_task(Store &db, History &hist, const std::vector<std::string> &args);
std::string delete_task(Store &db, History &hist, const std::vector<std::string> &args);
std::string complete_task(Store &db, History &hist, const std::vector<std::string> &args);

void record(History &hist, const std::string &kind, int id, const Task *snapshot);
std::string undo(Store &db, History &hist);

bool matches(const Task &task, const std::string &status, int low, int high);
std::vector<Task> filter_tasks(Store &db, const std::string &status, int low, int high);
std::vector<std::string> handle_query(Store &db, const std::vector<std::string> &args);

int score_of(const Task &task);
std::vector<Task> ranked_tasks(Store &db, int limit);
std::vector<Task> candidate_tasks(Store &db);
std::vector<std::string> handle_rank(Store &db, const std::vector<std::string> &args);
std::vector<std::string> handle_plan(Store &db, const std::vector<std::string> &args);

int median_duration(const std::vector<Task> &tasks);
Stats compute_stats(Store &db);
std::vector<std::string> handle_stats(Store &db);

#endif
