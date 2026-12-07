#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct LexError {
    std::string code;
};

struct OpsError {
    std::string code;
};

constexpr int kNameMax = 16;
constexpr int kDigitLimit = 18;
constexpr i64 kPriorityMin = 1;
constexpr i64 kPriorityMax = 5;
constexpr i64 kDurationMax = 60000;
constexpr i64 kJournalLimit = 64;

struct TestCase {
    std::string id;
    std::string suite;
    int priority = 0;
    i64 duration_ms = 0;
    std::string status = "PENDING";
    int attempts = 0;

    i64 score() const;
};

struct Registry {
    std::unordered_map<std::string, TestCase> cases;
    std::map<std::string, std::set<std::string>> suites;

    bool add(const TestCase &item);
    Status find(const std::string &id, TestCase &out) const;
    bool remove(const std::string &id, TestCase &out);
    std::size_t total() const;
    std::vector<std::string> suite_names() const;
    std::vector<TestCase> suite_cases(const std::string &suite) const;
    std::vector<TestCase> all_cases() const;
    std::map<std::string, TestCase> snapshot() const;
    void restore(const std::map<std::string, TestCase> &records);
    std::map<std::string, int> status_counts() const;
};

struct Journal {
    std::deque<std::map<std::string, TestCase>> states;
    i64 limit = kJournalLimit;

    explicit Journal(i64 capacity = kJournalLimit);
    void push(const std::map<std::string, TestCase> &snapshot);
    std::size_t length() const;
    bool empty() const;
    std::map<std::string, TestCase> rewind(i64 steps);
};

struct Filters {
    bool has_suite = false;
    bool has_status = false;
    bool has_priority = false;
    bool has_min = false;
    bool has_max = false;
    std::string suite;
    std::string status;
    int priority = 0;
    i64 min_duration = 0;
    i64 max_duration = 0;
};

struct SuiteRow {
    std::string name;
    int count = 0;
    i64 score = 0;
};

struct OperationEngine {
    Registry &registry;
    Journal &journal;

    OperationEngine(Registry &store, Journal &log);
    std::vector<std::string> create(const std::vector<std::string> &args);
    std::vector<std::string> update(const std::vector<std::string> &args);
    std::vector<std::string> remove(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);

private:
    TestCase require_case(const std::string &id) const;
};

std::vector<std::string> split_words(const std::string &line);
bool is_name(const std::string &token);
i64 decode_int(const std::string &token, i64 low, i64 high);
std::string decode_choice(const std::string &token, const std::vector<std::string> &allowed);
std::string decode_command(const std::string &token);

const std::vector<std::string> &status_words();
TestCase build_case(const std::string &id, const std::string &suite,
                    const std::string &priority_token, const std::string &duration_token);
TestCase restore_case(const TestCase &record);
std::string decode_status(const std::string &token);

Filters parse_filters(const std::vector<std::string> &tokens);
bool matches(const TestCase &item, const Filters &criteria);
std::vector<TestCase> filter_cases(const Registry &registry, const Filters &criteria);
std::vector<TestCase> run_plan(const std::vector<TestCase> &cases);
std::vector<SuiteRow> suite_ranking(const Registry &registry);

i64 mean(const std::vector<i64> &values);
i64 median(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, int pct);
i64 average_score(const std::vector<TestCase> &cases);
std::string format_summary(const std::string &suite, const std::vector<TestCase> &cases);
std::vector<std::string> format_report(const Registry &registry, const std::vector<SuiteRow> &ranking);

}  // namespace engine
