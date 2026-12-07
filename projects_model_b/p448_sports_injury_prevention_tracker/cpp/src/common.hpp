#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate };

struct ParsedLine {
    std::string command;
    Args args;
    std::string error;
    bool blank = false;
};

struct Athlete {
    std::string athlete_id;
    std::string sport;
    i64 readiness = 0;
    std::string name;
};

struct Episode {
    std::string episode_id;
    std::string athlete_id;
    std::string injury;
    i64 severity = 0;
    i64 days = 0;
    i64 progress = 0;
};

struct Summary {
    i64 total = 0;
    i64 open = 0;
    i64 rehab = 0;
    i64 cleared = 0;
    i64 avg_severity = 0;
    i64 median_days = 0;
};

struct Snapshot {
    std::unordered_map<std::string, Athlete> athletes;
    std::unordered_map<std::string, Episode> episodes;
    i64 next_episode = 1;
};

ParsedLine parse_line(const std::string& line);
std::string unknown_arg(const Args& args, std::initializer_list<const char*> allowed);
std::string as_int(const Args& args, const std::string& key, i64 low, i64 high,
                   bool required, i64& out);
std::string as_sport(const Args& args, std::string& out);
std::string as_token(const Args& args, const std::string& key, std::string& out);

bool is_token(const std::string& value);
std::string status_for(i64 progress);
i64 episode_penalty(const Episode& episode);
i64 prevention_score(const Athlete& athlete, const std::vector<Episode>& episodes);
std::string advice_for(i64 score, i64 active_count);

class Repository {
public:
    void add_athlete_from(const std::string& athlete_id, const std::string& sport,
                          i64 readiness, const std::string& name);
    Episode add_episode(const std::string& athlete_id, const std::string& injury,
                        i64 severity, i64 days, i64 progress = 0);
    const Athlete* athlete(const std::string& athlete_id) const;
    const Episode* episode(const std::string& episode_id) const;
    Episode* mutable_episode(const std::string& episode_id);
    std::vector<Episode> episodes_for(const std::string& athlete_id) const;
    std::vector<Episode> all_episodes() const;
    std::vector<Athlete> all_athletes() const;
    std::pair<i64, i64> counts() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& state);
private:
    std::unordered_map<std::string, Athlete> athletes_;
    std::unordered_map<std::string, Episode> episodes_;
    i64 next_episode_ = 1;
};

class JournalLog {
public:
    explicit JournalLog(Repository& repository);
    void record(const Snapshot& state, const std::string& label);
    i64 depth() const;
    Status rollback(i64 steps, i64& reverted);
private:
    Repository& repository_;
    std::vector<std::pair<std::string, Snapshot>> entries_;
};

class OperationEngine {
public:
    explicit OperationEngine(Repository& repository);
    bool register_athlete(const Args& args, const std::string& sport,
                          std::vector<std::string>& lines);
    bool log_injury(const Args& args, std::vector<std::string>& lines);
    bool update_progress(const Args& args, std::vector<std::string>& lines);
    bool plan(const Args& args, std::vector<std::string>& lines);
private:
    Repository& repository_;
};

Summary summarize(const std::vector<Episode>& episodes);
std::string format_episode(const Episode& episode);
std::string format_rank(i64 rank, const std::string& athlete_id, i64 score,
                        const Summary& stats);

bool filter_episodes(const Repository& repository, const Args& args,
                     std::vector<std::string>& lines);
bool leaderboard(const Repository& repository, const Args& args,
                 std::vector<std::string>& lines);
}
