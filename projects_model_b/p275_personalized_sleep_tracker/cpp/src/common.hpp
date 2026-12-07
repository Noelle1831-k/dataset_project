#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
constexpr int MIN_GOAL = 240;
constexpr int MAX_GOAL = 720;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtoError {
    std::string code;
    explicit ProtoError(const std::string &value) : code(value) {}
};

struct User {
    std::string uid;
    int bed = 0;
    int wake = 0;
    int goal = 0;
    int quality = 50;
    int caffeine = 0;
    int exercise = 0;
    int logs = 0;
    int lastDate = 0;
};

struct Log {
    std::string uid;
    int date = 0;
    int quality = 0;
    int caffeine = 0;
    int exercise = 0;
};

struct Parsed {
    std::string command;
    std::unordered_map<std::string, std::string> pairs;
    bool has(const std::string &key) const { return pairs.find(key) != pairs.end(); }
};

struct Snapshot {
    int version = 0;
    std::unordered_map<std::string, User> users;
    std::vector<Log> logs;
};

class Registry {
public:
    void addUser(const User &user);
    User *find(const std::string &uid);
    const User *find(const std::string &uid) const;
    bool removeUser(const std::string &uid);
    void addLog(const Log &entry);
    const std::unordered_map<std::string, User> &users() const { return users_; }
    int totalLogs() const { return static_cast<int>(logs_.size()); }
    int version() const { return version_; }
    int advance() { return ++version_; }
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
private:
    std::unordered_map<std::string, User> users_;
    std::vector<Log> logs_;
    int version_ = 0;
};

class Journal {
public:
    void capture(const Registry &registry);
    i64 rollback(Registry &registry, i64 steps);
    std::size_t depth() const { return snapshots_.size(); }
    bool hasVersion(int version) const;
    bool canRollback(const Registry &registry, i64 steps) const;
    std::size_t size() const { return snapshots_.size(); }
private:
    std::vector<Snapshot> snapshots_;
};

struct Engine {
    Registry registry;
    Journal journal;
};

Parsed lexParse(const std::string &line);
i64 lexDecodeInt(const std::string &text);
i64 lexRangeInt(const std::string &text, i64 low, i64 high);
void lexRequire(const Parsed &parsed, std::initializer_list<std::string> required,
                std::initializer_list<std::string> allowed);
std::string lexUser(const std::string &text);

int domDecodeHhmm(const std::string &text);
std::string domEncodeHhmm(int minute);
int domValidateDate(const std::string &text);
int domDuration(int bed, int wake);
int domHabit(int caffeine, int exercise);
int domScore(const User &user);
std::string domAdvice(const User &user);
User domUser(const std::string &uid, int bed, int wake, int goal);
Log domLog(const std::string &uid, int date, int quality, int caffeine, int exercise);

std::vector<std::string> opsRegister(Engine &engine, const Parsed &parsed);
std::vector<std::string> opsLog(Engine &engine, const Parsed &parsed);
std::vector<std::string> opsUpdate(Engine &engine, const Parsed &parsed);
std::vector<std::string> opsRemove(Engine &engine, const Parsed &parsed);
std::vector<std::string> opsRollback(Engine &engine, const Parsed &parsed);

std::vector<std::string> srchQuery(const Registry &registry, const Parsed &parsed);
std::vector<std::string> metReport(const Registry &registry, const Parsed &parsed);
}
