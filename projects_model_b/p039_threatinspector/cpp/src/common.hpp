#pragma once

#include <algorithm>
#include <cctype>
#include <cinttypes>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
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

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    Range,
    Capacity,
    Invalid
};

class EngineError : public std::exception {
public:
    explicit EngineError(std::string code) : code_(std::move(code)) {}
    const std::string &code() const noexcept { return code_; }
    const char *what() const noexcept override { return code_.c_str(); }

private:
    std::string code_;
};

struct ParsedLine {
    bool blank = true;
    std::string command;
    std::map<std::string, std::string> args;
};

struct ThreatRecord {
    std::string id;
    std::string name;
    std::string kind;
    i64 score = 0;
    std::string verdict;
};

const std::vector<std::string> &kind_values();
const std::vector<std::string> &verdict_values();
const char *status_name(Status status);
std::string upper_copy(const std::string &text);
i64 decode_int(const std::string &raw);
ParsedLine parse_line(const std::string &line);
void require_keys(const std::map<std::string, std::string> &args,
                  const std::vector<std::string> &allowed,
                  const std::vector<std::string> &required);
i64 optional_int(const std::map<std::string, std::string> &args,
                 const std::string &key, i64 fallback);
void enforce_arity(const std::string &command,
                   const std::map<std::string, std::string> &args);

bool valid_id(const std::string &value);
bool valid_name(const std::string &value);
std::string normalize_enum(const std::string &raw,
                           const std::vector<std::string> &allowed,
                           const std::string &code);
std::string risk_band(i64 score);
std::string action_for(const std::string &verdict);
bool is_alert(const ThreatRecord &record);
ThreatRecord build_record(const std::string &id, const std::string &name,
                          const std::string &kind, i64 score,
                          const std::string &verdict);

struct Registry {
    std::unordered_map<std::string, ThreatRecord> records;
    std::map<std::string, i64> kind_counts;
    std::map<std::string, i64> verdict_counts;
    i64 alerts = 0;

    Registry();
    std::size_t size() const;
    bool contains(const std::string &id) const;
    const ThreatRecord *get(const std::string &id) const;
    Status insert(const ThreatRecord &record);
    Status replace(const ThreatRecord &record);
    Status remove(const std::string &id);
    std::vector<ThreatRecord> ordered() const;
    std::vector<ThreatRecord> snapshot() const;
    void restore(const std::vector<ThreatRecord> &records);

private:
    void adjust(const ThreatRecord &record, i64 delta);
};

struct Journal {
    std::vector<std::vector<ThreatRecord>> snapshots;
    i64 mutations = 0;
    i64 rollbacks = 0;
    i64 restored = 0;

    void capture(const std::vector<ThreatRecord> &records);
    std::size_t depth() const;
    Status rollback(Registry &registry, i64 steps);
};

class OperationEngine {
public:
    Registry registry;
    Journal journal;

    std::vector<std::string> handle_register(
        const std::map<std::string, std::string> &args);
    std::vector<std::string> handle_update(
        const std::map<std::string, std::string> &args);
    std::vector<std::string> handle_remove(
        const std::map<std::string, std::string> &args);
    std::vector<std::string> handle_rollback(
        const std::map<std::string, std::string> &args);

private:
    void capture();
};

std::vector<std::string> filter_records(
    const Registry &registry, const std::map<std::string, std::string> &args);
std::vector<std::string> leaderboard(
    const Registry &registry, const std::map<std::string, std::string> &args);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry &registry);
    std::vector<std::string> render() const;
    i64 mean(const std::vector<i64> &values) const;
    i64 median(const std::vector<i64> &values) const;
    i64 percentile90(const std::vector<i64> &values) const;

private:
    const Registry &registry_;
    std::vector<i64> scores() const;
};

}  // namespace engine
