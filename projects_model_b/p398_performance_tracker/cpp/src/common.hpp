#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Player {
    std::string name;
    std::string sport;
    std::array<i64, 3> metrics{};
    i64 total() const;
    std::string best_metric() const;
};

struct JournalEntry {
    Player before;
    Player after;
};

struct ParsedLine {
    std::string command;
    Args args;
};

struct OpResult {
    bool ok;
    std::string output;
    std::string error;
};

struct SearchResult {
    std::vector<Player *> players;
    std::size_t matched;
};

struct ReportStats {
    i64 total;
    i64 mean;
    i64 median;
    i64 spread;
    std::string best;
    std::string band;
    std::size_t updates;
    std::array<i64, 3> values;
};

const std::vector<std::string> &dom_metrics();
std::size_t dom_metric_index(const std::string &metric);
std::string dom_metric_name(std::size_t index);
i64 dom_total(const Player &player);
std::string dom_best_metric(const Player &player);
std::string dom_band(i64 total);
std::array<i64, 3> dom_snapshot(const Player &player);
void dom_restore(Player &player, const std::array<i64, 3> &snap);
Player dom_build(const std::string &name, const std::string &sport);

bool lex_tokenize(const std::string &line, ParsedLine &parsed, std::string &error);
bool lex_decode_int(const std::string &token, i64 &value);
bool lex_decode_word(const std::string &token, std::size_t limit, std::string &value);
bool lex_check_keys(const Args &args, const std::vector<std::string> &allowed,
                    const std::vector<std::string> &required, std::string &error);
bool lex_bounded(const Args &args, const std::string &key, i64 low, i64 high,
                 i64 &value, std::string &error);
bool lex_bounded_default(const Args &args, const std::string &key, i64 low,
                         i64 high, i64 fallback, i64 &value, std::string &error);
bool lex_metric_name(const Args &args, std::string &metric);

class Registry {
public:
    bool add(const Player &player);
    Player *get(const std::string &name);
    Player *require(const std::string &name);
    bool remove(const std::string &name);
    void note_update();
    std::size_t size() const;
    std::vector<std::string> names() const;
    std::vector<Player *> all_players();
    std::vector<Player *> sport_names(const std::string &sport);
    i64 registered_total = 0;
    i64 removed_total = 0;
    i64 update_total = 0;

private:
    std::unordered_map<std::string, Player> items_;
};

class JournalLog {
public:
    void record(const Player &before, const Player &after);
    std::size_t depth(const std::string &name) const;
    void clear(const std::string &name);
    std::size_t rollback(Player &player, std::size_t steps);
    i64 replay_total = 0;

private:
    std::unordered_map<std::string, std::deque<JournalEntry>> histories_;
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;
    OpResult handle_register(const Args &args);
    OpResult handle_update(const Args &args);
    OpResult handle_remove(const Args &args);
    OpResult handle_rollback(const Args &args);
};

std::vector<Player *> srch_order(const std::vector<Player *> &players,
                                 const std::string &metric);
SearchResult srch_filter(Registry &registry, const std::string &metric, i64 minimum,
                         const std::string &sport, std::size_t limit);
SearchResult srch_leaderboard(Registry &registry, const std::string &metric,
                              std::size_t top);
std::string srch_entry_text(const std::vector<Player *> &players,
                            const std::string &metric);

ReportStats met_report(const Player &player, std::size_t updates);
std::string met_render_report(const Player &player, const ReportStats &stats);
std::string met_render_filter(const std::string &metric, i64 minimum,
                              const std::string &sport, i64 limit, std::size_t matched,
                              const std::string &entries);
std::string met_render_leaderboard(const std::string &metric, i64 top,
                                   std::size_t available, const std::string &entries);

} // namespace engine
