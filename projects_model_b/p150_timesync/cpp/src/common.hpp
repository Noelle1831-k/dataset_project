#ifndef TIMESYNC_COMMON_HPP
#define TIMESYNC_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int ID_LENGTH = 16;
constexpr int TITLE_LENGTH = 24;
constexpr int DAY_MINUTES = 1440;
constexpr int MIN_PRIORITY = 1;
constexpr int MAX_PRIORITY = 5;
constexpr int MIN_DURATION = 1;
constexpr int MAX_DURATION = 240;

enum class Status {
    Ok,
    Syntax,
    BadArg,
    NotFound,
    Exists,
    Range,
    Empty,
    Command,
    Internal
};

enum class TaskStatus { Open = 0, Done = 1 };

struct Task {
    std::string id;
    std::string title;
    int priority = 0;
    int duration = 0;
    int start = 0;
    TaskStatus status = TaskStatus::Open;
    int progress = 0;

    int endMinute() const;
};

struct SearchSpec {
    bool hasStatus = false;
    TaskStatus status = TaskStatus::Open;
    bool hasPriority = false;
    int priority = 0;
    bool hasMinPriority = false;
    int minPriority = 0;
    bool hasMaxPriority = false;
    int maxPriority = 0;
    bool hasMinScore = false;
    int minScore = 0;
    bool hasMaxScore = false;
    int maxScore = 0;
    bool hasStartFrom = false;
    int startFrom = 0;
    bool hasStartTo = false;
    int startTo = 0;
    bool hasTitle = false;
    std::string title;
};

struct MetricSummary {
    int count = 0;
    int open = 0;
    int done = 0;
    int totalDuration = 0;
    int meanScore = 0;
    int medianScore = 0;
    int p90Score = 0;
    int completionBp = 0;
};

class Lexer {
public:
    static std::vector<std::string> tokenize(const std::string &line);
    static bool parseInteger(const std::string &text, i64 &value);
    static bool validId(const std::string &text);
    static std::string canonicalId(const std::string &text);
    static bool validTitle(const std::string &text);
    static bool splitPair(const std::string &text, std::string &key, std::string &value);
    static std::string upper(std::string text);
    static std::string lower(std::string text);
};

bool validSlot(int duration, int start);
bool makeTask(const std::string &id, const std::string &title, int priority,
              int duration, int start, Task &out);
i64 scoreOf(const Task &task);
std::string statusName(TaskStatus status);
bool parseStatus(const std::string &text, TaskStatus &status);

class Registry {
public:
    bool add(const Task &task);
    Task *find(const std::string &id);
    const Task *find(const std::string &id) const;
    bool remove(const std::string &id);
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &saved);
    std::vector<Task> all() const;
    int size() const;
    int doneCount() const;
    int totalDuration() const;
    i64 totalScore() const;

private:
    std::vector<Task> tasks_;
};

class Journal {
public:
    void capture(const Registry &registry);
    int size() const;
    bool rollback(Registry &registry, i64 count);

private:
    std::vector<Registry> history_;
};

class Ops {
public:
    static Status create(Registry &registry, Journal &journal,
                         const std::vector<std::string> &args, std::string &line);
    static Status update(Registry &registry, Journal &journal,
                         const std::vector<std::string> &args, std::string &line);
    static Status remove(Registry &registry, Journal &journal,
                         const std::vector<std::string> &args, std::string &line);
    static Status rollback(Registry &registry, Journal &journal,
                           const std::vector<std::string> &args, std::string &line);
};

class Search {
public:
    static bool parseFilters(const std::vector<std::string> &args, SearchSpec &spec);
    static bool matches(const Task &task, const SearchSpec &spec);
    static std::vector<Task> filtered(const std::vector<Task> &tasks, const SearchSpec &spec);
    static std::vector<Task> leaderboard(std::vector<Task> tasks, int limit);
};

class Metrics {
public:
    static MetricSummary compute(const std::vector<Task> &tasks);
    static std::string renderReport(const MetricSummary &stats);
    static std::string taskRow(const Task &task);
    static std::vector<std::string> renderRows(const std::vector<Task> &tasks);
    static std::vector<std::string> renderLeaderboard(const std::vector<Task> &tasks);
};

} // namespace engine

#endif
