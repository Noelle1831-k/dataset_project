#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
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
using Fields = std::map<std::string, std::string>;
using Lines = std::vector<std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

class InputError : public std::runtime_error {
public:
    std::string code;
    InputError(std::string error_code, std::string detail)
        : std::runtime_error(detail), code(std::move(error_code)) {}
};

struct Request {
    std::string verb;
    Fields fields;
};

std::vector<std::string> tokenize(const std::string& raw);
Fields decode_fields(const std::vector<std::string>& tokens);
std::optional<i64> as_int(const Fields& fields, const std::string& key, i64 low,
                          i64 high, bool required = true);
std::optional<std::string> as_word(const Fields& fields, const std::string& key,
                                   bool required = true);
std::string as_choice(const Fields& fields, const std::string& key,
                      const std::vector<std::string>& choices);
std::string as_choice_default(const Fields& fields, const std::string& key,
                              const std::vector<std::string>& choices,
                              const std::string& fallback);
std::optional<Request> parse_line(const std::string& raw);

struct Config {
    i64 bpm = 120;
    i64 swing = 50;
    i64 quantize = 4;
    std::string render() const;
};

struct Pattern {
    std::string ident;
    std::string sound;
    i64 steps = 0;
    i64 default_velocity = 100;
    std::map<i64, i64> cells;

    void place(i64 step, i64 velocity);
    void clear(i64 step);
    i64 hits() const;
    i64 velocity_sum() const;
    i64 avg_velocity() const;
    i64 density() const;
    i64 energy(const Config& config) const;
    std::string inspect() const;
};

Pattern build_pattern(const std::string& ident, const std::string& sound, i64 steps,
                      i64 velocity);
i64 validated_step(const Pattern& pattern, i64 step);

struct Aggregate {
    i64 patterns = 0;
    i64 hits = 0;
    i64 velocity_sum = 0;
    i64 mutations = 0;
    i64 placements = 0;
};

class Registry {
public:
    void add(const Pattern& pattern);
    Pattern& get(const std::string& ident);
    bool has(const std::string& ident) const;
    std::vector<const Pattern*> all() const;
    std::vector<const Pattern*> sound(const std::string& name) const;
    void record_change();
    void record_placement();
    Aggregate aggregate() const;

private:
    std::map<std::string, Pattern> patterns_;
    std::map<std::string, std::vector<std::string>> by_sound_;
    i64 mutations_ = 0;
    i64 placements_ = 0;
};

struct Snapshot {
    Registry repo;
    Config config;
    std::string label;
};

class Journal {
public:
    void start(const Registry& repo, const Config& config);
    void record(const Registry& repo, const Config& config, const std::string& label);
    i64 depth() const;
    std::optional<Snapshot> rollback(i64 count);

private:
    std::optional<Snapshot> base_;
    std::vector<Snapshot> entries_;
};

class OperationEngine {
public:
    Registry repo;
    Config config;

    OperationEngine(const Registry& source, const Config& settings, Journal& history);
    Lines define(const Fields& fields);
    Lines place(const Fields& fields);
    Lines remove(const Fields& fields);
    Lines configure(const Fields& fields);
    Lines rollback(const Fields& fields);

private:
    Journal& journal_;
};

std::optional<i64> metric_score(const Pattern& pattern, const std::string& metric,
                                const Config& config);
std::vector<const Pattern*> rank_patterns(std::vector<const Pattern*> patterns,
                                         const std::string& metric, const Config& config);
std::vector<const Pattern*> select_top(std::vector<const Pattern*> patterns,
                                       const std::string& metric, i64 top,
                                       const Config& config);
std::vector<const Pattern*> filter_patterns(const Registry& repo, const Fields& fields,
                                            const Config& config);
std::string render_filter_row(const Pattern& pattern, const Config& config);

i64 median(std::vector<i64> values);
i64 percentile_nearest(std::vector<i64> values, i64 percent);
std::string build_summary(const Registry& repo, const Config& config);
Lines render_leaderboard(const std::vector<const Pattern*>& patterns,
                         const std::string& metric, const Config& config);
std::string render_inspection(const Pattern& pattern);

}  // namespace engine
