#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using ArgMap = std::unordered_map<std::string, std::string>;

constexpr i64 kCapacityPerDay = 480;
constexpr i64 kOverloadLimit = 600;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class TaskState { Pending, Done, Skipped };

struct Task {
    std::string tid;
    i64 day;
    i64 start;
    i64 dur;
    i64 pri;
    TaskState state;

    Task() : day(0), start(0), dur(0), pri(0), state(TaskState::Pending) {}
    Task(const std::string &id, i64 d, i64 s, i64 u, i64 p)
        : tid(id), day(d), start(s), dur(u), pri(p), state(TaskState::Pending) {}
};

struct LexResult {
    bool bad;
    std::string cmd;
    ArgMap args;
    LexResult() : bad(false) {}
};

struct PlanSlot {
    Task task;
    i64 at;
};

struct PlanResult {
    std::vector<PlanSlot> slots;
    i64 total;
    i64 finish;
    i64 score;
    PlanResult() : total(0), finish(0), score(0) {}
};

struct RankRow {
    i64 day;
    i64 score;
    i64 done;
    i64 total;
};

struct ReportStats {
    std::string scope;
    i64 count;
    i64 minutes;
    i64 done;
    i64 pending;
    i64 skipped;
    i64 util;
    i64 median;
    i64 p90;
    i64 eff;
    ReportStats() : count(0), minutes(0), done(0), pending(0), skipped(0),
                    util(0), median(0), p90(0), eff(0) {}
};

struct JournalEntry {
    std::string kind;
    std::string tid;
    bool had_before;
    Task before;
};

LexResult lex_line(const std::string &line);
std::vector<std::string> fail(const std::string &code);
bool decode_int(const std::string &text, i64 &out);
bool valid_id(const std::string &text);
bool has_arg(const ArgMap &args, const std::string &key);
const std::string *find_arg(const ArgMap &args, const std::string &key);
bool reject_unknown(const ArgMap &args, const std::vector<std::string> &allowed);
bool in_range(i64 value, i64 lo, i64 hi);
bool range_ok(const std::string &field, i64 value);
std::string state_name(TaskState state);
bool parse_state(const std::string &token, TaskState &out);
i64 task_end(const Task &task);
bool overlaps(const Task &a, const Task &b);

class Registry {
public:
    bool has(const std::string &tid) const;
    const Task *find(const std::string &tid) const;
    void insert(const Task &task);
    void replace(const Task &task);
    bool remove(const std::string &tid);
    std::vector<Task> all() const;
    std::vector<Task> day_tasks(i64 day) const;
    std::vector<i64> days() const;
    i64 day_load(i64 day) const;

private:
    std::unordered_map<std::string, Task> tasks_;
    std::vector<std::string> order_;
};

class Journal {
public:
    void record(const std::string &kind, const std::string &tid, bool had_before, const Task &before);
    std::size_t size() const;
    i64 rollback(Registry &registry, i64 requested);

private:
    std::deque<JournalEntry> entries_;
};

class Ops {
public:
    Ops(Registry &registry, Journal &journal);
    std::vector<std::string> add_task(const ArgMap &args) const;
    std::vector<std::string> update(const ArgMap &args) const;
    std::vector<std::string> remove(const ArgMap &args) const;

private:
    Registry &registry_;
    Journal &journal_;
    bool conflicts(const Task &candidate) const;
};

std::vector<Task> plan_order(const std::vector<Task> &tasks);
std::vector<Task> select_for_plan(const Registry &registry, i64 day, i64 limit);
PlanResult build_plan(const std::vector<Task> &tasks);
i64 task_score(const Task &task);
std::vector<RankRow> leaderboard(const Registry &registry, i64 limit, bool has_day, i64 day_filter);
std::vector<std::string> render_plan(i64 day, const PlanResult &plan);
std::vector<std::string> render_leaderboard(const std::vector<RankRow> &rows);

i64 lower_median(const std::vector<i64> &values);
i64 nearest_rank(const std::vector<i64> &values, i64 pct);
ReportStats build_report(const std::vector<Task> &tasks, const std::string &scope, i64 day_count);
std::string render_report(const ReportStats &stats);

}  // namespace engine

#endif
