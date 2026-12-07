#ifndef PROJECT_ALLOCATOR_COMMON_HPP
#define PROJECT_ALLOCATOR_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Project {
    i64 budget = 0;
    i64 deadline = 0;
    i64 elapsed = 0;
    i64 spent = 0;
};

struct Role {
    std::string name;
    i64 skill = 0;
    i64 rate = 0;
    i64 worked = 0;
};

struct Task {
    std::string tid;
    std::string role;
    i64 effort = 0;
    i64 priority = 0;
    std::string dep;
    i64 remaining = 0;
    bool done = false;
    i64 done_at = -1;
};

struct State {
    bool has_project = false;
    Project project;
    std::map<std::string, Role> roles;
    std::map<std::string, Task> tasks;
};

struct Counts {
    i64 total = 0;
    i64 done = 0;
    i64 blocked = 0;
    i64 late = 0;
    i64 active = 0;
};

// lexer.cpp
std::vector<std::string> lex_tokenize(const std::string &raw);
std::string lex_command(const std::vector<std::string> &tokens);
bool lex_valid_name(const std::string &text, size_t limit = 16);
bool lex_parse_int(const std::string &text, i64 low, i64 high, i64 &out);
bool lex_collect_args(const std::vector<std::string> &tokens,
                      const std::set<std::string> &allowed,
                      std::map<std::string, std::string> &out);
bool lex_require(const std::map<std::string, std::string> &args,
                 const std::vector<std::string> &required);

// domain.cpp
Project dom_project(i64 budget, i64 deadline);
Role dom_role(const std::string &name, i64 skill, i64 rate);
Task dom_task(const std::string &tid, const std::string &role, i64 effort,
              i64 priority, const std::string &dep);
std::string dom_task_status(const Task &task, const std::map<std::string, Task> &tasks,
                            i64 elapsed, i64 deadline);
bool dom_dependency_ready(const Task &task, const std::map<std::string, Task> &tasks);
bool dom_valid_status(const std::string &value);

// registry.cpp
class Registry {
public:
    State state;
    bool has_project() const;
    void reset(const Project &project);
    void replace(const State &next);
    Role *role(const std::string &name);
    Task *task(const std::string &tid);
    void add_role(const Role &entity);
    void add_task(const Task &entity);
    Counts counts() const;
};

// journal.cpp
class Journal {
public:
    explicit Journal(size_t limit = 1000);
    size_t depth() const;
    void capture(const State &state);
    bool can_restore(i64 steps) const;
    State restore(i64 steps);
private:
    std::vector<State> snapshots_;
    size_t limit_;
};

// search.cpp
bool srch_matches(const State &state, const Task &task, const std::string &status,
                  const std::string &role, const std::string &tid, i64 min_priority,
                  i64 effort_min, i64 effort_max);
std::vector<Task> srch_filter(const State &state, const std::string &status,
                              const std::string &role, const std::string &tid,
                              i64 min_priority, i64 effort_min, i64 effort_max,
                              const std::string &sort_key);
std::string srch_render(const State &state, const Task &task);

// metrics.cpp
i64 met_mean(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
i64 met_percentile(const std::vector<i64> &values, i64 percent);
i64 met_outliers(const std::vector<i64> &values);
std::vector<std::string> met_report(const State &state);

// ops.cpp
class OperationEngine {
public:
    Registry registry;
    Journal journal;
    std::vector<std::string> init(const std::vector<std::string> &tokens);
    std::vector<std::string> role(const std::vector<std::string> &tokens);
    std::vector<std::string> assign(const std::vector<std::string> &tokens);
    std::vector<std::string> advance(const std::vector<std::string> &tokens);
    std::vector<std::string> undo(const std::vector<std::string> &tokens);
    std::vector<std::string> filter(const std::vector<std::string> &tokens);
    std::vector<std::string> report(const std::vector<std::string> &tokens);
private:
    void run_tick(State &state, i64 tick_number);
};

// main.cpp
std::vector<std::string> route(OperationEngine &engine, const std::string &command,
                               const std::vector<std::string> &tokens);
int run_stream(std::istream &input, std::ostream &output);
} // namespace engine

#endif
