#ifndef TASKMASTER_COMMON_HPP
#define TASKMASTER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Range, Limit, Syntax };

inline const char *statusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Range: return "RANGE";
        case Status::Limit: return "LIMIT";
        default: return "SYNTAX";
    }
}

struct EngineError {
    Status status;
    explicit EngineError(Status value) : status(value) {}
};

struct Task {
    i64 taskId = 0;
    i64 pri = 0;
    i64 duration = 0;
    i64 slot = 0;
    std::string status = "pending";
    std::string tag;
    std::string title;
    std::string line() const;
    std::string encode() const;
};

struct Tokenized {
    std::string verb;
    std::unordered_map<std::string, std::string> args;
};

struct Counts {
    i64 total = 0;
    i64 pending = 0;
    i64 done = 0;
    i64 duration = 0;
};

i64 parseUint(const std::string &raw, i64 low, i64 high);
std::string cleanWord(const std::string &raw, std::size_t limit);
std::string lowerAscii(const std::string &raw);
Tokenized tokenizeLine(const std::string &line);
void requireKeys(const std::unordered_map<std::string, std::string> &args,
                 const std::vector<std::string> &allowed,
                 std::size_t needed = 0);

Task buildTask(i64 taskId, const std::unordered_map<std::string, std::string> &args);
std::size_t applyUpdate(Task &task,
                        const std::unordered_map<std::string, std::string> &args);
Task decodeTask(const std::string &record);

class Repository {
public:
    std::map<i64, Task> tasks;
    i64 nextId = 1;
    std::size_t size() const;
    void insert(const Task &task);
    Task &get(i64 taskId);
    void remove(i64 taskId);
    Counts counts() const;
    std::string encodeState() const;
    void restoreState(const std::string &blob);
};

class Journal {
public:
    std::vector<std::string> snapshots;
    std::vector<std::string> events;
    explicit Journal(const std::string &initial);
    i64 revision() const;
    i64 record(const std::string &snapshot, const std::string &event);
    std::pair<std::string, i64> rollback(i64 steps);
};

class OperationEngine {
public:
    Repository &repo;
    Journal &journal;
    OperationEngine(Repository &repository, Journal &log);
    std::string add(const std::unordered_map<std::string, std::string> &args);
    std::string update(const std::unordered_map<std::string, std::string> &args);
    std::string remove(const std::unordered_map<std::string, std::string> &args);
    std::string rollback(const std::unordered_map<std::string, std::string> &args);
private:
    i64 record(const std::string &event);
};

std::string filterTasks(Repository &repo,
                        const std::unordered_map<std::string, std::string> &args);
std::string schedule(Repository &repo,
                    const std::unordered_map<std::string, std::string> &args);

struct ReportData {
    i64 tasks = 0;
    i64 pending = 0;
    i64 done = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 longTasks = 0;
    i64 load = 0;
    std::string alert = "normal";
};

class MetricsCalculator {
public:
    static ReportData calculate(Repository &repo);
    static std::string render(const ReportData &data);
};

} // namespace engine

#endif
