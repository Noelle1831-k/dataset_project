#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace ts {

const int SLOT_MIN = 5;
const int DAY_MIN = 1440;
const int MAX_TASKS = 120;
const int INT_LIMIT = 1000000000;

struct Task {
    int tid;
    std::string title;
    int prio;
    int start;
    int dur;
    int end() const;
    Task clone() const;
};

struct Store {
    std::vector<Task> tasks;
    int count() const;
    int find(int tid) const;
    Task *get(int tid);
    bool exists(int tid) const;
    void insert(const Task &task);
    bool remove(int tid, Task *out);
    bool overlaps(int start, int dur, int ignore_id) const;
    int free_minutes() const;
};

struct Record {
    int op;
    int tid;
    Task task;
};

struct History {
    std::vector<Record> records;
    int undo_count;
    History();
    bool can_undo() const;
    void record_add(int tid);
    void record_update(const Task &old_task);
    void record_delete(const Task &task);
    bool undo(Store &st);
};

std::string trim(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool is_blank(const std::string &line);
bool parse_int(const std::string &text, int *out);
bool parse_uint(const std::string &text, int *out);
bool valid_title(const std::string &title);
std::string join_title(const std::vector<std::string> &parts, int head);
std::string to_lower(const std::string &text);

bool parse_window(const std::vector<std::string> &parts, int *lo, int *hi, std::string *err);
std::vector<Task> list_order(std::vector<Task> rows);
std::vector<Task> range_scan(Store &st, int lo, int hi);
std::vector<Task> keyword_scan(Store &st, const std::string &needle);
std::string format_task(const Task &task);

std::vector<Task> top_k(Store &st, int k);
std::vector<Task> plan_window(Store &st, int lo, int hi, int *prio, int *count, int *minutes);

int median_minutes(std::vector<int> durations);
std::string stats_report(Store &st);

bool check_slot(int prio, int start, int dur, std::string *err);
std::string do_add(Store &st, History &hist, const std::vector<std::string> &parts);
std::string do_upd(Store &st, History &hist, const std::vector<std::string> &parts);
std::string do_del(Store &st, History &hist, const std::vector<std::string> &parts);
std::string do_undo(Store &st, History &hist, const std::vector<std::string> &parts);

}

#endif
