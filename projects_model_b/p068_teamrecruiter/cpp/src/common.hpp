#ifndef TEAMRECRUITER_COMMON_HPP
#define TEAMRECRUITER_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };
constexpr i64 MIN_AGE = 16;
constexpr i64 MAX_AGE = 40;
constexpr i64 MIN_RATING = 1;
constexpr i64 MAX_RATING = 99;
constexpr i64 MAX_FEE = 1000000;
constexpr i64 MAX_BUDGET = 100000000;
constexpr i64 MAX_SLOTS = 50;
constexpr i64 MAX_JOURNAL_STEPS = 1000;
const std::string ROLE_ANY = "ANY";

struct Player {
    std::string id;
    std::string name;
    std::string role;
    i64 age = 0;
    i64 skill = 0;
    i64 potential = 0;
    i64 fee = 0;
    i64 score = 0;
};
using Pairs = std::map<std::string, std::string>;

struct ParsedCommand {
    Status status = Status::Empty;
    std::string command;
    Pairs pairs;
    std::string error;
};

struct IntResult {
    bool ok = false;
    i64 value = 0;
    std::string error;
};

ParsedCommand parse_request(const std::string& line);
bool identifier_ok(const std::string& text);
bool parse_integer(const std::string& text, i64& value);
IntResult decode_int(const Pairs& pairs, const std::string& key, i64 low, i64 high);
IntResult decode_optional_int(const Pairs& pairs, const std::string& key, i64 low,
                              i64 high, i64 fallback);
std::string reject_unknown(const Pairs& pairs, const std::vector<std::string>& allowed);
std::string has_only_keys(const Pairs& pairs, const std::vector<std::string>& keys);
std::string normalise_role(std::string text);
i64 age_factor(i64 age);
i64 overall_score(const Player& player);
Player create_player(const std::string& id, const std::string& name,
                     const std::string& role, i64 age, i64 skill,
                     i64 potential, i64 fee);
bool role_ok(const std::string& role);
bool rating_ok(i64 value);

class Registry {
public:
    void clear();
    size_t count() const;
    Player* find(const std::string& player_id);
    const Player* find(const std::string& player_id) const;
    bool add(const Player& player);
    std::optional<Player> remove(const std::string& player_id);
    std::vector<Player> all() const;
    std::vector<Player> snapshot() const;
    void restore(const std::vector<Player>& players);
    i64 total_skill() const;
    std::map<std::string, i64> role_counts() const;
private:
    std::vector<std::string> order_;
    std::unordered_map<std::string, Player> by_id_;
};

struct JournalState {
    i64 budget = 0;
    std::vector<Player> players;
};

class JournalLog {
public:
    size_t size() const;
    void reset(const JournalState& state);
    size_t record(const JournalState& state);
    size_t depth() const;
    std::optional<JournalState> rollback(size_t steps);
private:
    JournalState copy_state(const JournalState& state) const;
    std::vector<JournalState> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::vector<std::string> init(const Pairs& pairs);
    std::vector<std::string> sign(const Pairs& pairs);
    std::vector<std::string> train(const Pairs& pairs);
    std::vector<std::string> release(const Pairs& pairs);
    std::vector<std::string> rollback(const Pairs& pairs);
    JournalState snapshot() const;
    Registry& registry();
    const Registry& registry() const;
    bool initialized() const;
    i64 budget() const;
    i64 slots() const;
private:
    void record_state();
    Registry& registry_;
    JournalLog& journal_;
    i64 budget_ = 0;
    i64 slots_ = 0;
    bool initialized_ = false;
};

std::vector<Player> shortlist(const std::vector<Player>& players, const std::string& role,
                              i64 min_skill, const std::string& key,
                              const std::string& order, i64 limit);

struct MetricsSummary {
    i64 roster = 0;
    i64 avg_skill = 0;
    i64 median_skill = 0;
    i64 p90_skill = 0;
    i64 avg_score = 0;
    i64 top_score = 0;
    i64 elite = 0;
};
MetricsSummary evaluate_metrics(const std::vector<Player>& players);
std::string render_report(const MetricsSummary& summary, i64 budget, i64 slots);
}
#endif
