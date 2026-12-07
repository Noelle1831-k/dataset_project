#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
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
using Tokens = std::vector<std::string>;
using Params = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, Syntax, Unknown, Duplicate, NotFound, Empty };
std::string status_text(Status status);

class ProtocolError {
public:
    explicit ProtocolError(Status value) : status(value) {}
    Status status;
};

struct Series {
    std::string ident;
    std::string metric;
    i64 baseline = 0;
    i64 threshold = 1;
    std::string mode = "BOTH";
    std::vector<i64> values;
    i64 alerts = 0;
    i64 total = 0;
    i64 low = 0;
    i64 high = 0;
    i64 latest = 0;
    i64 score = 0;
    bool has_samples() const { return !values.empty(); }
};

class Lexer {
public:
    static Tokens tokenize(const std::string& line);
    static i64 parse_int(const std::string& token, i64 low = -1000000000LL, i64 high = 1000000000LL);
    static bool valid_name(const std::string& token);
    static Params collect(const Tokens& tokens);
    static std::pair<std::string, Tokens> command(const std::string& line);
};

Series make_series(const std::string& ident, const std::string& metric, i64 baseline, i64 threshold, const std::string& mode);
std::string parse_mode(const std::string& token);
i64 deviation(i64 value, i64 baseline, const std::string& mode);
i64 score_bps(i64 value, i64 baseline, i64 threshold, const std::string& mode);
std::string status_of(i64 score);
i64 absorb_sample(Series& series, i64 value);

class Registry {
public:
    void add(const Series& series);
    Series& get(const std::string& ident);
    const Series& get(const std::string& ident) const;
    Series remove(const std::string& ident);
    std::vector<Series> all() const;
    i64 metric_count(const std::string& metric) const;
    void retag(Series& series, const std::string& metric);
    std::size_t size() const;
    std::map<std::string, Series> snapshot() const;
    void restore(const std::map<std::string, Series>& state);
private:
    std::unordered_map<std::string, Series> items_;
    std::unordered_map<std::string, i64> metrics_;
};

class JournalLog {
public:
    void record(const Registry& registry, const std::string& action);
    std::size_t depth() const;
    std::string last_action() const;
    std::pair<i64, i64> rollback(Registry& registry, i64 steps);
private:
    std::vector<std::map<std::string, Series>> snapshots_;
    std::vector<std::string> actions_;
};

class SearchEngine {
public:
    static std::vector<std::string> filter(const Registry& registry, const Tokens& tokens);
    static bool matches(const Series& series, const std::string& metric, const std::string& status, i64 min_score);
};

class MetricsCalculator {
public:
    static i64 signed_divide(i64 total, i64 count);
    static i64 lower_median(const std::vector<i64>& values);
    static std::vector<std::string> report(const Registry& registry, const Tokens& tokens);
};

class OperationEngine {
public:
    std::vector<std::string> register_series(const Tokens& tokens);
    std::vector<std::string> sample(const Tokens& tokens);
    std::vector<std::string> update(const Tokens& tokens);
    std::vector<std::string> remove_series(const Tokens& tokens);
    std::vector<std::string> rollback(const Tokens& tokens);
    Registry& registry() { return registry_; }
private:
    Registry registry_;
    JournalLog journal_;
};

int run(std::istream& input, std::ostream& output);
std::pair<std::vector<std::string>, bool> dispatch(OperationEngine& engine, const std::string& command, const Tokens& tokens);
} // namespace engine
