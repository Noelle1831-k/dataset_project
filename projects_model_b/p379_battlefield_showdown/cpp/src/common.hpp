#ifndef BATTLEFIELD_COMMON_HPP
#define BATTLEFIELD_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using std::map;
using std::string;
using std::vector;

enum class Status {
    Ok, BadArg, NotFound, Empty, Duplicate, Inactive, SelfTarget, SameTeam,
    Rollback
};

inline const char *status_code(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "ERR ARG";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Empty: return "ERR EMPTY";
        case Status::Duplicate: return "ERR DUPLICATE";
        case Status::Inactive: return "ERR INACTIVE";
        case Status::SelfTarget: return "ERR SELF_TARGET";
        case Status::SameTeam: return "ERR SAME_TEAM";
        case Status::Rollback: return "ERR ROLLBACK";
    }
    return "ERR ARG";
}

enum class Team { Alpha, Beta, None };
enum class Weapon { Rifle, Smg, Sniper, Shotgun, None };
enum class Tactic { Assault, Cover, Flank, None };
enum class UnitStatus { Active, Down };

struct Unit {
    string callsign;
    Team team = Team::None;
    Weapon weapon = Weapon::None;
    i64 hp = 0;
    i64 max_hp = 0;
    i64 armor = 0;
    i64 damage = 0;
    i64 kills = 0;
    UnitStatus status = UnitStatus::Active;
    string last_zone = "-";
};

struct Zone {
    i64 pressure = 0;
    string holder = "NONE";
};

struct Snapshot {
    i64 tick = 0;
    vector<Unit> units;
    map<string, Zone> zones;
};

struct LexResult {
    bool ok = false;
    string verb;
    map<string, string> args;
    string code;
};

struct OpResult {
    Status status = Status::BadArg;
    vector<string> lines;
};

inline OpResult op_ok(const string &line) {
    return OpResult{Status::Ok, vector<string>{line}};
}

inline OpResult op_fail(Status status) {
    return OpResult{status, vector<string>{}};
}

LexResult lex_parse(const string &line);
string lex_ensure_keys(const map<string, string> &args,
                       const vector<string> &allowed);
bool lex_read_int(const map<string, string> &args, const string &key,
                  i64 low, i64 high, bool required, i64 fallback,
                  i64 &value, string &error);
bool lex_read_enum(const map<string, string> &args, const string &key,
                   const vector<string> &choices, bool required,
                   const string &fallback, string &value, string &error);
bool lex_read_callsign(const map<string, string> &args, const string &key,
                       string &value, string &error);

string team_name(Team team);
string weapon_name(Weapon weapon);
string tactic_name(Tactic tactic);
string unit_status_name(UnitStatus status);
bool team_from_text(const string &text, Team &team);
bool weapon_from_text(const string &text, Weapon &weapon);
bool tactic_from_text(const string &text, Tactic &tactic);
bool status_from_text(const string &text, UnitStatus &status);
i64 weapon_base(Weapon weapon);
i64 weapon_rate(Weapon weapon);
i64 tactic_bps(Tactic tactic);
Unit domain_create_unit(const string &callsign, Team team, Weapon weapon,
                        i64 hp, i64 armor);
i64 unit_score(const Unit &unit);
Zone zone_initial();
string zone_holder(i64 pressure);

class Registry {
public:
    Registry();
    bool add(const Unit &unit);
    Unit *find(const string &callsign);
    const Unit *find(const string &callsign) const;
    vector<Unit> all_units() const;
    vector<Unit> team_units(Team team) const;
    size_t size() const;
    i64 active_count() const;
    Snapshot export_state() const;
    void restore(const Snapshot &snapshot);
    Zone &zone(const string &name);
    const Zone &zone(const string &name) const;
    i64 tick = 0;
    std::unordered_map<string, Unit> units;
    map<string, Zone> zones;
    void bump_tick();
};

class Journal {
public:
    explicit Journal(size_t cap = 64);
    void capture(const Registry &registry, const string &label);
    size_t count() const;
    bool replay(i64 steps, Snapshot &snapshot);
    string latest_label() const;
private:
    std::deque<std::pair<string, Snapshot>> entries_;
    size_t cap_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    OpResult initialize(const string &callsign, Team team, Weapon weapon,
                        i64 hp, i64 armor);
    OpResult engage(const string &attacker_id, const string &target_id,
                    Tactic tactic);
    OpResult secure(const string &callsign, const string &zone_name);
    OpResult rollback(i64 steps);
    string status_line() const;
private:
    Registry &registry_;
    Journal &journal_;
};

struct UnitFilter {
    bool use_team = false;
    Team team = Team::None;
    bool use_status = false;
    UnitStatus status = UnitStatus::Active;
    bool use_weapon = false;
    Weapon weapon = Weapon::None;
    bool use_min_hp = false;
    i64 min_hp = 0;
    bool matches(const Unit &unit) const;
};

bool search_is_sort_key(const string &key);
vector<Unit> search_filter(const vector<Unit> &units,
                           const UnitFilter &filter);
vector<Unit> search_sort(vector<Unit> units, const string &key,
                         bool descending);
vector<Unit> search_rank(const vector<Unit> &units, const string &metric,
                         i64 limit);
i64 search_metric_value(const Unit &unit, const string &metric);

i64 met_mean(const vector<i64> &values);
i64 met_median(const vector<i64> &values);
i64 met_percentile(const vector<i64> &values, i64 pct);
i64 met_outliers(const vector<i64> &values);
i64 met_holder_count(const Registry &registry, Team team);
i64 met_team_score(const Registry &registry, Team team);
string met_format_unit(const Unit &unit);
string met_format_team(const Registry &registry, Team team);
string met_summary(const Registry &registry);
vector<string> met_report(const Registry &registry, const string &metric,
                          i64 limit);
}  // namespace engine
#endif
