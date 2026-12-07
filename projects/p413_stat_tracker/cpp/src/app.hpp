#ifndef P413_APP_HPP
#define P413_APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>
#include <sstream>

const long long kMaxId = 1000000LL;
const long long kMaxMetric = 1000000LL;
const int kMaxName = 32;

struct InputError {
    std::string code;
    explicit InputError(const std::string &value) : code(value) {}
};

struct Player {
    int id;
    std::string name;
    long long goals;
    long long assists;
    long long saves;
};

struct ParsedLine {
    std::string command;
    std::vector<std::string> args;
};

struct Store {
    std::map<int, Player> players;
    Store();
    void reset();
    bool has(int player_id) const;
    Player *get(int player_id);
    void add(int player_id, const std::string &name, long long goals,
             long long assists, long long saves);
    void update(int player_id, long long goals, long long assists, long long saves);
    void remove(int player_id);
    std::vector<Player> all_players() const;
    int count() const;
    std::vector<Player> snapshot() const;
    void restore(const std::vector<Player> &snapshot);
};

struct History {
    std::vector<std::vector<Player> > snapshots;
    History();
    void clear();
    void record(const std::vector<Player> &snapshot);
    int depth() const;
    bool undo(std::vector<Player> &out);
};

struct Totals {
    long long goals;
    long long assists;
    long long saves;
    long long points;
};

long long parse_int(const std::string &token, long long low, long long high);
bool valid_name(const std::string &token);
std::string parse_metric(const std::string &token);
bool parse_line(const std::string &line, ParsedLine &out);

std::string add_player(Store &store, History &history,
                       const std::vector<std::string> &args);
std::string update_player(Store &store, History &history,
                          const std::vector<std::string> &args);
std::string delete_player(Store &store, History &history,
                          const std::vector<std::string> &args);
std::string reset_state(Store &store, History &history,
                        const std::vector<std::string> &args);
std::string perform_undo(Store &store, History &history,
                         const std::vector<std::string> &args);

long long metric_value(const Player &player, const std::string &metric);
std::string format_player(const Player &player);
std::vector<std::string> query_range(Store &store,
                                     const std::vector<std::string> &args);
std::vector<std::string> rank_players(Store &store,
                                      const std::vector<std::string> &args);
Totals compute_totals(const Store &store);
std::vector<std::string> format_stats(Store &store,
                                      const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::string &command,
                                  const std::vector<std::string> &args);
int run();

#endif
