#ifndef BUDGET_OPTIMIZER_COMMON_HPP
#define BUDGET_OPTIMIZER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    Status status;
    std::string code;
    EngineError(Status s, std::string c) : status(s), code(std::move(c)) {}
};

[[noreturn]] void fail(Status status, const std::string& code);

struct User {
    std::string id;
    std::string name;
    i64 income = 0;
    i64 savings = 0;
    std::string status;
    std::map<std::string, i64> budgets;
    std::map<std::string, i64> spends;
};

struct Registry {
    std::unordered_map<std::string, User> users;
    void add(const User& user);
    User& get(const std::string& uid);
    bool has(const std::string& uid) const;
    User snapshot(const std::string& uid) const;
    void restore(const std::string& uid, const User& user);
    i64 totalSpent(const User& user) const;
    i64 totalLimit(const User& user) const;
};

struct RollbackResult {
    User snapshot;
    int remaining = 0;
};

struct Journal {
    std::unordered_map<std::string, std::vector<User>> history;
    void push(const std::string& uid, const User& snapshot);
    int depth(const std::string& uid) const;
    RollbackResult rollback(const std::string& uid, int steps);
};

struct BudgetArgs {
    std::string uid;
    std::string category;
    i64 limit = 0;
};

struct SpendArgs {
    std::string uid;
    std::string category;
    i64 amount = 0;
};

struct RollbackArgs {
    std::string uid;
    int steps = 0;
};

struct FilterQuery {
    std::string category;
    i64 minimum = 0;
    i64 maximum = 0;
    std::string sort;
    std::string order;
};

struct TopQuery {
    int count = 0;
    bool hasCategory = false;
    std::string category;
};

struct Report {
    i64 income = 0;
    i64 spent = 0;
    i64 remaining = 0;
    i64 target = 0;
    i64 utilization = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p95 = 0;
    int over = 0;
    std::string status;
};

std::string trim(const std::string& raw);
std::vector<std::string> splitLine(const std::string& line);
std::map<std::string, std::string> parsePairs(const std::vector<std::string>& tokens,
                                              std::size_t start);
std::string word(const std::string& raw, std::size_t low, std::size_t high);
i64 parseIntStrict(const std::string& raw, i64 low, i64 high);
std::string upperAscii(const std::string& raw);
void checkKeys(const std::map<std::string, std::string>& pairs,
               const std::vector<std::string>& required,
               const std::vector<std::string>& optional);

User buildUser(const std::map<std::string, std::string>& pairs);
BudgetArgs validateBudget(const std::map<std::string, std::string>& pairs);
SpendArgs validateSpend(const std::map<std::string, std::string>& pairs);
RollbackArgs validateRollback(const std::map<std::string, std::string>& pairs);
FilterQuery validateFilter(const std::map<std::string, std::string>& pairs);
TopQuery validateTop(const std::map<std::string, std::string>& pairs);
std::string category(const std::string& raw);

struct Engine {
    Registry& registry;
    Journal& journal;
    std::string registerUser(const std::map<std::string, std::string>& pairs);
    std::string budget(const std::map<std::string, std::string>& pairs);
    std::string spend(const std::map<std::string, std::string>& pairs);
    std::string rollback(const std::map<std::string, std::string>& pairs);
};

std::string envelopeState(i64 spent, i64 limit);

std::vector<std::string> filterUsers(const Registry& registry,
                                     const std::map<std::string, std::string>& pairs);
std::vector<std::string> rankUsers(const Registry& registry,
                                   const std::map<std::string, std::string>& pairs);

i64 percentile(const std::vector<i64>& values, int percent);
Report calculate(const Registry& registry, const User& user);
std::string renderReport(const std::string& uid, const Report& report);

std::vector<std::string> dispatch(Engine& engine, const std::string& command,
                                  const std::vector<std::string>& tokens);
int run(std::istream& input, std::ostream& output);

}  // namespace engine

#endif
