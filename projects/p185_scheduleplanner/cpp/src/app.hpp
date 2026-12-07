#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

const int MAX_TASKS = 256;
const int MAX_HISTORY = 100;
const int STATUS_PENDING = 0;
const int STATUS_PLANNED = 1;
const int STATUS_DONE = 2;
const long long MAX_MAGNITUDE = 1000000000000000LL;

struct Task {
    std::string id;
    long long dur;
    long long prio;
    long long deadline;
    int status;
    long long start;
    long long end;
    long long progress;
};

struct Snapshot {
    std::vector<Task> tasks;
};

struct Store {
    std::vector<Task> tasks;
    std::vector<Snapshot> hist;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool in_range(long long value, long long low, long long high);
bool valid_id(const std::string &text);

Task make_task(const std::string &id, long long dur, long long prio, long long deadline);
Store new_store();
int find_index(const Store &state, const std::string &id);
int task_count(const Store &state);
Task &at(Store &state, int index);
int append_task(Store &state, const Task &task);
bool remove_at(Store &state, int index);
Snapshot snapshot(const Store &state);
void restore(Store &state, const Snapshot &snap);

int push_history(Store &state, const Snapshot &snap);
int history_depth(const Store &state);
bool undo(Store &state, std::string &err);
void clear_history(Store &state);

std::string do_add(Store &state, const std::vector<std::string> &args);
std::string do_upd(Store &state, const std::vector<std::string> &args);
std::string do_del(Store &state, const std::vector<std::string> &args);
std::string do_plan(Store &state, const std::vector<std::string> &args);
std::string do_done(Store &state, const std::vector<std::string> &args);
bool overlaps(const Store &state, int skip, long long start, long long end);

std::string status_name(int code);
std::string format_task(const Task &task);
int count_status(const Store &state, int code);
std::vector<Task> collect_sorted(const Store &state);
std::vector<std::string> list_tasks(const Store &state);
std::vector<std::pair<long long, long long> > planned_intervals(const Store &state);

long long score(const Task &task);
std::vector<std::string> ranked(const Store &state, long long limit);
std::vector<std::string> top_k(const Store &state, long long limit);

long long mean_duration(const std::vector<Task> &tasks);
long long median_duration(const std::vector<Task> &tasks);
long long planned_span(const std::vector<Task> &tasks, long long &minutes);
long long utilization(const std::vector<Task> &tasks);
std::string stats_line(const Store &state);

#endif
