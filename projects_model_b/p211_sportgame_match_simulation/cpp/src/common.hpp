#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MAX_ID_LEN = 16;
constexpr int MAX_NAME_LEN = 24;
constexpr i64 MAX_SEED = 1000000000LL;
constexpr int MAX_UNDO = 50;
constexpr int MAX_LIMIT = 10;

enum class Status { Ok, BadArg, NotFound, Empty };

struct SideStats {
    i64 goals = 0;
    i64 shots = 0;
    i64 ontarget = 0;
    i64 passes = 0;
    i64 completed = 0;
    i64 presses = 0;
    i64 turnovers = 0;
    i64 fouls = 0;
    i64 yellow = 0;
    i64 red = 0;
};

struct Match {
    std::string mid;
    std::string home;
    std::string away;
    std::string venue;
    std::string weather;
    i64 seed = 0;
    i64 tick = 0;
    i64 score[2] = {0, 0};
    SideStats stats[2];
    std::vector<std::string> events;
    i64 undos = 0;
};

struct MatchSnapshot {
    i64 tick = 0;
    i64 score[2] = {0, 0};
    SideStats stats[2];
    std::size_t events = 0;
};

struct Request {
    std::string command;
    std::unordered_map<std::string, std::string> params;
};

struct Totals {
    i64 pts = 0;
    i64 goals = 0;
    i64 shots = 0;
    i64 acc = 0;
};

// lexer.cpp
bool is_name(const std::string& text);
bool parse_id(const std::string& text, std::string& out);
bool parse_int(const std::string& text, i64 low, i64 high, i64& out);
bool parse_request(const std::string& line, Request& out);
bool has_keys(const Request& request, std::initializer_list<const char*> keys);
bool only_keys(const Request& request, std::initializer_list<const char*> keys);

// domain.cpp
int side_index(const std::string& side);
int type_index(const std::string& kind);
const char* side_name(int side);
bool valid_venue(const std::string& venue);
bool valid_weather(const std::string& weather);
Match make_match(const std::string& mid, const std::string& home,
                 const std::string& away, const std::string& venue,
                 const std::string& weather, i64 seed);
MatchSnapshot make_snapshot(const Match& match);
void restore_match(Match& match, const MatchSnapshot& snapshot);
std::string other_side(const std::string& side);

class Registry {
public:
    bool add(const Match& match);
    Match* get(const std::string& mid);
    const Match* get(const std::string& mid) const;
    bool contains(const std::string& mid) const;
    bool remove(const std::string& mid);
    std::size_t size() const;
    std::vector<const Match*> ordered() const;
    std::string counter_line() const;

private:
    std::map<std::string, Match> matches_;
    i64 created_ = 0;
    i64 removed_ = 0;
};

class Journal {
public:
    void push(const std::string& mid, const MatchSnapshot& snapshot);
    std::size_t depth(const std::string& mid) const;
    std::size_t rollback(Match& match, std::size_t count);
    void drop(const std::string& mid);
    i64 total_checkpoints() const;
    i64 total_undos() const;
    std::string history_line() const;

private:
    std::map<std::string, std::vector<MatchSnapshot>> stacks_;
    i64 checkpoints_ = 0;
    i64 undos_ = 0;
};

class OperationEngine {
public:
    explicit OperationEngine(Journal& journal);
    std::string resolve(Match& match, int side, int kind);
    std::size_t undo(Match& match, std::size_t count);

private:
    Journal& journal_;
    std::string shot(Match& match, int side, i64 roll);
    std::string pass(Match& match, int side, i64 roll);
    std::string press(Match& match, int side, i64 roll);
    std::string foul(Match& match, int side, i64 roll);
};

// ops.cpp
i64 seeded_roll(i64 seed, i64 tick, int side, int kind);
i64 shot_chance(const Match& match, int side);

// search.cpp
Totals match_totals(const Match& match);
bool valid_sort_key(const std::string& key);
std::vector<const Match*> rank_matches(const std::vector<const Match*>& matches,
                                      const std::string& key, std::size_t limit);
std::vector<std::string> leaderboard_lines(const std::vector<const Match*>& matches,
                                          const std::string& key, std::size_t limit);

// metrics.cpp
i64 accuracy_bp(const SideStats& stats);
std::string cards_text(const SideStats& stats);
std::string format_state(const Match& match);
std::string format_score(const Match& match);
i64 mean_goals(const std::vector<const Match*>& matches);
i64 median_shots(const std::vector<const Match*>& matches);
i64 percentile_90(const std::vector<const Match*>& matches);

class Cli {
public:
    Cli();
    int run();

private:
    std::vector<std::string> handle_init(const Request& request);
    std::vector<std::string> handle_act(const Request& request);
    std::vector<std::string> handle_undo(const Request& request);
    std::vector<std::string> handle_lookup(const Request& request, bool score);
    std::vector<std::string> handle_board(const Request& request);
    void dispatch(const std::string& line, std::vector<std::string>& lines, bool& stop);

    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
};

}  // namespace engine

#endif
