#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MAX_TASKS = 64;
constexpr int MAX_DEPS = 8;
constexpr int DUR_MIN = 1;
constexpr int DUR_MAX = 480;
constexpr int PRI_MIN = 1;
constexpr int PRI_MAX = 5;
constexpr int DUE_MAX = 100000;
constexpr int LIMIT_MAX = 1000;
constexpr int MAX_VERSIONS = 768;

struct DomainException {
    std::string code;
};

enum class Status { Ok, BadArg, NotFound, Empty };

struct Task {
    std::string ident;
    int dur = 0;
    int prio = 0;
    int due = 0;
    std::vector<std::string> deps;
    int done = 0;
};

struct ParseResult {
    std::string cmd;
    std::map<std::string, std::string> values;
    std::string error;
};

struct Plan {
    int count = 0;
    i64 makespan = 0;
    int late = 0;
    i64 total_late = 0;
    std::vector<std::string> order;
};

struct Stats {
    i64 total = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 p90 = 0;
};

bool lex_decode_id(const std::string &text, std::string &out);
bool lex_decode_int(const std::string &text, i64 low, i64 high, i64 &out);
int lex_decode_flag(const std::string &text);
bool lex_decode_deps(const std::string &text, std::vector<std::string> &out);
ParseResult lex_parse_line(const std::string &line);

Task dom_clone(const Task &task);
Task dom_build_task(const std::map<std::string, std::string> &values);
Task dom_apply_update(const Task &task, const std::map<std::string, std::string> &values);

class Registry {
public:
    Task *get(const std::string &ident);
    const Task *get(const std::string &ident) const;
    Task &require(const std::string &ident);
    void insert(const Task &task);
    void replace(const Task &task);
    std::pair<Task, int> remove(const std::string &ident);
    std::vector<Task> all_tasks() const;
    std::vector<std::string> missing_deps(const std::vector<std::string> &deps) const;
    void clear();
private:
    std::map<std::string, Task> tasks_;
};

bool reg_creates_cycle(const std::vector<Task> &tasks, const std::string &ident,
                       const std::vector<std::string> &deps);

class Journal {
public:
    Journal();
    int version() const;
    bool can_record() const;
    int record(const std::vector<Task> &tasks);
    std::vector<Task> restore(int target) const;
private:
    std::vector<std::vector<Task>> snapshots_;
};

Plan srch_plan_pending(const std::vector<Task> &tasks);
std::vector<std::string> srch_filter(const std::vector<Task> &tasks,
                                     const std::map<std::string, std::string> &values);

Stats met_stats(const std::vector<Task> &tasks);
std::string met_format_plan(const Plan &plan);
std::string met_format_filter(const std::vector<std::string> &ids);
std::string met_report(const std::vector<Task> &tasks, const Plan &plan, int version);

class Engine {
public:
    explicit Engine(Registry &registry);
    Task add(const std::map<std::string, std::string> &values);
    Task update(const std::map<std::string, std::string> &values);
    std::pair<Task, int> remove(const std::map<std::string, std::string> &values);
    Plan schedule() const;
    std::vector<std::string> filter(const std::map<std::string, std::string> &values) const;
    std::string report(int version) const;
    int rollback(int target, Journal &journal);
    Registry &registry();
private:
    void check_refs(const std::vector<std::string> &deps) const;
    Registry &registry_;
};

}  // namespace engine
