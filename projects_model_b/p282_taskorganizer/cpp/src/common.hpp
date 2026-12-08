#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };

struct CliError {
    std::string code;
    Status status;
    explicit CliError(const std::string &value, Status kind = Status::BadArg)
        : code(value), status(kind) {}
};

using Args = std::map<std::string, std::string>;

struct Line {
    std::string command;
    Args args;
};

struct Task {
    std::string id;
    int pri = 0;
    int start = 0;
    int dur = 0;
    int done = 0;
};

struct Counts {
    int total = 0;
    int pending = 0;
    int done = 0;
};

struct Registry {
    std::unordered_map<std::string, Task> tasks;
    void add(const Task &task);
    Task &get(const std::string &id);
    Task remove(const std::string &id);
    const Task *find_conflict(const Task &candidate, const std::string &exclude = "") const;
    Registry clone() const;
    Counts counters() const;
};

void reg_store(Registry &registry, const Task &task);
Task &reg_lookup(Registry &registry, const std::string &id);
Task reg_erase(Registry &registry, const std::string &id);
const Task *reg_conflict(const Registry &registry, const Task &candidate, const std::string &exclude = "");
Registry reg_copy(const Registry &registry);
Counts reg_counts(const Registry &registry);

struct Journal {
    std::vector<std::pair<std::string, Registry>> snapshots;
    void record(const Registry &registry, const std::string &label);
    Registry rollback(int steps);
    std::size_t depth() const;
};

void jrn_append(Journal &journal, const Registry &registry, const std::string &label);
Registry jrn_revert(Journal &journal, int steps);
std::size_t jrn_depth(const Journal &journal);

struct Engine {
    Registry registry;
    Journal journal;
    Engine();
    std::string register_task(const Args &args);
    std::string update_task(const Args &args);
    std::string remove_task(const Args &args);
    std::string rollback(int steps);
};

Line lex_line(const std::string &line);
int lex_int(const std::string &value, int lo, int hi);
std::string lex_id(const std::string &value);
void lex_ensure(const Args &args, std::initializer_list<std::string> allowed,
                std::initializer_list<std::string> required = {});

Task dom_build(const Args &args, const Task *base);
int dom_score(const Task &task);
bool dom_overlaps(const Task &left, const Task &right);

std::vector<std::string> srch_filter(const Registry &registry, const Args &args);
std::vector<std::string> srch_leaderboard(const Registry &registry, const Args &args);
std::string met_task_line(const Task &task);
std::string met_report(const Registry &registry);
}  // namespace engine
