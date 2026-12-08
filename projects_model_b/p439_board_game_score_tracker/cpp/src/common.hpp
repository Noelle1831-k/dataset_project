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
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MIN_SCORE = 0;
constexpr i64 MAX_SCORE = 9999;
constexpr i64 MAX_DELTA = 500;
constexpr i64 ALERT_SCORE = 1000;
constexpr i64 OUTLIER_DELTA = 25;
constexpr i64 MIN_ID = 1;
constexpr i64 MAX_ID = 999999;

enum class Status { Ok, BadArg, Range, Dup, NotFound, Syntax, Empty };

struct LexError {
    std::string code;
    std::string field;
    std::string value;
};

struct Player {
    i64 pid = 0;
    std::string name;
    std::string game;
    i64 score = 0;
    i64 plays = 0;
};

struct JournalEntry {
    std::string kind;
    i64 pid = 0;
    i64 score = 0;
    i64 plays = 0;
    std::string name;
    std::string game;
};

class Registry {
public:
    std::unordered_map<i64, Player> players;
    std::map<std::string, std::vector<i64>> games;
    i64 registered = 0;
    i64 removed = 0;
    i64 updates = 0;
    i64 rollbacks = 0;

    bool add(const Player& player);
    Player* get(i64 pid);
    bool remove(i64 pid, Player* out);
    bool restore(const JournalEntry& entry);
    std::vector<Player> game_players(const std::string& game) const;
    i64 total() const;
    bool has_game(const std::string& game) const;
};

class Journal {
public:
    std::deque<JournalEntry> entries;
    std::size_t limit = 4096;
    explicit Journal(std::size_t cap = 4096) : limit(cap) {}

    void record_register(i64 pid);
    void record_update(i64 pid, i64 score, i64 plays);
    void record_remove(const Player& player);
    i64 depth() const;
    i64 revert(i64 count, Registry& registry);
};

class OperationEngine {
public:
    Registry& registry;
    Journal& journal;

    OperationEngine(Registry& reg, Journal& jrn) : registry(reg), journal(jrn) {}
    std::vector<std::string> register_player(const std::vector<std::string>& tokens);
    std::vector<std::string> update(const std::vector<std::string>& tokens);
    std::vector<std::string> remove_player(const std::vector<std::string>& tokens);
    std::vector<std::string> rollback(const std::vector<std::string>& tokens);
};

std::vector<std::string> lex_line(const std::string& line);
void expect_arity(const std::vector<std::string>& tokens, std::size_t low, std::size_t high,
                  const std::string& field = "argc");
bool is_ident(const std::string& text, std::size_t max_len);
i64 parse_int(const std::string& text, i64 low, i64 high, const std::string& field);
i64 decode_id(const std::string& text);
i64 decode_delta(const std::string& text);
i64 decode_limit(const std::string& text, i64 low, i64 high, const std::string& field);
std::string decode_name(const std::string& text);
std::string decode_game(const std::string& text);

Player make_player(i64 pid, const std::string& name, const std::string& game);
i64 clamp_score(i64 value);
void apply_delta(Player& player, i64 delta, i64& clamped, i64& alert);
bool valid_player(const Player& player);

bool compare_ranking(const Player& left, const Player& right);
std::vector<std::string> filter_players(const Registry& registry,
                                        const std::vector<std::string>& tokens);
std::vector<std::string> leaderboard(const Registry& registry,
                                     const std::vector<std::string>& tokens);
std::vector<std::string> report_game(const Registry& registry,
                                     const std::vector<std::string>& tokens);

i64 trunc_div(i64 value, i64 divisor);
i64 mean_bp(i64 total, i64 count);
i64 median_value(const std::vector<i64>& values, std::size_t count);
i64 percentile_nearest(const std::vector<i64>& values, std::size_t count, i64 percent);
i64 count_outliers(const std::vector<i64>& values, i64 center);
std::string render_error(const LexError& error);

}  // namespace engine
