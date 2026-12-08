#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MAX_STAT = 10000;
constexpr i64 MAX_UNITS = 4096;
constexpr std::size_t HISTORY_LIMIT = 64;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    Status status;
    std::string code;
};

[[noreturn]] void fail(const std::string& code,
                       Status status = Status::BadArg);

extern const char* const kReserve;
extern const char* const kDeployed;
extern const char* const kDestroyed;
extern const char* const kNoFront;

bool valid_kind(const std::string& kind);
bool valid_status(const std::string& status);
i64 kind_bonus(const std::string& kind);
i64 move_cost(const std::string& kind);

struct Unit {
    std::string uid;
    std::string kind;
    std::string front;
    std::string status;
    i64 strength = 0;
    i64 supply = 0;
    i64 power() const;
};

Unit build_unit(const std::string& uid, const std::string& kind,
                i64 strength, i64 supply);
bool is_live(const Unit& unit);
void apply_damage(Unit& unit, i64 damage, i64 drain);

struct Snapshot {
    std::map<std::string, Unit> units;
    i64 registered = 0;
    i64 destroyed = 0;
};

struct Registry {
    std::map<std::string, Unit> units;
    i64 registered = 0;
    i64 destroyed = 0;

    bool add(const Unit& unit);
    Unit* find(const std::string& uid);
    const Unit* find(const std::string& uid) const;
    std::vector<Unit> ordered() const;
    std::vector<Unit> live_units() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
};

struct Journal {
    std::deque<Snapshot> history;

    void record(const Registry& registry);
    bool rollback(Registry& registry, i64& depth);
    std::size_t depth() const;
    void clear();
};

std::vector<std::string> tokenize(const std::string& line);
i64 decode_uint(const std::string& token, i64 low, i64 high);
std::string decode_id(const std::string& token);
std::string decode_front(const std::string& token);
std::string decode_kind(const std::string& token);
std::map<std::string, std::string> decode_pairs(
    const std::vector<std::string>& tokens);

std::vector<std::string> apply_register(Registry& registry, Journal& journal,
                                        const std::vector<std::string>& args);
std::vector<std::string> apply_mobilize(Registry& registry, Journal& journal,
                                        const std::vector<std::string>& args);
std::vector<std::string> apply_engage(Registry& registry, Journal& journal,
                                      const std::vector<std::string>& args);

struct Criteria {
    bool has_id = false;
    bool has_kind = false;
    bool has_front = false;
    bool has_status = false;
    bool has_min = false;
    bool has_max = false;
    std::string id;
    std::string kind;
    std::string front;
    std::string status;
    i64 min_power = 0;
    i64 max_power = 0;
};

Criteria build_criteria(const std::vector<std::string>& tokens);
bool matches(const Unit& unit, const Criteria& criteria);
std::vector<Unit> filter_units(const Registry& registry,
                               const Criteria& criteria);
std::vector<Unit> top_units(const Registry& registry, i64 count);

struct Stats {
    i64 units = 0;
    i64 deployed = 0;
    i64 reserve = 0;
    i64 destroyed = 0;
    i64 fronts = 0;
    i64 total_power = 0;
    i64 mean_power = 0;
    i64 median_power = 0;
    i64 max_power = 0;
};

Stats compute_stats(const Registry& registry);
std::string render_stats(const Stats& stats);
std::string render_unit(const Unit& unit);
std::string render_rank(i64 index, const Unit& unit);

}  // namespace engine

#endif
