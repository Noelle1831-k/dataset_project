#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using TokenMap = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    std::string code;
};

struct Target {
    std::string id;
    std::string zone;
    i64 threat = 0;
    i64 stealth = 0;
    i64 bounty = 0;
    std::string status = "ACTIVE";
};

struct ParsedLine {
    std::string cmd;
    TokenMap fields;
};

struct JournalEntry {
    std::string ident;
    std::string op;
    bool has_before = false;
    Target before;
    bool has_after = false;
    Target after;
};

class Registry {
    std::unordered_map<std::string, Target> items_;
    i64 registered_total_ = 0;
public:
    i64 count() const;
    bool has(const std::string& id) const;
    const Target* get(const std::string& id) const;
    void put(const Target& target);
    void add(const Target& target);
    Target remove(const std::string& id, bool& found);
    std::vector<Target> all() const;
    std::unordered_map<std::string, Target> snapshot() const;
};

class Journal {
    std::deque<JournalEntry> entries_;
    std::size_t capacity_;
public:
    explicit Journal(std::size_t capacity = 1000);
    std::size_t depth() const;
    void record(const std::string& ident, const std::string& op, const Target* before, const Target* after);
    std::vector<JournalEntry> take(std::size_t steps);
};

class OperationEngine {
public:
    Registry registry;
    Journal journal;
    std::vector<std::string> register_target(const TokenMap& tokens);
    std::vector<std::string> update(const TokenMap& tokens);
    std::vector<std::string> remove_target(const TokenMap& tokens);
    std::vector<std::string> rollback(const TokenMap& tokens);
};

ParsedLine parse_line(const std::string& line);
i64 parse_uint(const std::string& text, i64 low, i64 high);
i64 parse_signed(const std::string& text, i64 low, i64 high);
std::string parse_id(const std::string& text);
std::string parse_zone(const std::string& text);
std::string parse_choice(const std::string& text, const std::vector<std::string>& choices);
void validate_keys(const TokenMap& tokens, const std::vector<std::string>& required,
                   const std::vector<std::string>& allowed);
std::string to_upper(std::string text);

Target make_target(const std::string& id, const std::string& zone, i64 threat,
                   i64 stealth, i64 bounty, const std::string& status = "ACTIVE");
void check_invariants(const Target& target);
Target apply_patch(const Target& target, i64 threat_delta, i64 stealth_delta,
                   i64 bounty_delta, const std::string* status);
std::string canonical(const Target& target);

std::vector<std::string> run_filter(const std::vector<Target>& targets, const TokenMap& tokens);
std::vector<std::string> run_leaderboard(const std::vector<Target>& targets, const TokenMap& tokens);

struct Metrics {
    i64 total = 0, active = 0, neutralized = 0, evaded = 0;
    i64 avg_threat = 0, median_threat = 0, p90_threat = 0, avg_bounty = 0;
    i64 outliers = 0, journal = 0;
    std::string top_threat = "-";
    std::string top_bounty = "-";
};
Metrics compute_metrics(const std::vector<Target>& targets, i64 journal_depth);
std::string format_report(const Metrics& metrics);
std::vector<std::string> run_report(const std::vector<Target>& targets, i64 journal_depth);
} // namespace engine
