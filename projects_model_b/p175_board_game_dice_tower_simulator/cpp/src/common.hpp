#ifndef DICE_TOWER_COMMON_HPP
#define DICE_TOWER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Config {
    i64 seed = 1;
    int players = 2;
    int dice = 2;
    int sides = 6;
};

struct Roll {
    i64 seq = 0;
    int player = 0;
    i64 round = 0;
    std::vector<int> dice;
    i64 total = 0;
    i64 seed_before = 0;
    i64 seed_after = 0;
};

class Registry {
public:
    Config config;
    bool ready = false;
    i64 seed = 0;
    std::vector<Roll> rolls;
    std::vector<i64> scores;

    void reset(const Config &fresh);
    bool is_ready() const;
    void add_roll(const Roll &record);
    Roll undo_roll();
    std::size_t count() const;
    int next_player() const;
    i64 next_round() const;
    std::string score_text() const;
};

class Journal {
public:
    std::deque<Roll> entries;

    void clear();
    void record(const Roll &roll);
    bool undo(Roll &out);
    std::size_t depth() const;
    const Roll *last() const;
    void replay(Registry &registry) const;
};

struct FilterSpec {
    bool has_player = false;
    int player = 0;
    i64 minimum = 0;
    i64 maximum = 1000000;
    bool descending = false;
    int limit = 100;
};

struct PlayerRow {
    int id = 0;
    i64 rolls = 0;
    i64 total = 0;
    i64 mean = 0;
};

struct RankRow {
    int id = 0;
    i64 score = 0;
    int rank = 0;
};

struct Overall {
    i64 rolls = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 high = 0;
    i64 low = 0;
};

struct CommandResult {
    bool stop = false;
    std::vector<std::string> lines;
};

std::vector<std::string> tokenize(const std::string &line);
bool decode_int(const std::string &text, i64 &out);
Status split_pairs(const std::vector<std::string> &tokens,
                   const std::set<std::string> &allowed,
                   std::map<std::string, std::string> &pairs,
                   std::string &error);
Status decode_args(const std::vector<std::string> &tokens,
                   const std::set<std::string> &allowed,
                   std::map<std::string, i64> &values,
                   std::string &error);

bool build_config(const std::map<std::string, i64> &values, Config &config);
i64 advance_seed(i64 seed);
void roll_values(i64 seed, int count, int sides, std::vector<int> &values, i64 &after);
Roll make_roll(i64 seq, int player, int player_count, const std::vector<int> &values,
               i64 seed_after);
int player_id(i64 turn, int players);

std::vector<std::string> initialize_session(Registry &registry, Journal &journal,
                                             i64 &sequence,
                                             const std::map<std::string, i64> &values);
std::vector<std::string> perform_roll(Registry &registry, Journal &journal, i64 &sequence);
std::vector<std::string> perform_undo(Registry &registry, Journal &journal, i64 &sequence);
std::vector<std::string> render_state(const Registry &registry);

Status parse_filter(const std::vector<std::string> &tokens, FilterSpec &spec,
                     std::string &error);
bool validate_filter(const FilterSpec &spec, int players);
bool filter_match(const Roll &roll, const FilterSpec &spec);
std::vector<Roll> ordered(const std::vector<Roll> &records, bool descending);
std::vector<Roll> select(const std::vector<Roll> &records, const FilterSpec &spec);
std::vector<std::string> render_selection(const std::vector<Roll> &rows);

i64 mean_floor(i64 total, i64 count);
i64 median_value(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, int percent);
Overall overall_metrics(const std::vector<i64> &values);
std::vector<PlayerRow> player_rows(const std::vector<Roll> &records, int players);
std::vector<RankRow> ranked(const std::vector<PlayerRow> &rows);
std::vector<std::string> render_stats(const std::vector<Roll> &records, int players);

CommandResult dispatch(Registry &registry, Journal &journal, i64 &sequence,
                       const std::string &command, const std::vector<std::string> &tokens);
int run();

} // namespace engine

#endif
