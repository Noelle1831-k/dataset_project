#ifndef SOCIALSKILL_COMMON_HPP
#define SOCIALSKILL_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
};

constexpr i64 DEFAULT_GOAL = 100;
constexpr i64 MAX_TOTAL = 1000;
constexpr i64 BASIS = 10000;

struct User {
    std::string uid;
    std::string name;
    std::string focus;
    std::map<std::string, i64> points;
    std::map<std::string, i64> goals;
};

using Snapshot = std::map<std::string, User>;

struct PairArgs {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const;
    const std::string &at(const std::string &key) const;
};

struct WeakSkill {
    std::string skill;
    i64 pct;
};

const std::vector<std::string> &skills();
User createUser(const std::string &uid, const std::string &name, const std::string &focus);
User cloneUser(const User &user);
i64 skillPct(i64 points, i64 goal);
i64 totalPoints(const User &user);
i64 totalGoal(const User &user);
std::string levelFor(i64 total);
WeakSkill weakestSkill(const User &user);

class Registry {
public:
    bool has(const std::string &uid) const;
    User &get(const std::string &uid);
    const User &at(const std::string &uid) const;
    void add(const User &user);
    std::vector<const User *> allUsers() const;
    i64 count() const;
    i64 totalPoints() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &saved);
private:
    std::map<std::string, User> users_;
    i64 mutations_ = 0;
};

class JournalLog {
public:
    void capture(const Registry &registry);
    i64 depth() const;
    i64 rollback(Registry &registry, i64 steps);
private:
    std::deque<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> registerMember(const PairArgs &args);
    std::vector<std::string> practice(const PairArgs &args);
    std::vector<std::string> goal(const PairArgs &args);
    std::vector<std::string> rollback(const PairArgs &args);
    Registry &registry;
private:
    JournalLog &journal_;
};

std::vector<std::string> tokenize(const std::string &line);
PairArgs parsePairs(const std::vector<std::string> &tokens,
                    const std::vector<std::string> &required,
                    const std::vector<std::string> &optional = {});
i64 parseInt(const std::string &raw);
std::string validId(const std::string &raw);
std::string validName(const std::string &raw);

std::vector<std::string> leaderboard(const Registry &registry, const std::string &skill, i64 limit);
i64 compatibility(const User &left, const User &right);
std::vector<std::string> matchPeer(const Registry &registry, const std::string &uid);

std::vector<std::string> renderReport(const Registry &registry, const std::string &uid);

}  // namespace engine

#endif
