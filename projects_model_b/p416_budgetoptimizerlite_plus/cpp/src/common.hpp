#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 MAX_MONEY = 1000000000000LL;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, Syntax, Type };

class EngineError : public std::runtime_error {
public:
    Status status;
    explicit EngineError(Status code, const std::string &detail = "");
};

const char *statusCode(Status status);
using Fields = std::map<std::string, std::string>;

struct ParsedLine {
    std::string command;
    Fields fields;
};

struct Transaction {
    std::string kind;
    std::string category;
    i64 amount;
};

struct Plan {
    std::string id;
    i64 income;
    i64 goal;
    std::vector<Transaction> records;
};

struct Summary {
    i64 income;
    i64 expenses;
    i64 remaining;
    i64 savings;
    i64 goal;
    i64 progress;
    i64 utilization;
    std::string status;
    std::map<std::string, i64> categories;
};

Plan createPlan(const std::string &id, i64 income, i64 goal);
Transaction createTransaction(const std::string &kind, const std::string &category, i64 amount);
i64 savingsCredit(i64 remaining, i64 goal);
std::string classifyStatus(i64 income, i64 expenses, i64 goal, i64 credit);

class Repository {
public:
    bool add(Plan plan);
    Plan *get(const std::string &id);
    const Plan *get(const std::string &id) const;
    bool remove(const std::string &id);
    std::vector<const Plan *> allPlans() const;
    std::size_t count() const;
    i64 recordCount() const;
    i64 takeSequence();
    Repository snapshot() const;
    void restore(const Repository &state);
private:
    std::unordered_map<std::string, Plan> plans_;
    i64 nextSeq_ = 1;
};

struct JournalEntry {
    Repository snapshot;
    i64 revision;
    std::string label;
};

struct RollbackOutcome {
    int restored;
    i64 revision;
};

class JournalLog {
public:
    i64 capture(Repository snapshot, const std::string &label);
    std::size_t available() const;
    RollbackOutcome rollback(Repository &repository, int steps);
    i64 revision() const;
private:
    std::deque<JournalEntry> entries_;
    i64 revision_ = 0;
};

std::optional<ParsedLine> tokenizeLine(const std::string &line);
void requireFields(const Fields &fields, std::initializer_list<const char *> required,
                   std::initializer_list<const char *> optional = {});
i64 decodeInt(const Fields &fields, const std::string &key, i64 minimum = -MAX_MONEY,
              i64 maximum = MAX_MONEY);
i64 decodeIntDefault(const Fields &fields, const std::string &key, i64 minimum,
                     i64 maximum, i64 fallback);
std::string decodeId(const Fields &fields, const std::string &key = "id");
std::string decodeCategory(const Fields &fields, const std::string &key = "category");
std::string decodeEnum(const Fields &fields, const std::string &key,
                       std::initializer_list<const char *> choices);

Summary summarize(const Plan &plan);
i64 metricValue(const Plan &plan, const std::string &metric);
std::vector<std::string> reportLines(const Plan &plan);
std::vector<std::string> rankLines(const Repository &repository, const Fields &fields);

class OperationEngine {
public:
    Repository &repository;
    JournalLog &journal;
    OperationEngine(Repository &repositoryRef, JournalLog &journalRef);
    std::vector<std::string> registerPlan(const Fields &fields);
    std::vector<std::string> recordEntry(const Fields &fields);
    std::vector<std::string> updatePlan(const Fields &fields);
    std::vector<std::string> removePlan(const Fields &fields);
    std::vector<std::string> reportPlan(const Fields &fields);
    std::vector<std::string> rankPlans(const Fields &fields);
    std::vector<std::string> rollbackState(const Fields &fields);
private:
    Plan &lookup(const std::string &id);
};
} // namespace engine
