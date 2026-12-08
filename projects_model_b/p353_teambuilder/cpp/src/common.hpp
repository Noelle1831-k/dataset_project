#pragma once

#include <algorithm>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Conflict,
    NotFound,
    Budget,
    Empty
};

struct EngineError {
    Status status;
    explicit EngineError(Status value) : status(value) {}
};

std::string status_code(Status status);

struct Lexed {
    std::string verb;
    std::map<std::string, std::string> args;
};

Lexed lex_line(const std::string& line);
i64 parse_integer(const std::string& text);
i64 decode_int(const std::map<std::string, std::string>& args,
               const std::string& key, bool required = false,
               i64 fallback = 0, i64 low = 0, i64 high = 1000000);
std::string decode_choice(const std::map<std::string, std::string>& args,
                          const std::string& key,
                          const std::vector<std::string>& choices,
                          bool required = true,
                          const std::string& fallback = "");
std::string decode_ident(const std::map<std::string, std::string>& args,
                         const std::string& key, bool required = false,
                         const std::string& fallback = "");
void ensure_keys(const std::map<std::string, std::string>& args,
                 const std::vector<std::string>& allowed);

struct Team {
    std::string id;
    std::string name;
    i64 budget = 0;
    i64 wins = 0;
    i64 losses = 0;
    std::vector<std::string> roster;
};

struct Athlete {
    std::string id;
    std::string team;
    std::string role;
    i64 skill = 0;
    i64 stamina = 0;
    i64 salary = 0;
};

Team make_team(const std::string& id, const std::string& name, i64 budget);
Athlete make_athlete(const std::string& id, const std::string& team,
                     const std::string& role, i64 skill, i64 stamina,
                     i64 salary);
i64 athlete_score(const Athlete& athlete);
i64 team_power(const Team& team, const std::vector<Athlete>& roster);
i64 total_stamina(const std::vector<Athlete>& roster);
i64 total_skill(const std::vector<Athlete>& roster);
i64 team_rating(const std::vector<Athlete>& roster);
void apply_drill(const Athlete& athlete, const std::string& drill,
                 i64& skill, i64& stamina);
i64 median(const std::vector<i64>& values);

struct Snapshot {
    std::unordered_map<std::string, Team> teams;
    std::unordered_map<std::string, Athlete> athletes;
};

class Registry {
public:
    Team* team(const std::string& id);
    Athlete* athlete(const std::string& id);
    void add_team(const Team& record);
    void add_athlete(const Athlete& record);
    std::vector<Athlete> roster(const Team& record) const;
    std::vector<Team> all_teams() const;
    std::vector<Athlete> all_athletes() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& state);

private:
    std::unordered_map<std::string, Team> teams_;
    std::unordered_map<std::string, Athlete> athletes_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 2000);
    void record(const Registry& registry);
    std::size_t size() const;
    std::size_t rollback(Registry& registry, std::size_t steps);

private:
    std::deque<Snapshot> snapshots_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::vector<std::string> register_team(const std::map<std::string, std::string>& args);
    std::vector<std::string> recruit(const std::map<std::string, std::string>& args);
    std::vector<std::string> train(const std::map<std::string, std::string>& args);
    std::vector<std::string> match(const std::map<std::string, std::string>& args);
    std::vector<std::string> rollback(const std::map<std::string, std::string>& args);

private:
    Registry& registry_;
    JournalLog& journal_;
};

struct Statistics {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 top = 0;
    i64 outliers = 0;
};

Statistics calculate_statistics(const std::vector<i64>& values);
std::string format_filter_header(const Statistics& stats);
std::string format_athlete_row(const Athlete& athlete);
std::string format_rank_header(const std::string& metric, std::size_t count);
std::string format_rank_row(std::size_t position, const std::string& team, i64 value);

std::vector<std::string> filter_athletes(Registry& registry,
                                         const std::map<std::string, std::string>& args);
std::vector<std::string> leaderboard(Registry& registry,
                                     const std::map<std::string, std::string>& args);

}  // namespace engine
