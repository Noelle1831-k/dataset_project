#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

const std::string STATUS_OPEN = "OPEN";
const std::string STATUS_HOLD = "HOLD";
const std::string STATUS_DONE = "DONE";
constexpr i64 STALL_LIMIT = 25;
constexpr i64 MAX_PROGRESS = 100;
constexpr i64 MAX_BUDGET = 100000000;
constexpr i64 MAX_DUE = 100000;
constexpr i64 MAX_TASKS = 100000;

struct Project {
    std::string pid;
    std::string title;
    std::string owner;
    std::string status;
    i64 progress = 0;
    i64 budget = 0;
    i64 due = 0;
    i64 tasks = 0;
};

struct Outcome {
    std::string error;
    std::vector<std::string> lines;
    bool ok() const { return error.empty(); }
};

struct Parsed {
    bool blank = false;
    std::string verb;
    std::map<std::string, std::string> args;
    std::string error;
};

i64 risk_of(const Project &project);
std::string render_project(const Project &project);
bool status_valid(const std::string &value);
bool is_stalled(const Project &project);
Project build_project(const std::string &pid, const std::string &title,
                      const std::string &owner, i64 budget, i64 due);

Parsed lex_line(const std::string &line);
bool parse_int(const std::string &text, i64 low, i64 high, i64 &out);
bool parse_word(const std::string &text, std::size_t max_len, std::string &out);
std::string require_keys(const std::map<std::string, std::string> &args,
                         const std::vector<std::string> &required,
                         const std::vector<std::string> &optional = {});

class Registry {
public:
    void add(const Project &project);
    Project *get(const std::string &pid);
    const Project *get(const std::string &pid) const;
    bool remove(const std::string &pid);
    bool contains(const std::string &pid) const;
    std::size_t size() const;
    std::vector<Project> all_projects() const;
    std::vector<Project> clone_state() const;
    void restore(const std::vector<Project> &state);
    std::map<std::string, i64> status_counts() const;

private:
    std::unordered_map<std::string, Project> items_;
};

class JournalLog {
public:
    void record(const std::string &verb, const std::string &pid,
                const std::vector<Project> &state);
    std::size_t depth() const;
    Status rollback(int count, std::vector<Project> &state);

private:
    struct Entry {
        std::string verb;
        std::string pid;
        std::vector<Project> state;
    };
    std::deque<Entry> entries_;
};

Outcome apply_register(Registry &registry, JournalLog &journal,
                       const std::map<std::string, std::string> &args);
Outcome apply_update(Registry &registry, JournalLog &journal,
                     const std::map<std::string, std::string> &args);
Outcome apply_remove(Registry &registry, JournalLog &journal,
                     const std::map<std::string, std::string> &args);
Outcome apply_rollback(Registry &registry, JournalLog &journal,
                       const std::map<std::string, std::string> &args);
Outcome apply_filter(const Registry &registry,
                     const std::map<std::string, std::string> &args);
std::vector<std::string> build_report(const Registry &registry);

}  // namespace engine
