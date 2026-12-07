#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Task {
    std::string tid;
    std::string title;
    long long priority;
    long long duration;
    long long deadline;
    long long start;
};

struct BreakSlot {
    long long start;
    long long end;
};

struct UndoEntry {
    std::string op;
    std::string tid;
    std::string title;
    long long priority;
    long long duration;
    long long deadline;
    long long start;
    std::size_t index;
    long long open_min;
    long long close_min;

    UndoEntry()
        : priority(0), duration(0), deadline(0), start(-1), index(0), open_min(0), close_min(0) {}
};

struct Store {
    std::map<std::string, Task> tasks;
    std::vector<BreakSlot> breaks;
    long long open_min;
    long long close_min;
    std::vector<UndoEntry> reverse_cmds;
};

struct RankRow {
    long long pos;
    Task task;
    long long score;
};

std::vector<std::string> tokenize(const std::string &line);
bool is_valid_id(const std::string &text);
bool is_valid_title(const std::string &text);
bool parse_int(const std::string &text, long long low, long long high, long long &value);
bool arity(const std::vector<std::string> &tokens, std::size_t expected);

void init_store(Store &st);
Task *find_task(Store &st, const std::string &tid);
std::vector<Task> unscheduled_tasks(const Store &st);
long long usable_capacity(const Store &st);
bool break_overlap(const Store &st, long long start, long long end);
bool slot_free(const Store &st, long long start, long long end, const std::string &ignore_id);
long long blocked_end(const Store &st, long long start, long long end, const std::string &ignore_id);
bool breaks_outside(const Store &st, long long open_min, long long close_min);
bool placements_outside(const Store &st, long long open_min, long long close_min);

std::string add_task(Store &st, const std::string &tid, const std::string &title,
                     long long priority, long long duration, long long deadline);
std::string delete_task(Store &st, const std::string &tid);
std::string place_task(Store &st, const std::string &tid, long long start, const std::string &op);
std::string set_hours(Store &st, long long open_min, long long close_min);
std::string add_break(Store &st, long long start, long long end);
long long overrun_minutes(const Task &task);

void record(Store &st, const UndoEntry &entry);
std::size_t depth(const Store &st);
std::string undo(Store &st);

std::vector<Task> by_start(const Store &st);
std::vector<Task> range_query(const Store &st, long long low, long long high);

long long urgency(const Task &task);
std::vector<RankRow> rank_pending(Store &st, long long want);
long long find_earliest_slot(const Store &st, const Task &task);

long long median_duration(const Store &st);
long long mean_priority(const Store &st);
long long utilisation_bp(long long booked, long long capacity);
std::string stats_line(const Store &st);
