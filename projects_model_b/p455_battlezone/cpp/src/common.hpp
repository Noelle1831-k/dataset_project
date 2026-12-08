#pragma once
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Tank {
    std::string ident;
    std::string kind;
    i64 x = 0;
    i64 y = 0;
    i64 hp = 0;
    i64 max_hp = 0;
    i64 power = 0;
    i64 speed = 0;
    bool alive = true;
    i64 kills = 0;
    i64 shots = 0;
    i64 score = 0;
};

struct RegistryState {
    i64 size = 0;
    i64 turn = 0;
    std::map<std::string, Tank> tanks;
};

struct Args {
    std::map<std::string, std::string> values;
    std::string error;
};

std::vector<std::string> split_line(const std::string &raw);
Args decode_args(const std::vector<std::string> &tokens,
                 const std::vector<std::string> &allowed,
                 const std::vector<std::string> &required);
bool parse_int(const std::string &text, i64 low, i64 high, i64 &out);
std::optional<std::string> parse_ident(const std::string &text);
std::optional<std::string> parse_kind(const std::string &text);
bool parse_bool(const std::string &text, bool &out);

Tank build_tank(const std::string &ident, const std::string &kind, i64 x, i64 y);
std::string render_tank(const Tank &tank);
bool invariant_ok(const Tank &tank, i64 arena_size);

class Registry {
public:
    void reset(i64 size);
    bool ready() const;
    void add(const Tank &tank);
    Tank *get(const std::string &ident);
    const Tank *get(const std::string &ident) const;
    std::vector<const Tank *> all() const;
    std::vector<const Tank *> alive() const;
    i64 count() const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);
    void advance();
    i64 size() const;
    i64 turn() const;
private:
    bool ready_ = false;
    i64 size_ = 0;
    i64 turn_ = 0;
    std::map<std::string, Tank> tanks_;
};

class Journal {
public:
    void clear();
    i64 depth() const;
    void record(const RegistryState &state);
    std::optional<RegistryState> peek(i64 steps) const;
    bool rewind(i64 steps, RegistryState &out);
    i64 capacity() const;
private:
    std::deque<RegistryState> frames_;
};

std::vector<const Tank *> filter_tanks(const std::vector<const Tank *> &tanks,
                                       const std::optional<std::string> &kind,
                                       bool alive_only);
std::vector<const Tank *> rank_tanks(const std::vector<const Tank *> &tanks, i64 top);
i64 range_between(const Tank &left, const Tank &right);

i64 median(std::vector<i64> values);
std::vector<std::string> summary_lines(const Registry &repo);
std::vector<std::string> ranking_lines(const std::vector<const Tank *> &rows);

class OperationEngine {
public:
    std::vector<std::string> execute(const std::string &command,
                                     const std::vector<std::string> &tokens);
private:
    std::vector<std::string> apply_init(const std::vector<std::string> &tokens);
    std::vector<std::string> apply_register(const std::vector<std::string> &tokens);
    std::vector<std::string> apply_move(const std::vector<std::string> &tokens);
    std::vector<std::string> apply_fire(const std::vector<std::string> &tokens);
    std::vector<std::string> apply_filter(const std::vector<std::string> &tokens);
    std::vector<std::string> apply_undo(const std::vector<std::string> &tokens);
    std::vector<std::string> apply_report(const std::vector<std::string> &tokens);
    Registry repo_;
    Journal journal_;
};
} // namespace engine
