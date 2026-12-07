#ifndef SPORTSSTATS_COMMON_HPP
#define SPORTSSTATS_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Range,
    Duplicate,
    NotFound,
    Rollback,
    Empty
};

struct Error {
    Status status;
    std::string detail;
};

std::string status_code(Status status);

struct Parsed {
    std::string command;
    Fields fields;
};

Parsed parse_fields(const std::string &line);
i64 parse_int(const std::string &text, i64 low, i64 high, const std::string &key);
bool valid_ident(const std::string &text, std::size_t maximum);
std::string ident(const std::string &text, const std::string &key, std::size_t maximum = 24);
void require_fields(const Fields &fields, std::initializer_list<const char *> names);
void reject_unknown(const Fields &fields, std::initializer_list<const char *> allowed);

extern const std::vector<std::string> SPORTS;
extern const std::vector<std::string> RESULTS;
extern const std::vector<std::string> METRICS;

struct Player {
    std::string player_id;
    std::string name;
    std::string sport;
    std::string team;
    i64 rating;
    i64 games;
    i64 wins;
    i64 draws;
    i64 points;
    i64 assists;
    i64 minutes;

    Player();
    Player(const std::string &id, const std::string &player_name,
           const std::string &sport_name, const std::string &team_name, i64 value);
    i64 impact() const;
    i64 efficiency() const;
    i64 metric(const std::string &metric_name) const;
};

struct RecordValues {
    std::string id;
    i64 points;
    i64 assists;
    i64 minutes;
    std::string result;
};

struct UpdateValues {
    std::string id;
    bool has_name = false;
    bool has_team = false;
    bool has_rating = false;
    std::string name;
    std::string team;
    i64 rating = 0;
};

Player parse_register(const Fields &fields);
RecordValues parse_record(const Fields &fields);
UpdateValues parse_update(const Fields &fields);
std::string parse_sport(const Fields &fields);

struct Registry {
    std::map<std::string, Player> players;

    bool has(const std::string &id) const;
    Player *find(const std::string &id);
    const Player *find(const std::string &id) const;
    void add(const Player &player);
    bool erase(const std::string &id);
    std::size_t count() const;
    std::vector<const Player *> list() const;
    std::map<std::string, Player> snapshot() const;
    void restore(const std::map<std::string, Player> &state);
};

struct Journal {
    std::vector<std::map<std::string, Player>> snapshots;

    std::size_t history() const;
    void capture(const Registry &registry);
    std::size_t rewind(Registry &registry, i64 steps);
};

struct Engine {
    Registry &registry;
    Journal &journal;

    Engine(Registry &roster, Journal &log);
    std::string register_player(const Fields &fields);
    std::string record_match(const Fields &fields);
    std::string update_player(const Fields &fields);
    std::string remove_player(const Fields &fields);
    std::string rollback(const Fields &fields);
};

struct LeaderboardQuery {
    std::string metric;
    i64 top = 0;
    bool has_sport = false;
    std::string sport;
    i64 min_games = 0;
};

struct ReportQuery {
    bool player_report = false;
    std::string id;
    bool has_sport = false;
    std::string sport;
    i64 min_games = 0;
};

LeaderboardQuery parse_leaderboard(const Fields &fields);
ReportQuery parse_report(const Fields &fields);
std::vector<const Player *> filter_players(const Registry &registry, bool has_sport,
                                           const std::string &sport, i64 min_games);
std::vector<const Player *> rank_players(std::vector<const Player *> players,
                                          const std::string &metric_name, i64 top);

struct Summary {
    i64 count = 0;
    i64 mean_impact = 0;
    i64 median_points = 0;
    i64 p90_impact = 0;
    const Player *leader = nullptr;
};

Summary summarize(const std::vector<const Player *> &players);
std::string render_player(const Player &player);
std::vector<std::string> render_ranking(const std::vector<const Player *> &rows,
                                        const std::string &metric_name);
std::vector<std::string> render_summary(const Summary &summary);

int run_cli(std::istream &input);

}  // namespace engine

#endif
