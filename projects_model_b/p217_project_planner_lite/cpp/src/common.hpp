#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int LEX_ARG_MAX = 8;
constexpr int LEX_CMD_MAX = 16;
constexpr int LEX_VALUE_MAX = 47;
constexpr int MAX_TASKS = 256;
constexpr int MAX_JOURNAL = 128;

struct CliError {
    std::string code;
};

struct Task {
    std::string id;
    std::string title;
    std::string status = "TODO";
    i64 prio = 0;
    i64 est = 0;
    i64 due = 0;
    i64 rev = 1;
};

struct Args {
    std::vector<std::pair<std::string, std::string>> pairs;
    bool has(const std::string &key) const;
    const std::string &get(const std::string &key) const;
};

struct ParsedLine {
    std::string cmd;
    Args args;
};

ParsedLine lex_parse(const std::string &line);
Args lex_collect(const Args &raw, std::initializer_list<const char *> allowed);
void lex_require(const Args &args, std::initializer_list<const char *> keys);
i64 lex_int(const std::string &raw, i64 lo, i64 hi);
std::string lex_id(const std::string &raw);
std::string lex_title(const std::string &raw);

i64 dom_score(const Task &task);
i64 dom_bonus(const std::string &status);
bool dom_is_status(const std::string &status);
bool dom_can_move(const std::string &src, const std::string &dst);
bool dom_is_late(const Task &task, i64 tick);
i64 dom_trunc_div(i64 total, i64 count);
Task dom_make_task(std::string id, std::string title, i64 prio, i64 est, i64 due);

class Registry {
  public:
    bool add(const Task &task);
    bool remove(const std::string &id);
    Task *get(const std::string &id);
    const Task *find(const std::string &id) const;
    int size() const;
    std::vector<std::string> ids() const;
    std::vector<Task> tasks() const;
    std::map<std::string, i64> counts() const;
    std::map<std::string, i64> effort() const;
    std::map<std::string, Task> snapshot() const;
    void restore(const std::map<std::string, Task> &snap);

  private:
    std::map<std::string, Task> items_;
};

struct Snapshot {
    i64 tick = 0;
    std::map<std::string, Task> tasks;
};

class Journal {
  public:
    void push(const Registry &registry, i64 tick);
    int size() const;
    bool rollback(Registry &registry, i64 count, i64 &restored, i64 &tick);

  private:
    std::deque<Snapshot> entries_;
};

bool srch_less(const Task &left, const Task &right);
std::vector<Task> srch_filter(std::vector<Task> tasks, const std::string *status,
                              const i64 *prio_min, const i64 *due_max);
std::vector<Task> srch_topk(std::vector<Task> tasks, i64 k);

struct ScoreStats {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 low = 0;
    i64 high = 0;
};

ScoreStats met_scores(const std::vector<Task> &tasks);
std::vector<std::string> met_report(const Registry &registry, i64 tick);

class Planner {
  public:
    Planner(Registry &registry, Journal &journal);
    std::vector<std::string> dispatch(const std::string &cmd, const Args &args);

  private:
    std::vector<std::string> op_add(const Args &args);
    std::vector<std::string> op_update(const Args &args);
    std::vector<std::string> op_move(const Args &args);
    std::vector<std::string> op_remove(const Args &args);
    std::vector<std::string> op_tick(const Args &args);
    std::vector<std::string> op_filter(const Args &args);
    std::vector<std::string> op_inspect(const Args &args);
    std::vector<std::string> op_leaderboard(const Args &args);
    std::vector<std::string> op_report(const Args &args);
    std::vector<std::string> op_rollback(const Args &args);
    i64 count_late() const;

    Registry &reg_;
    Journal &jrn_;
    i64 tick_ = 0;
};

}  // namespace engine
