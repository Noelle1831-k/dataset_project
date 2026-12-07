#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    NotReady,
    PilotDown,
    SectorCleared,
    Syntax,
    Unknown
};

enum class PilotState { Active, Down };
enum class SectorState { Open, Cleared };

struct Pilot {
    std::string ident;
    i64 ship = 0;
    i64 hull = 0;
    i64 max_hull = 0;
    PilotState status = PilotState::Active;
    i64 kills = 0;
    i64 score = 0;
    i64 shots = 0;
};

struct Sector {
    std::string ident;
    i64 threat = 0;
    i64 integrity = 0;
    i64 max_integrity = 0;
    i64 reward = 0;
    SectorState status = SectorState::Open;
    i64 visits = 0;
    i64 damage = 0;
};

using Fields = std::map<std::string, std::string>;

struct Registry {
    bool initialized = false;
    std::string galaxy;
    std::unordered_map<std::string, Pilot> pilots;
    std::unordered_map<std::string, Sector> sectors;
};

struct Snapshot {
    bool initialized = false;
    std::string galaxy;
    std::unordered_map<std::string, Pilot> pilots;
    std::unordered_map<std::string, Sector> sectors;
};

struct Journal {
    std::deque<Snapshot> frames;
};

struct Engine {
    Registry registry;
    Journal journal;
};

struct Metrics {
    i64 pilots = 0;
    i64 active = 0;
    i64 sectors = 0;
    i64 cleared = 0;
    i64 kills = 0;
    i64 mean_score = 0;
    i64 median_score = 0;
    i64 mean_hull = 0;
    i64 power = 0;
    i64 history = 0;
};

const char *status_text(Status status);
std::string pilot_state_text(PilotState state);
std::string sector_state_text(SectorState state);

Status lex_split_line(const std::string &line, std::string &command,
                      Fields &fields, bool &blank);
Status lex_parse_int(const std::string &value, i64 low, i64 high, i64 &result);
Status lex_parse_id(const std::string &value, std::string &result,
                    std::size_t limit = 24);
Status lex_require_keys(const Fields &fields,
                        std::initializer_list<const char *> expected);

i64 dom_pilot_hull(i64 ship);
i64 dom_sector_integrity(i64 threat);
i64 dom_sector_reward(i64 threat);
Pilot dom_make_pilot(const std::string &ident, i64 ship);
Sector dom_make_sector(const std::string &ident, i64 threat);
i64 dom_attack_power(i64 ship, i64 weapon);
i64 dom_sector_damage(i64 power, i64 threat);
i64 dom_counter_damage(i64 threat, i64 ship);
bool dom_pilot_down(const Pilot &pilot);
void dom_apply_counter(Pilot &pilot, i64 amount);

void reg_reset(Registry &registry, const std::string &galaxy);
void reg_add_pilot(Registry &registry, const Pilot &pilot);
void reg_add_sector(Registry &registry, const Sector &sector);
const Pilot *reg_find_pilot(const Registry &registry, const std::string &ident);
Pilot *reg_find_pilot(Registry &registry, const std::string &ident);
const Sector *reg_find_sector(const Registry &registry, const std::string &ident);
Sector *reg_find_sector(Registry &registry, const std::string &ident);
Snapshot reg_snapshot(const Registry &registry);
void reg_restore(Registry &registry, const Snapshot &snapshot);

void jrn_clear(Journal &journal);
std::size_t jrn_depth(const Journal &journal);
void jrn_record(Journal &journal, const Registry &registry);
Status jrn_rollback(Journal &journal, Registry &registry, i64 steps,
                    i64 &restored);
i64 jrn_usage(const Journal &journal);

Status ops_init(Engine &engine, const Fields &fields,
                std::vector<std::string> &lines);
Status ops_register(Engine &engine, const Fields &fields,
                    std::vector<std::string> &lines);
Status ops_scan(Engine &engine, const Fields &fields,
                std::vector<std::string> &lines);
Status ops_engage(Engine &engine, const Fields &fields,
                  std::vector<std::string> &lines);
Status ops_rollback(Engine &engine, const Fields &fields,
                    std::vector<std::string> &lines);

bool srch_metric_value(const Pilot &pilot, const std::string &metric,
                       i64 &value);
std::vector<const Pilot *> srch_rank(const Registry &registry,
                                    const std::string &metric, i64 limit);
i64 srch_active_count(const Registry &registry);
i64 srch_count_status(const Registry &registry, SectorState status);
i64 srch_total_power(const Registry &registry);

i64 met_floor_mean(i64 total, i64 count);
i64 met_lower_median(std::vector<i64> values);
Metrics met_compute(const Registry &registry, i64 history);
std::string met_stats_line(const Metrics &metrics);
std::string met_rank_row(i64 place, const Pilot &pilot,
                         const std::string &metric);

}  // namespace engine
