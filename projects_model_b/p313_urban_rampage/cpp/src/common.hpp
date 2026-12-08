#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::vector<std::pair<std::string, std::string>>;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 MIN_STAT = 1;
constexpr i64 MAX_STAT = 10;
constexpr i64 MAX_WEAPON = 5;
constexpr i64 MAX_HEAT = 99;
constexpr i64 HEAT_ALERT = 40;
constexpr i64 HEAT_LOCKDOWN = 60;
constexpr i64 MAX_DISTRICTS = 12;
constexpr i64 MAX_BUDGET = 9999;
constexpr i64 MAX_DEPTH = 64;

struct Vigilante {
    std::string vid;
    i64 skill = 0;
    i64 stealth = 0;
    i64 weapon = 0;
    i64 score = 0;
    i64 captures = 0;
    i64 deployments = 0;
    i64 heat = 0;
};

struct Campaign {
    i64 districts = 0;
    i64 budget = 0;
    i64 turn = 0;
    bool initialized = false;
};

struct RegistrySnapshot {
    Campaign campaign;
    bool has_campaign = false;
    std::unordered_map<std::string, Vigilante> entities;
    std::vector<std::string> order;
};

struct ParsedLine {
    bool ok = false;
    std::string command;
    Args args;
    std::string code;
};

struct IntResult {
    bool ok = false;
    i64 value = 0;
    std::string code;
};

struct IdResult {
    bool ok = false;
    std::string value;
    std::string code;
};

struct TrackResult {
    bool ok = false;
    std::string value;
    std::string code;
};

struct ReplayResult {
    Status status = Status::Ok;
    i64 turn = 0;
    std::string code;
};

bool is_scalar(const std::string& text);
ParsedLine parse_line(const std::string& raw);
bool has_arg(const Args& args, const std::string& key);
const std::string* find_arg(const Args& args, const std::string& key);
IntResult require_int(const Args& args, const std::string& key, i64 low, i64 high);
IdResult require_id(const Args& args, const std::string& key);
TrackResult require_track(const Args& args, const std::vector<std::string>& allowed);
bool reject_unknown(const Args& args, const std::vector<std::string>& allowed, std::string& stray);

i64 effective(const Vigilante& vig);
std::string status_of(const Vigilante& vig);
std::string alert_label(const Vigilante& vig);
void add_heat(Vigilante& vig, i64 amount);
void add_score(Vigilante& vig, i64 amount);
i64 track_value(const Vigilante& vig, const std::string& track);
void set_track(Vigilante& vig, const std::string& track, i64 value);
Vigilante build_vigilante(const std::string& vid, i64 skill, i64 stealth);
Campaign build_campaign(i64 districts, i64 budget);
const std::vector<std::string>& track_names();
i64 track_cap(const std::string& track);
i64 upgrade_cost(const std::string& track);

class Registry {
public:
    bool bind(const Campaign& campaign);
    bool ready() const;
    bool add(const Vigilante& vig);
    bool has(const std::string& vid) const;
    Vigilante* get(const std::string& vid);
    const Vigilante* get(const std::string& vid) const;
    std::size_t count() const;
    std::vector<Vigilante> all() const;
    i64 total_score() const;
    i64 total_captures() const;
    i64 total_heat() const;
    Campaign& campaign();
    const Campaign& campaign() const;
    RegistrySnapshot snapshot() const;
    void restore(const RegistrySnapshot& snap);
private:
    Campaign campaign_;
    bool has_campaign_ = false;
    std::unordered_map<std::string, Vigilante> entities_;
    std::vector<std::string> order_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t depth = static_cast<std::size_t>(MAX_DEPTH));
    void capture(const Registry& registry);
    std::size_t size() const;
    i64 peek_turn() const;
    ReplayResult replay(Registry& registry, i64 steps);
private:
    std::size_t depth_;
    std::deque<RegistrySnapshot> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::vector<std::string> handle_init(const Args& args);
    std::vector<std::string> handle_recruit(const Args& args);
    std::vector<std::string> handle_deploy(const Args& args);
    std::vector<std::string> handle_upgrade(const Args& args);
    std::vector<std::string> handle_rollback(const Args& args);
    Registry& registry();
private:
    std::string state_error() const;
    Registry& registry_;
    JournalLog& journal_;
};

bool passes(const Vigilante& vig, i64 min_score, i64 max_heat);
std::vector<Vigilante> filter_roster(const std::vector<Vigilante>& roster, i64 min_score, i64 max_heat);
bool rank_less(const Vigilante& left, const Vigilante& right);
std::vector<Vigilante> order_roster(std::vector<Vigilante> roster);
std::vector<Vigilante> top_k(const std::vector<Vigilante>& roster, i64 k, i64 min_score, i64 max_heat);
std::vector<std::string> render_ranked(const std::vector<Vigilante>& roster, i64 k, i64 min_score, i64 max_heat);

std::vector<i64> score_list(const std::vector<Vigilante>& roster);
i64 mean_score(const std::vector<i64>& values);
i64 median_score(const std::vector<i64>& values);
i64 percentile(const std::vector<i64>& values, i64 numerator, i64 denominator);
i64 outlier_count(const std::vector<i64>& values);
std::vector<std::string> render_rollup(const Registry& registry);
std::vector<std::string> render_individual(const Vigilante& vig);

}  // namespace engine
