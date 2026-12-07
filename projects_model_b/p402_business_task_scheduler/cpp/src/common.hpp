#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <deque>

namespace engine {

using i64 = long long;
constexpr int MAX_LINE = 240;
constexpr int MIN_PRIORITY = 1;
constexpr int MAX_PRIORITY = 5;
constexpr int MIN_EFFORT = 15;
constexpr int MAX_EFFORT = 480;
constexpr int MIN_DUE = 1;
constexpr int MAX_DUE = 365;

enum class Status { Ok, BadArg, Range, NotFound, Duplicate, Empty, Syntax };

struct Token {
    std::string key;
    std::string raw;
};

struct Lexed {
    std::string command;
    std::vector<Token> tokens;
    std::string error;
};

struct Task {
    std::string id;
    std::string owner;
    int priority = 1;
    int effort = 15;
    int due = 1;
    int progress = 0;
    std::string statusName() const;
    bool invariants() const;
};

struct TaskSnapshot {
    std::string id;
    std::string owner;
    int priority = 1;
    int effort = 15;
    int due = 1;
    int progress = 0;
};

using State = std::unordered_map<std::string, TaskSnapshot>;

class Registry {
public:
    std::unordered_map<std::string, Task> tasks;
    std::map<std::string, std::set<std::string>> owners;
    bool add(const Task &task);
    Task *find(const std::string &taskId);
    const Task *find(const std::string &taskId) const;
    std::vector<Task> all() const;
    const std::set<std::string> &ownerIds(const std::string &owner) const;
    std::vector<std::string> ownerNames() const;
    std::map<std::string, int> countStatus() const;
    State snapshot() const;
    void restore(const State &state);
    void reindex(const std::string &taskId, const std::string &oldOwner);
    std::size_t revision() const;
};

struct JournalEntry {
    int sequence = 0;
    std::string action;
    State state;
};

class JournalLog {
public:
    std::deque<JournalEntry> entries;
    void record(const std::string &action, const Registry &registry);
    std::size_t depth() const;
    Status undo(int steps, Registry &registry, int &revision);
    std::string lastAction() const;
};

struct Operation {
    Status status = Status::Ok;
    std::string line;
};

class OperationEngine {
public:
    Registry &registry;
    JournalLog &journal;
    OperationEngine(Registry &registryRef, JournalLog &journalRef);
    Operation registerTask(const std::map<std::string, std::string> &values);
    Operation updateTask(const std::map<std::string, std::string> &values);
    Operation assignTask(const std::map<std::string, std::string> &values);
    Operation advance(const std::map<std::string, std::string> &values);
};

struct LinesResult {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

std::string trim(const std::string &text);
bool isIdChar(char ch);
bool validWord(const std::string &raw, int limit);
Lexed decodeLine(const std::string &line);
std::map<std::string, std::string> tokenMap(const std::vector<Token> &tokens);
bool parseInteger(const std::string &raw, i64 low, i64 high, i64 &value);
bool parseId(const std::string &raw, int limit, std::string &value);
bool parseOwner(const std::string &raw, std::string &value);
bool parseStatus(const std::string &raw, std::string &value);
Status requireKeys(const std::map<std::string, std::string> &values,
                   const std::vector<std::string> &required,
                   const std::vector<std::string> &allowed);
std::string errorCode(Status status);

Task makeTask(const std::string &id, const std::string &owner, int priority,
              int effort, int due);
bool updateFields(const Task &task, const std::map<std::string, i64> &changes, Task &out);
bool validChanges(const std::map<std::string, i64> &changes);

LinesResult filterTasks(const Registry &registry,
                        const std::map<std::string, std::string> &values);
std::string taskLine(const Task &task);
std::vector<std::string> leaderboard(const Registry &registry, int top);

}  // namespace engine
