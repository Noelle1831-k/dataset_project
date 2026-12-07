#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Exists };

class EngineError : public std::exception {
public:
    EngineError(Status status, std::string code, std::string detail = "")
        : status_(status), code_(std::move(code)), detail_(std::move(detail)) {}
    const char *what() const noexcept override { return code_.c_str(); }
    Status status() const { return status_; }
    const std::string &code() const { return code_; }
private:
    Status status_;
    std::string code_;
    std::string detail_;
};

struct Exercise {
    std::string exId;
    std::string muscle;
    int intensity;
    int equipment;
    std::vector<std::string> goals;
};

struct Entry {
    std::string exId;
    i64 minutes;
    i64 rpe;
    i64 load;
    std::string muscle;
};

struct User {
    std::string uid;
    std::string goal;
    int level = 1;
    int equipment = 0;
    i64 totalLoad = 0;
    i64 sessions = 0;
    std::vector<Entry> entries;
};

struct JournalEntry {
    std::string kind;
    std::string uid;
    bool hasBefore = false;
    User before;
};

std::vector<std::string> tokenizeLine(const std::string &line);
void requireArgc(const std::vector<std::string> &tokens, std::size_t expected,
                 const std::string &usage);
i64 decodeInt(const std::string &token, const std::string &label,
              bool hasLow = false, i64 low = 0, bool hasHigh = false, i64 high = 0);
std::string decodeUid(const std::string &token);
std::string decodeChoice(const std::string &token,
                         const std::vector<std::string> &allowed,
                         const std::string &label);
std::string upperText(const std::string &text);
bool lessText(const std::string &left, const std::string &right);

const std::vector<Exercise> &exerciseCatalog();
const Exercise *findExercise(const std::string &exId);
std::string validateGoal(const std::string &token);
int validateLevel(i64 value);
int validateEquipment(i64 value);
User buildUser(const std::string &uid, const std::string &goalToken,
               i64 level, i64 equipment);
int goalRank(const std::string &goal, const std::string &muscle);
i64 loadFor(const Exercise &exercise, i64 minutes, i64 rpe);

class UserRegistry {
public:
    void add(const User &user);
    void put(const User &user);
    User &get(const std::string &uid);
    const User &get(const std::string &uid) const;
    bool has(const std::string &uid) const;
    bool remove(const std::string &uid);
    std::size_t count() const;
    std::size_t catalogCount() const;
    std::vector<std::string> orderedUids() const;
    const std::map<std::string, User> &users() const;
private:
    std::map<std::string, User> users_;
};

class JournalLog {
public:
    void record(const std::string &kind, const std::string &uid, const User *before);
    std::size_t size() const;
    i64 rollback(UserRegistry &registry, i64 requested);
private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    std::vector<std::string> registerUser(const std::string &uidToken,
                                          const std::string &goalToken,
                                          const std::string &levelToken,
                                          const std::string &equipToken);
    std::vector<std::string> logWorkout(const std::string &uidToken,
                                        const std::string &exToken,
                                        const std::string &minuteToken,
                                        const std::string &rpeToken);
    std::vector<std::string> buildPlan(const std::string &uidToken);
    UserRegistry registry;
    JournalLog journal;
};

class MetricsCalculator {
public:
    std::vector<std::string> report(const UserRegistry &registry,
                                    const std::string &uidToken) const;
};

std::vector<std::string> filterCatalog(const std::string &goalToken,
                                      const std::string &levelToken,
                                      const std::string &equipToken);
std::vector<std::string> leaderboard(const UserRegistry &registry,
                                    const std::string &countToken);

constexpr i64 ALERT_LOAD = 600;

} // namespace engine
