#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Dup, Limit, State };

constexpr i64 MAX_EVENTS = 32;
constexpr i64 MAX_REFS = 4;
constexpr i64 MAX_FIXTURES = 64;
constexpr i64 MAX_JOURNAL = 64;
constexpr i64 MAX_SCORE = 99;
constexpr i64 MAX_SLOT = 99;
constexpr i64 MAX_SEED = 32;

constexpr const char *SPORT_SOCCER = "SOCCER";
constexpr const char *SPORT_HOOPS = "HOOPS";
constexpr const char *SPORT_TENNIS = "TENNIS";
constexpr const char *SPORT_RELAY = "RELAY";
constexpr const char *STATUS_OPEN = "OPEN";
constexpr const char *STATUS_FULL = "FULL";
constexpr const char *STATUS_LIVE = "LIVE";
constexpr const char *FIX_SCHED = "SCHED";
constexpr const char *FIX_FINAL = "FINAL";
constexpr const char *RESULT_HOME = "WIN_HOME";
constexpr const char *RESULT_DRAW = "DRAW";
constexpr const char *RESULT_AWAY = "WIN_AWAY";

struct Event {
    std::string eid;
    std::string sport;
    i64 capacity = 0;
    i64 fee = 0;
};

struct Team {
    std::string event;
    std::string tid;
    i64 seed = 0;
    i64 points = 0;
    i64 played = 0;
    i64 wins = 0;
    i64 draws = 0;
    i64 losses = 0;
    i64 goals_for = 0;
    i64 goals_against = 0;
};

struct Referee {
    std::string event;
    std::string rid;
    i64 grade = 0;
};

struct Fixture {
    std::string event;
    std::string fid;
    std::string home;
    std::string away;
    std::string ref;
    i64 slot = 0;
    std::string status = FIX_SCHED;
    i64 home_score = 0;
    i64 away_score = 0;
};

struct Snapshot {
    std::vector<Event> events;
    std::vector<Team> teams;
    std::vector<Referee> refs;
    std::vector<Fixture> fixtures;
};

const std::vector<std::string> &sport_codes();
const std::vector<std::string> &status_codes();
const char *status_code(Status status);
std::string event_status(i64 teams_count, i64 capacity, i64 final_count);
std::string score_result(i64 home_score, i64 away_score);

bool split_tokens(const std::string &line, std::vector<std::string> &tokens);
bool parse_command(const std::vector<std::string> &tokens, std::string &command,
                   std::map<std::string, std::string> &pairs);
bool decode_id(const std::string &raw, i64 limit, std::string &out);
bool decode_int(const std::string &raw, i64 low, i64 high, i64 &out);
bool decode_enum(const std::string &raw, const std::vector<std::string> &allowed,
                 std::string &out);
bool keys_ok(const std::map<std::string, std::string> &pairs,
             const std::vector<std::string> &allowed,
             const std::vector<std::string> &required);

class Registry {
public:
    std::vector<Event> events;
    std::vector<Team> teams;
    std::vector<Referee> refs;
    std::vector<Fixture> fixtures;

    Event *find_event(const std::string &eid);
    Team *find_team(const std::string &eid, const std::string &tid);
    Referee *find_ref(const std::string &eid, const std::string &rid);
    Fixture *find_fixture(const std::string &fid);
    std::vector<Team *> teams_of(const std::string &eid);
    std::vector<Referee *> refs_of(const std::string &eid);
    std::vector<Fixture *> fixtures_of(const std::string &eid);
    i64 final_count(const std::string &eid);
    i64 goals_of(const std::string &eid);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct RollbackResult {
    i64 actual = 0;
    bool has_snapshot = false;
    Snapshot snapshot;
};

class Journal {
public:
    explicit Journal(i64 limit = MAX_JOURNAL);
    void push(const Snapshot &snap);
    i64 depth() const;
    RollbackResult rollback(i64 count);

private:
    i64 limit_;
    std::vector<Snapshot> entries_;
};

struct Outcome {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> execute(const std::string &command,
                                     const std::map<std::string, std::string> &pairs);

private:
    Outcome handle_event(const std::map<std::string, std::string> &pairs);
    Outcome handle_team(const std::map<std::string, std::string> &pairs);
    Outcome handle_ref(const std::map<std::string, std::string> &pairs);
    Outcome handle_fixture(const std::map<std::string, std::string> &pairs);
    Outcome handle_play(const std::map<std::string, std::string> &pairs);
    Outcome handle_rollback(const std::map<std::string, std::string> &pairs);
    Outcome handle_report(const std::map<std::string, std::string> &pairs);
    Registry &reg_;
    Journal &journal_;
};

std::vector<const Team *> standings(Registry &reg, const std::string &eid);
std::vector<const Team *> top_teams(Registry &reg, const std::string &eid, i64 k);

struct FilterHit {
    const Event *event = nullptr;
    std::string status;
};

std::vector<FilterHit> filter_events(Registry &reg, const std::string *sport,
                                     const std::string *status);

i64 mean_bp(i64 total, i64 count);
i64 lower_median(const std::vector<i64> &sorted_values);
std::string event_line(Registry &reg, const Event &ev);
std::string stats_line(Registry &reg);
std::vector<std::string> table_lines(Registry &reg, const Event &ev);
std::vector<std::string> filter_lines(Registry &reg, const std::string *sport,
                                      const std::string *status);
std::vector<std::string> top_lines(Registry &reg, const Event &ev, i64 k);

}  // namespace engine

#endif
