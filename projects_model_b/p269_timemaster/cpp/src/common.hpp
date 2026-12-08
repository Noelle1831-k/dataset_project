#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    std::string code;
    explicit Fault(std::string value) : code(std::move(value)) {}
};

struct Command {
    std::string verb;
    std::unordered_map<std::string, std::string> args;
};

i64 decodeInt(const std::string &text);
Command parseLine(const std::string &raw);
bool hasKey(const std::unordered_map<std::string, std::string> &args,
            const std::string &key);
std::string getArg(const std::unordered_map<std::string, std::string> &args,
                   const std::string &key, const std::string &fallback);
void requireKeys(const std::unordered_map<std::string, std::string> &args,
                 std::initializer_list<const char *> allowed,
                 std::initializer_list<const char *> required = {});

struct Task {
    std::string tid;
    std::string name;
    i64 duration = 0;
    i64 priority = 0;
    i64 deadline = 0;
    i64 progress = 0;
    i64 seq = 0;

    std::string status() const;
    i64 score() const;
    i64 effectiveDeadline() const;
    Task copy() const;
};

Task makeTask(const std::string &tid, const std::string &name, i64 duration,
              i64 priority, i64 deadline, i64 seq);

struct Totals {
    i64 pending = 0;
    i64 active = 0;
    i64 done = 0;
    i64 planned = 0;
    i64 used = 0;
};

class Registry {
public:
    void reset(i64 budgetValue);
    bool initialized() const;
    i64 budget() const;
    i64 seq() const;
    void advanceSeq();
    Task *find(const std::string &tid);
    void add(const Task &task);
    int remove(Task *task);
    void insert(int index, const Task &task);
    Totals totals() const;
    std::vector<Task *> byStatus(const std::string &status);
    std::size_t count() const;
    const std::vector<Task> &all() const;

private:
    i64 budget_ = 0;
    bool initialized_ = false;
    i64 seq_ = 0;
    std::vector<Task> tasks_;
};

class JournalLog {
public:
    struct Entry {
        std::string kind;
        std::string tid;
        i64 previous = 0;
        int index = -1;
        Task task;
    };

    void clear();
    std::size_t length() const;
    void recordAdd(const std::string &tid);
    void recordProgress(const std::string &tid, i64 previous);
    void recordRemove(const Task &task, int index);
    void rollback(Registry &registry, i64 steps);

private:
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string init(const std::unordered_map<std::string, std::string> &args);
    std::string add(const std::unordered_map<std::string, std::string> &args);
    std::string progress(const std::unordered_map<std::string, std::string> &args);
    std::string remove(const std::unordered_map<std::string, std::string> &args);
    std::string rollback(const std::unordered_map<std::string, std::string> &args);
    Registry &registry();

private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<std::string> filterTasks(Registry &registry,
    const std::unordered_map<std::string, std::string> &args);
std::vector<std::string> computeReport(Registry &registry);

}  // namespace engine
