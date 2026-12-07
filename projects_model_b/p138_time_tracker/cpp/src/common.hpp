#pragma once

#include <algorithm>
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

enum class Status {
    Ok = 0,
    Syntax,
    Duplicate,
    NotFound,
    State,
    Range,
    Unknown,
    Empty
};

struct Task {
    std::string id;
    std::string name;
    std::string category;
    i64 budget = 0;
    i64 alertAt = 0;
    i64 actual = 0;
    int sessions = 0;
    bool running = false;
    i64 started = -1;
};

struct LexLine {
    std::vector<std::string> tokens;
};

namespace lex {
inline constexpr std::size_t kMaxTokens = 7;
inline constexpr std::size_t kMaxTokenLength = 30;
inline constexpr std::size_t kMaxIdLength = 16;
inline constexpr std::size_t kMaxNameLength = 24;
inline constexpr std::size_t kMaxCategoryLength = 16;
inline constexpr i64 kMaxMinute = 1000000;
inline constexpr i64 kMaxBudget = 1000000;
inline constexpr i64 kMaxRollback = 10000;
inline constexpr i64 kMaxLeaderboard = 1000;

bool splitLine(const std::string& raw, LexLine& out);
bool parseUInt(const std::string& token, i64 limit, i64& out);
bool validId(const std::string& token);
bool validCategory(const std::string& token);
bool validName(const std::string& token);
bool isUppercaseCommand(const std::string& token);
}  // namespace lex

namespace dom {
constexpr int kMaxTasks = 512;
Task makeTask(const std::string& id, const std::string& name,
              const std::string& category, i64 budget, i64 alertAt);
bool validRegistration(const std::string& id, const std::string& name,
                       const std::string& category, i64 budget, i64 alertAt);
bool isAlerting(const Task& task);
const char* statusOf(const Task& task);
}  // namespace dom

class Registry {
public:
    int count() const;
    bool has(const std::string& id) const;
    Task* get(const std::string& id);
    const Task* get(const std::string& id) const;
    bool add(const Task& task);
    bool remove(const std::string& id);
    std::vector<Task> allTasks() const;
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task>& snapshot);
    int activeCount() const;
    int alertCount() const;

private:
    std::unordered_map<std::string, Task> items_;
};

struct RewindResult {
    int applied = 0;
    bool hasTarget = false;
    std::vector<Task> target;
};

class Journal {
public:
    void record(std::vector<Task> snapshot);
    RewindResult rewind(int requested);
    int size() const;
    void clear();

private:
    std::vector<std::vector<Task>> entries_;
};

namespace srch {
std::vector<Task> filterCategory(const std::vector<Task>& tasks,
                                 const std::string& selector);
std::vector<Task> rankTasks(const std::vector<Task>& tasks);
std::vector<Task> topTasks(const std::vector<Task>& tasks, int limit);
int scanAlerts(const std::vector<Task>& tasks);
}  // namespace srch

namespace met {
i64 utilizationBp(i64 actual, i64 budget);
i64 medianValue(const std::vector<i64>& values);
i64 percentile90(const std::vector<i64>& values);
std::string errorTag(Status status);
std::string reportLine(const Task& task);
std::string summaryLine(const std::vector<Task>& tasks);
std::string rankLine(int position, const Task& task);
std::string leaderboardHeader(const std::string& selector, int shown);
}  // namespace met

struct OpResult {
    Status status = Status::Ok;
    std::vector<std::string> lines;
    bool stop = false;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    OpResult handle(const std::string& command,
                    const std::vector<std::string>& args);

private:
    Registry& registry_;
    Journal& journal_;

    OpResult error(Status status) const;
    void record();
    OpResult cmdRegister(const std::vector<std::string>& args);
    OpResult cmdStart(const std::vector<std::string>& args);
    OpResult cmdStop(const std::vector<std::string>& args);
    OpResult cmdRemove(const std::vector<std::string>& args);
    OpResult cmdRollback(const std::vector<std::string>& args);
    OpResult cmdReport(const std::vector<std::string>& args);
    OpResult cmdLeaderboard(const std::vector<std::string>& args);
};

}  // namespace engine
