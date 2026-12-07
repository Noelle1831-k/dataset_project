#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Syntax, Exists, Unknown };

struct Skill {
    std::string sid;
    std::string name;
    std::string sport;
    i64 level = 0;
    i64 target = 0;
    i64 reps = 0;
    i64 sessions = 0;
    i64 best = 0;
    i64 last = 0;
};

using State = std::unordered_map<std::string, Skill>;

struct FilterSpec {
    std::optional<std::string> sport;
    std::optional<i64> level;
    std::optional<i64> minimum;
    std::string order = "mastery";
};

std::vector<std::string> tokenize(const std::string &line);
bool split_kv(const std::vector<std::string> &tokens, std::unordered_map<std::string, std::string> &out);
bool parse_int(const std::string &text, i64 &out);
bool bounded_int(const std::string &text, i64 low, i64 high, i64 &out);
bool valid_atom(const std::string &text);
std::pair<std::string, std::vector<std::string>> decode_command(const std::string &line);
std::string trim(const std::string &text);

bool build_skill(const std::string &sid, const std::string &name, const std::string &sport, i64 level, i64 target, Skill &out);
bool valid_level(i64 value);
bool valid_target(i64 value);

class Registry {
public:
    void add(const Skill &record);
    Skill *find(const std::string &sid);
    const Skill *find(const std::string &sid) const;
    bool remove(const std::string &sid);
    std::vector<Skill> all() const;
    std::size_t count() const;
    State snapshot() const;
    void restore(const State &state);
private:
    std::unordered_map<std::string, Skill> items_;
};

class Journal {
public:
    void record(const State &state);
    bool undo(i64 steps, State &out);
    std::size_t size() const;
    bool empty() const;
    const State *peek() const;
private:
    std::vector<State> states_;
};

class OperationEngine {
public:
    std::vector<std::string> register_skill(const std::vector<std::string> &tokens);
    std::vector<std::string> log_skill(const std::vector<std::string> &tokens);
    std::vector<std::string> update_skill(const std::vector<std::string> &tokens);
    std::vector<std::string> remove_skill(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);
    Registry &registry() { return registry_; }
    const Registry &registry() const { return registry_; }
private:
    Registry registry_;
    Journal journal_;
};

i64 mastery_bp(const Skill &record);
struct Stats { i64 mean = 0; i64 median = 0; i64 minimum = 0; i64 maximum = 0; };
Stats aggregate(const std::vector<i64> &values);
std::string summary_line(const std::vector<i64> &values);
std::vector<std::string> render_filter(const std::vector<Skill> &rows);
std::vector<std::string> render_board(const std::vector<Skill> &rows);

void filter_records(const std::vector<Skill> &records, const FilterSpec &spec, std::vector<Skill> &out);
void leaderboard_records(const std::vector<Skill> &records, i64 limit, std::vector<Skill> &out);
std::vector<std::string> render_filtered(const std::vector<Skill> &records, const FilterSpec &spec);
std::vector<std::string> render_leaderboard(const std::vector<Skill> &records, i64 limit);
}
