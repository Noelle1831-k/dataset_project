#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <initializer_list>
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
constexpr i64 MAX_DICE = 6;
constexpr i64 MAX_SIDES = 12;
constexpr i64 MAX_SEED = 9999;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Range,
    State,
    Unknown,
    Syntax
};

struct ParseFailure {
    explicit ParseFailure(Status value) : code(value) {}
    Status code;
};

struct Config {
    std::string tower;
    i64 dice = 0;
    i64 sides = 0;
    i64 seed = 0;
};

struct Roll {
    i64 roll_id = 0;
    std::string player;
    i64 player_id = 0;
    std::vector<i64> values;
    i64 total = 0;
    i64 best = 0;
    bool perfect = false;
};

struct Fields {
    std::vector<std::pair<std::string, std::string>> items;

    std::size_t size() const { return items.size(); }
    const std::string *get(const std::string &key) const {
        for (const auto &item : items) {
            if (item.first == key) {
                return &item.second;
            }
        }
        return nullptr;
    }
    bool only(std::initializer_list<std::string> keys) const {
        if (items.size() != keys.size()) {
            return false;
        }
        for (const auto &key : keys) {
            if (get(key) == nullptr) {
                return false;
            }
        }
        return true;
    }
    bool subset(std::initializer_list<std::string> keys) const {
        for (const auto &item : items) {
            bool found = false;
            for (const auto &key : keys) {
                if (item.first == key) {
                    found = true;
                }
            }
            if (!found) {
                return false;
            }
        }
        return true;
    }
};

struct ParsedLine {
    std::string command;
    Fields fields;
};

ParsedLine lex_parse_line(const std::string &line);
i64 lex_decode_int(const std::string &text, i64 low, i64 high);
std::string lex_decode_name(const std::string &text, std::size_t limit = 24);
std::string lex_status_name(Status status);

Config dom_make_config(const std::string &tower, i64 dice, i64 sides, i64 seed);
Roll dom_build_roll(const Config &config, i64 roll_id, const std::string &player,
                    i64 player_id, i64 sequence);
std::string dom_csv(const Roll &roll);
bool dom_valid_face(i64 face, i64 sides);

struct Registry {
    Config config;
    bool ready = false;
    std::unordered_map<i64, Roll> rolls;
    std::vector<i64> ordered;
    std::unordered_map<std::string, i64> players;
    i64 next_player = 1;
    i64 total_sum = 0;

    void reset(const Config &next);
    i64 player_id(const std::string &name);
    void add(const Roll &roll);
    const Roll *get(i64 roll_id) const;
    std::size_t active_count() const;
    std::vector<Roll> all_rolls() const;
    std::pair<i64, i64> restore(const std::vector<i64> &ordered_ids,
                                const std::unordered_map<std::string, i64> &player_map,
                                i64 next, i64 sequence, i64 next_roll);
};

struct Snapshot {
    std::vector<i64> ordered;
    std::unordered_map<std::string, i64> players;
    i64 next_player = 1;
    i64 sequence = 0;
    i64 next_roll = 1;
};

struct Replay {
    i64 removed = 0;
    i64 sequence = 0;
    i64 next_roll = 1;
};

class Journal {
public:
    void clear();
    std::size_t record(const Registry &registry, i64 sequence, i64 next_roll);
    Replay rollback(i64 count, Registry &registry);
    std::size_t depth() const;

private:
    std::deque<Snapshot> snapshots_;
};

bool srch_contains_face(const Roll &roll, i64 face);
bool srch_accepts(const Roll &roll, const std::string *player, i64 minimum,
                  i64 maximum, const i64 *face);
std::vector<Roll> srch_filter(const std::vector<Roll> &rolls,
                              const std::string *player, i64 minimum,
                              i64 maximum, const i64 *face);
std::vector<Roll> srch_rank(const std::vector<Roll> &rolls, i64 top);

struct Stats {
    i64 count = 0;
    i64 sum = 0;
    i64 mean_bp = 0;
    i64 median = 0;
    i64 maximum = 0;
    i64 perfect = 0;
};

Stats met_compute(const std::vector<Roll> &rolls);
i64 met_median(std::vector<i64> values);
std::string met_stats_line(const Stats &stats);

class OperationEngine {
public:
    OperationEngine();
    std::string op_init(const Fields &fields);
    std::string op_roll(const Fields &fields);
    std::string op_inspect(const Fields &fields);
    std::string op_filter(const Fields &fields);
    std::string op_leaderboard(const Fields &fields);
    std::string op_undo(const Fields &fields);
    std::string op_stats(const Fields &fields);

private:
    void require_state() const;
    Registry registry_;
    Journal journal_;
    i64 sequence_ = 0;
    i64 next_roll_ = 1;
};

std::string dispatch_command(OperationEngine &engine, const std::string &command,
                             const Fields &fields);

}  // namespace engine
