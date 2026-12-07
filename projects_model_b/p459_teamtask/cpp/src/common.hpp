#ifndef TEAMTASK_COMMON_HPP
#define TEAMTASK_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>
namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };
struct Task {
    std::string taskId;
    std::string owner;
    i64 priority = 0;
    i64 points = 0;
    i64 due = 0;
    std::string status = "TODO";
};
struct Snapshot { std::map<std::string, Task> rows; };
struct RankRow { std::string owner; i64 doneCount = 0; i64 donePoints = 0; };
struct Summary {
    std::string member;
    i64 tasks = 0;
    i64 open = 0;
    i64 done = 0;
    i64 points = 0;
    i64 donePoints = 0;
    i64 completion = 0;
    i64 median = 0;
    i64 p90 = 0;
};
std::vector<std::string> lexTokenize(const std::string &line);
bool lexInteger(const std::string &token, i64 &value);
bool lexBounded(const std::string &token, i64 low, i64 high, i64 &value, std::string &error);
bool lexIdentifier(const std::string &token);
bool lexAssignment(const std::string &token, std::string &key, std::string &value);
bool domValidStatus(const std::string &status);
bool domValidTransition(const std::string &current, const std::string &target);
Task domBuildTask(const std::string &taskId, const std::string &owner, i64 priority, i64 points, i64 due);
std::string domRenderTask(const Task &task);
class Registry {
public:
    bool exists(const std::string &taskId) const;
    Task *fetch(const std::string &taskId);
    void insert(const Task &task);
    bool remove(const std::string &taskId);
    std::vector<Task> allTasks() const;
    std::vector<Task> ownerTasks(const std::string &owner) const;
    std::vector<std::string> owners() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
    size_t count() const;
private:
    std::map<std::string, Task> tasks_;
};
class Journal {
public:
    void record(const Snapshot &snapshot);
    bool empty() const;
    size_t size() const;
    bool rewind(int count, int &actual, Snapshot &target);
private:
    std::vector<Snapshot> snapshots_;
};
class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> create(const std::vector<std::string> &args);
    std::vector<std::string> update(const std::vector<std::string> &args);
    std::vector<std::string> remove(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);
private:
    Registry &registry_;
    Journal &journal_;
};
std::vector<Task> srchFilter(std::vector<Task> tasks, const std::string &status, i64 minPriority);
std::vector<RankRow> srchLeaderboard(const std::vector<Task> &tasks, i64 limit);
Summary metDashboard(const std::vector<Task> &tasks, const std::string &owner);
std::string metDashboardLine(const Summary &summary);
std::string metRankLine(i64 position, const RankRow &row);
std::string metCountLine(i64 count);
}
#endif
