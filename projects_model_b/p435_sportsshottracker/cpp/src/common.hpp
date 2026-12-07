#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadSyntax,
    BadArg,
    UnknownCmd,
    DupId,
    DupShot,
    NoAthlete,
    NoShot,
    Range,
    RollbackEmpty,
    RollbackRange
};

using Args = std::map<std::string, std::string>;

struct Athlete {
    std::string id;
    std::string name;
    std::string sport;
};

struct Shot {
    i64 shot_id = 0;
    std::string athlete_id;
    std::string shot_type;
    i64 dist = 0;
    std::string outcome;
};

struct RegisterResult {
    std::string id;
    std::string name;
    std::string sport;
};

struct LogResult {
    i64 shot = 0;
    std::string athlete;
    i64 dist = 0;
    std::string outcome;
};

struct UpdateResult {
    i64 shot = 0;
    i64 dist = 0;
    std::string outcome;
};

struct RemoveResult {
    i64 shot = 0;
    std::string athlete;
};

struct RollbackResult {
    i64 steps = 0;
    i64 shots = 0;
    i64 athletes = 0;
};

struct Filters {
    bool has_type = false;
    bool has_outcome = false;
    std::string type;
    std::string outcome;
    i64 min_dist = 0;
    i64 max_dist = 9999;
};

struct Entry {
    std::string athlete_id;
    std::string name;
    std::string sport;
    i64 attempts = 0;
    i64 made = 0;
    i64 acc_bps = 0;
    i64 rank = 0;
};

struct Summary {
    i64 attempts = 0;
    i64 made = 0;
    i64 missed = 0;
    i64 acc_bps = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 p90 = 0;
    std::string hot;
};

class Registry {
public:
    struct Snapshot {
        std::map<std::string, Athlete> athletes;
        std::map<i64, Shot> shots;
        std::unordered_map<i64, i64> index;
    };

    Registry();
    void add_athlete(const Athlete &athlete);
    const Athlete *get_athlete(const std::string &athlete_id) const;
    bool has_athlete(const std::string &athlete_id) const;
    void add_shot(const Shot &shot);
    const Shot *get_shot(i64 shot_id) const;
    bool remove_shot(i64 shot_id, Shot &out);
    Status replace_shot(const Shot &shot);
    std::vector<Shot> shots_for(const std::string &athlete_id) const;
    std::vector<Athlete> all_athletes() const;
    std::vector<Shot> all_shots() const;
    Snapshot snapshot() const;
    void load(const Snapshot &state);
    i64 count_athletes() const;
    i64 count_shots() const;

private:
    std::map<std::string, Athlete> athletes_;
    std::map<i64, Shot> shots_;
    std::unordered_map<i64, i64> index_;
    i64 next_seq_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 64);
    void record(const std::string &label, const Registry::Snapshot &state);
    std::size_t depth() const;
    Status rollback(i64 steps, Registry &registry, RollbackResult &out);
    std::vector<std::string> labels() const;

private:
    struct Entry {
        std::string label;
        Registry::Snapshot state;
    };
    std::deque<Entry> entries_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Registry &store();
    Status register_athlete(const Args &args, RegisterResult &out);
    Status log_shot(const Args &args, LogResult &out);
    Status update_shot(const Args &args, UpdateResult &out);
    Status remove_shot(const Args &args, RemoveResult &out);
    Status rollback(const Args &args, RollbackResult &out);
    std::string alert_for(const std::string &athlete_id) const;

private:
    Registry &registry_;
    JournalLog &journal_;
};

const std::vector<std::string> &sport_values();
const std::vector<std::string> &shot_type_values();
const std::vector<std::string> &outcome_values();
const std::vector<std::string> &zone_values();
i64 zone_index(i64 dist);
std::string zone_of(i64 dist);
bool is_made(const Shot &shot);

Status tokenize(const std::string &line, std::string &command, Args &args);
Status decode_int(const std::string &text, i64 low, i64 high, i64 &out);
Status decode_id(const std::string &text, std::string &out);
Status decode_choice(const std::string &text, const std::vector<std::string> &allowed, std::string &out);
Status check_keys(const Args &args, const std::vector<std::string> &allowed);
Status fetch(const Args &args, const std::string &key, std::string &out);
const char *status_code(Status status);

const std::vector<std::string> &metric_values();
Status parse_filters(const Args &args, Filters &out);
bool matches(const Shot &shot, const Filters &filters);
std::vector<Shot> select(const std::vector<Shot> &shots, const Filters &filters);
std::vector<Shot> sort_by_distance(const std::vector<Shot> &shots);
std::vector<Entry> rank_athletes(std::vector<Entry> entries, const std::string &metric);

i64 lower_median(const std::vector<i64> &values);
i64 nearest_rank(const std::vector<i64> &values, i64 percent);
std::string hot_zone(const std::vector<Shot> &shots);
Summary summarize(const std::vector<Shot> &shots);
std::string format_report(const Athlete &athlete, const Summary &stats, const std::string &alert);
std::vector<std::string> format_leaderboard(const std::string &metric, const std::vector<Entry> &entries);
std::string format_update(const UpdateResult &payload);

}  // namespace engine
