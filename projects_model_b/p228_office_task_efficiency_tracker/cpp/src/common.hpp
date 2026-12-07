#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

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
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Range,
    NotFound,
    Dup,
    State,
    Empty,
    Unknown
};

struct ParseError {
    Status code;
    explicit ParseError(Status value) : code(value) {}
};

const char* statusCode(Status value);

struct Field {
    std::string key;
    std::string value;
};

struct Command {
    std::string name;
    std::vector<Field> fields;
    bool has(const std::string& key) const;
    const std::string* find(const std::string& key) const;
};

struct Task {
    std::string tid;
    std::string cat;
    i64 est = 0;
    i64 due = 0;
    i64 spent = 0;
    i64 weighted = 0;
    i64 logs = 0;
    bool done = false;
    i64 doneAt = 0;
};

constexpr i64 kMaxInt = 100000;
constexpr i64 kFocusDefault = 8000;
constexpr i64 kTimeCap = 15000;
constexpr i64 kScoreCap = 10000;
constexpr i64 kLateStep = 500;
constexpr i64 kAlertFloor = 4000;
constexpr std::size_t kMaxIdLen = 16;

extern const char* const kCategories[5];

std::vector<std::string> splitWhitespace(const std::string& line);
bool isValidId(const std::string& text);
Command tokenizeLine(const std::string& line);
i64 parseInteger(const std::string& text, i64 low, i64 high);
const std::string& requireField(const Command& cmd, const std::string& key);
i64 requireInt(const Command& cmd, const std::string& key, i64 low, i64 high);
i64 optionalInt(const Command& cmd, const std::string& key, i64 low, i64 high,
                i64 fallback);
void rejectUnknown(const Command& cmd, const std::vector<std::string>& allowed);

Task makeTask(const std::string& tid, const std::string& cat, i64 est, i64 due);
void addTime(Task& task, i64 minutes, i64 focus);
i64 focusAvg(const Task& task);
i64 timeBps(const Task& task);
i64 dueBps(const Task& task);
i64 taskScore(const Task& task);
std::string categoryOf(const std::string& text);
std::string alertFor(const Task& task);

class Registry {
public:
    static constexpr std::size_t kCapacity = 4096;
    bool isFull() const;
    bool has(const std::string& tid) const;
    Task* find(const std::string& tid);
    const Task* find(const std::string& tid) const;
    bool add(const Task& task);
    bool remove(const std::string& tid);
    void restore(const std::string& tid, const Task& snapshot);
    std::vector<Task> all() const;
    std::size_t count() const;
    std::map<std::string, i64> categoryCounts() const;
    i64 inserted = 0;
    i64 removed = 0;
    i64 completed = 0;

private:
    std::unordered_map<std::string, Task> items_;
};

struct UndoRecord {
    std::string kind;
    std::string tid;
    Task snapshot;
    i64 previous = 0;
};

class JournalLog {
public:
    static constexpr std::size_t kCapacity = 4096;
    std::size_t size() const;
    bool isFull() const;
    i64 push(const std::string& kind, const std::string& tid,
             const Task& snapshot);
    i64 rollback(Registry& registry, i64 steps);
    i64 clock() const;
    i64 now = 0;

private:
    std::deque<UndoRecord> records_;
};

struct Outcome {
    bool ok = true;
    std::vector<std::string> lines;
};

Outcome failure(Status code);

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Outcome applyAdd(const Command& cmd);
    Outcome applyLog(const Command& cmd);
    Outcome applyDone(const Command& cmd);
    Outcome applyRemove(const Command& cmd);
    Outcome applyRollback(const Command& cmd);

private:
    void guard() const;
    Registry& registry_;
    JournalLog& journal_;
};

struct Selection {
    std::vector<Task> matched;
    std::vector<Task> shown;
};

Selection selectTasks(const Registry& registry, const Command& cmd);
Outcome runFilter(const Registry& registry, const Command& cmd);

std::string formatTask(const Task& task);
i64 meanOf(const std::vector<i64>& values);
i64 medianOf(const std::vector<i64>& sorted);
i64 percentileOf(const std::vector<i64>& sorted, i64 percent);
i64 utilizationBps(i64 planned, i64 spent);
Outcome runReport(const Registry& registry, const Command& cmd);

int runStream(std::istream& in, std::ostream& out);

}  // namespace engine

#endif
