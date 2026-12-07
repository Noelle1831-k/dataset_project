#pragma once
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
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class TaskState { Planned, Done, Skipped };

constexpr int MIN_PRIORITY = 1;
constexpr int MAX_PRIORITY = 5;
constexpr int MIN_START = 0;
constexpr int MAX_START = 1439;
constexpr int MIN_DURATION = 1;
constexpr int MAX_DURATION = 480;
constexpr i64 MAX_NUMBER = 1000000000LL;

struct Pairs {
    std::vector<std::pair<std::string, std::string>> items;

    bool has(const std::string &key) const;
    const std::string *find(const std::string &key) const;
    std::size_t size() const;
};

struct Task {
    std::string id;
    std::string title;
    int priority = 0;
    int start = 0;
    int duration = 0;
    TaskState status = TaskState::Planned;
};

struct TaskOutcome {
    std::optional<Task> task;
    std::string error;
};

struct Registry {
    std::unordered_map<std::string, Task> tasks;
    i64 revision = 0;
};

struct Snapshot {
    std::vector<Task> tasks;
    i64 revision = 0;
};

struct Journal {
    std::deque<Snapshot> snapshots;
};

struct Engine {
    Registry registry;
    Journal journal;
    std::vector<std::string> handle(const std::string &command,
                                    const Pairs &pairs);
};

std::vector<std::string> splitTokens(const std::string &line);
bool parsePairs(const std::vector<std::string> &tokens, Pairs &pairs);
bool parseUint(const std::string &text, i64 &value);
bool validToken(const std::string &text, std::size_t limit);

TaskOutcome buildTask(const Pairs &pairs);
TaskOutcome updateTask(const Task &task, const Pairs &pairs);
bool overlaps(const Task &first, const Task &second);
bool stateFrom(const std::string &text, TaskState &state);
std::string stateName(TaskState state);
std::string formatTask(const Task &task);

Task *findTask(Registry &registry, const std::string &id);
void registerTask(Registry &registry, const Task &task);
void replaceTask(Registry &registry, const Task &task);
bool deleteTask(Registry &registry, const std::string &id);
std::vector<Task> allTasks(const Registry &registry);
Snapshot snapshotRegistry(const Registry &registry);
void restoreRegistry(Registry &registry, const Snapshot &snapshot);
const Task *findConflict(const Registry &registry, const Task &candidate,
                         const std::string &excludeId);
std::map<TaskState, int> statusCounts(const Registry &registry);
i64 plannedCount(const Registry &registry);

void captureSnapshot(Journal &journal, const Registry &registry);
bool replayRollback(Journal &journal, Registry &registry, i64 steps);
std::size_t journalDepth(const Journal &journal);

std::vector<std::string> runFilter(const std::vector<Task> &tasks,
                                   const Pairs &pairs);
std::vector<std::string> runReport(const std::vector<Task> &tasks,
                                   const Pairs &pairs);
i64 basisPoints(i64 numerator, i64 denominator);
std::size_t percentileIndex(std::size_t total, int percent);

}  // namespace engine
