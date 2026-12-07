#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <limits>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <sstream>
#include <iostream>
#include <algorithm>

namespace engine {
using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
};

std::string upper_copy(std::string value);
std::string lower_copy(std::string value);
bool contains_key(const Args& args, const std::string& key);
void check_args(const Args& args, const std::vector<std::string>& allowed,
                const std::vector<std::string>& required);
bool tokenize(const std::string& line, std::string& command, Args& args);
i64 parse_integer(const std::string& value, i64 low, i64 high);
std::string parse_identifier(const std::string& value);
std::string parse_word(const std::string& value);
std::string parse_status(const std::string& value);

constexpr i64 MIN_SEVERITY = 1;
constexpr i64 MAX_SEVERITY = 5;
constexpr i64 MIN_CONFIDENCE = 0;
constexpr i64 MAX_CONFIDENCE = 10000;
constexpr i64 ALERT_THRESHOLD = 12000;

struct Threat {
    std::string ident;
    std::string category;
    i64 severity = 0;
    i64 confidence = 0;
    std::string source;
    std::string status = "OPEN";
    i64 score() const;
    bool alert() const;
};

Threat build_threat(const Args& args);
Threat with_update(const Threat& threat, const std::string& field, const std::string& value);
std::string canonical_row(const Threat& threat);

struct Registry {
    std::map<std::string, Threat> records;
    i64 revision = 0;
    void add(const Threat& threat);
    const Threat& get(const std::string& ident) const;
    void replace(const Threat& threat);
    void remove(const std::string& ident);
    Registry clone() const;
    std::vector<Threat> ordered() const;
    void restore(const Registry& snapshot);
};

struct Aggregates {
    i64 total = 0;
    i64 open = 0;
    i64 mitigated = 0;
    i64 ignored = 0;
    i64 alerts = 0;
};

Aggregates count_records(const Registry& registry);

struct JournalLog {
    std::vector<Registry> snapshots;
    void record(const Registry& registry);
    i64 rollback(Registry& registry, i64 steps);
    std::size_t depth() const;
};

std::vector<Threat> apply_filter(const Registry& registry, const Args& args);
std::vector<Threat> leaderboard(const Registry& registry, const Args& args, i64& limit);

struct ScoreStats {
    i64 mean = 0;
    i64 median = 0;
    i64 p95 = 0;
    i64 maximum = 0;
    i64 minimum = 0;
};

ScoreStats summarize(const std::vector<i64>& values);
std::string render_report(const Registry& registry);

std::vector<std::string> dispatch(Registry& registry, JournalLog& journal,
                                  const std::string& command, const Args& args);
}  // namespace engine
