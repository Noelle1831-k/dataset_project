#ifndef TIMEPLAN_COMMON_HPP
#define TIMEPLAN_COMMON_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 DAY_MINUTES = 1440;
constexpr i64 MAX_DAY = 3650;
constexpr i64 MAX_MINUTES = 3660 * DAY_MINUTES;
constexpr int MAX_ID_LEN = 16;
constexpr int MAX_TITLE_LEN = 24;

constexpr const char *ERR_ARG = "ERR ARG";
constexpr const char *ERR_CMD = "ERR CMD";
constexpr const char *ERR_DUP = "ERR DUP";
constexpr const char *ERR_NOT_FOUND = "ERR NOTFOUND";
constexpr const char *ERR_CONFLICT = "ERR CONFLICT";
constexpr const char *ERR_RANGE = "ERR RANGE";
constexpr const char *ERR_SYNTAX = "ERR SYNTAX";

enum class Status { Open, Planned, Done };

struct Task {
    std::string id;
    std::string title;
    i64 priority = 0;
    i64 est = 0;
    i64 deadline = 0;
    i64 spent = 0;
    i64 start = 0;
    i64 length = 0;
};

struct FieldMap {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const { return values.count(key) > 0; }
    std::string get(const std::string &key, const std::string &fallback = "") const {
        auto it = values.find(key);
        return it == values.end() ? fallback : it->second;
    }
};

struct Query {
    bool has_status = false;
    bool has_priority = false;
    bool has_top = false;
    std::string status;
    i64 priority = 0;
    std::string sort_key = "id";
    std::string order = "asc";
    i64 top = 0;
};

struct Stats {
    i64 count = 0;
    i64 done = 0;
    i64 planned = 0;
    i64 open = 0;
    i64 total_est = 0;
    i64 total_spent = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 util = 0;
    i64 completion = 0;
    bool has_top = false;
    Task top;
};

std::vector<std::string> split_line(const std::string &line);
bool valid_name(const std::string &value, int limit);
bool parse_fields(const std::vector<std::string> &tokens, FieldMap &fields);
bool decode_int(const std::string &raw, i64 low, i64 high, i64 &out);
bool require_keys(const FieldMap &fields, const std::vector<std::string> &names);
bool unknown_keys(const FieldMap &fields, const std::vector<std::string> &allowed);

const char *status_name(Status status);
Status task_status(const Task &task);
i64 remaining(const Task &task);
i64 deadline_limit(const Task &task);

class Registry {
  public:
    bool add(const Task &task);
    Task *get(const std::string &id);
    bool remove(const std::string &id);
    std::vector<Task> all() const;
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &rows);
    i64 count_status(Status status) const;
    Task *find_conflict(const std::string &id, i64 start, i64 end);
  private:
    std::map<std::string, Task> tasks_;
    std::vector<std::string> order_;
};

class Journal {
  public:
    void capture(const std::vector<Task> &snapshot);
    bool rollback(i64 steps, Registry &registry, i64 &restored);
  private:
    std::deque<std::vector<Task>> entries_;
};

class OperationEngine {
  public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> handle_register(const FieldMap &fields);
    std::vector<std::string> handle_update(const FieldMap &fields);
    std::vector<std::string> handle_plan(const FieldMap &fields);
    std::vector<std::string> handle_log(const FieldMap &fields);
    std::vector<std::string> handle_remove(const FieldMap &fields);
    std::vector<std::string> handle_filter(const FieldMap &fields);
    std::vector<std::string> handle_rollback(const FieldMap &fields);
  private:
    Registry &registry_;
    Journal &journal_;
};

bool decode_filter(const FieldMap &fields, Query &query);
std::vector<Task> select(const std::vector<Task> &tasks, const Query &query);
std::string render_task(const Task &task);
Stats analyze(const Registry &registry);
std::vector<std::string> render(const Stats &stats);
} // namespace engine
#endif
