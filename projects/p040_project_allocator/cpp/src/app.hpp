#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Member {
    std::string ident;
    std::string skill;
    int rate;
    bool busy;
    std::string task;
    int completed;
    Member();
    Member(const std::string &id, const std::string &sk, int rt);
};

struct Task {
    std::string ident;
    std::string skill;
    int duration;
    int priority;
    std::string dep;
    std::string status;
    std::string member;
    long long cost;
    Task();
    Task(const std::string &id, const std::string &sk, int dur, int prio, const std::string &dp);
};

struct Counts {
    int total;
    int done;
    int active;
    int pending;
    int blocked;
    Counts();
};

struct Store {
    long long budget;
    long long spent;
    long long day;
    std::map<std::string, Member> members;
    std::vector<std::string> member_order;
    std::map<std::string, Task> tasks;
    std::vector<std::string> task_order;
    Store();
    void reset(long long budget_value);
    long long remaining() const;
    void add_member(const Member &member);
    void add_task(const Task &task);
    void drop_member(const std::string &ident);
    void drop_task(const std::string &ident);
    bool dep_done(const Task &task) const;
    Counts counts() const;
};

struct Entry {
    std::string kind;
    std::string id;
    std::string task;
    std::string member;
    long long cost;
    long long day;
    Entry();
};

struct History {
    std::vector<Entry> entries;
    void clear();
    void record_add_member(const std::string &ident);
    void record_add_task(const std::string &ident);
    void record_assign(const std::string &task_id, const std::string &member_id);
    void record_start(const std::string &task_id, const std::string &member_id, long long cost, long long day);
    void record_complete(const std::string &task_id, const std::string &member_id);
    std::string undo(Store &store);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool parse_positive(const std::string &text, int &out);
bool parse_non_negative(const std::string &text, long long &out);
bool parse_ident(const std::string &text, std::string &out);
bool parse_priority(const std::string &text, int &out);

std::string add_member(Store &store, const std::string &ident, const std::string &skill, int rate);
std::string add_task(Store &store, const std::string &ident, const std::string &skill, int duration, int priority, const std::string &dep);
std::string assign(Store &store, const std::string &task_id, const std::string &member_id);
std::string start(Store &store, const std::string &task_id);
std::string complete(Store &store, const std::string &task_id);

std::string format_task(const Task &task);
std::string format_member(const Member &member);
std::string query_dispatch(Store &store, const std::vector<std::string> &args, std::vector<std::string> &lines);
std::string rank_dispatch(Store &store, const std::string &kind, int limit, std::vector<std::string> &lines);
std::string stats_report(const Store &store, std::vector<std::string> &lines);

#endif
