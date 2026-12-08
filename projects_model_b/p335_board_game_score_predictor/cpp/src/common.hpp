#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Arg, Range, NotFound, Empty, Dup, Syntax };
enum class Strategy { Aggro, Balanced, Defensive };

std::vector<std::string> lex_split(const std::string &line);
bool lex_identifier(const std::string &text);
bool lex_game_code(const std::string &text);
bool lex_strategy_token(const std::string &text);
bool lex_number(const std::string &text, i64 &value);
Status lex_checked(const std::string &text, i64 low, i64 high, i64 &value);
bool lex_command_shape(const std::vector<std::string> &tokens);
std::string status_error(Status status);

struct Player {
    std::string player_id;
    std::string game_code;
    i64 skill_bp = 0;
    Strategy strategy = Strategy::Balanced;
    i64 matches = 0;
    i64 total = 0;
    i64 best = 0;
    i64 last = 0;

    i64 average() const;
    i64 rating() const;
};

bool strategy_from_token(const std::string &token, Strategy &strategy);
const char *strategy_name(Strategy strategy);
bool apply_score(Player &player, i64 score, i64 table_size);
i64 projection(const Player &player, i64 table_size);

class Registry {
public:
    bool has(const std::string &player_id) const;
    Player *find(const std::string &player_id);
    const Player *find(const std::string &player_id) const;
    Player *add(const std::string &player_id, const std::string &game_code,
                i64 skill_bp, Strategy strategy);
    bool remove(const std::string &player_id);
    std::vector<Player> players_for_game(const std::string &game_code) const;
    void append_score(const std::string &game_code, i64 score);
    i64 pop_score(const std::string &game_code);
    std::vector<i64> scores_for(const std::string &game_code) const;
    std::size_t count() const;

private:
    std::unordered_map<std::string, std::size_t> positions_;
    std::vector<Player> players_;
    std::unordered_map<std::string, std::vector<i64>> ledger_;
};

enum class UndoKind { Register, Record };

struct UndoEntry {
    UndoKind kind = UndoKind::Register;
    std::string player_id;
    std::string game_code;
    i64 score = 0;
    i64 matches = 0;
    i64 total = 0;
    i64 best = 0;
    i64 last = 0;
};

class Journal {
public:
    void record_register(const std::string &player_id);
    void record_score(const std::string &player_id, const std::string &game_code,
                      i64 score, i64 matches, i64 total, i64 best, i64 last);
    std::size_t remaining() const;
    i64 rollback(Registry &registry, i64 steps);

private:
    std::deque<UndoEntry> entries_;
};

bool replay_depth(const Journal &journal, i64 requested);

std::string op_register(Registry &registry, Journal &journal,
                        const std::string &player_id, const std::string &game_code,
                        i64 skill_bp, Strategy strategy);
std::string op_record(Registry &registry, Journal &journal,
                      const std::string &player_id, i64 score, i64 table_size);
std::string op_predict(Registry &registry, const std::string &player_id,
                       i64 table_size);

struct RankedPlayer {
    std::string player_id;
    i64 score = 0;
};

std::vector<i64> range_scores(const Registry &registry, const std::string &game_code,
                              i64 low, i64 high);
std::vector<RankedPlayer> rank_players(const Registry &registry,
                                       const std::string &game_code);
std::vector<RankedPlayer> top_k(const std::vector<RankedPlayer> &ranking, i64 limit);
std::vector<std::string> build_leaderboard(const Registry &registry,
                                            const std::string &game_code, i64 limit);

struct ScoreStats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 min = 0;
    i64 max = 0;
    i64 outliers = 0;
};

ScoreStats score_statistics(const std::vector<i64> &values);
std::string format_stats(const std::string &game_code, i64 player_count,
                         const std::vector<i64> &values);
std::string format_inspect(const Player &player);
std::string format_rollback(i64 requested, i64 remaining);

struct Response {
    std::vector<std::string> lines;
    bool stop = false;
};

Response dispatch(const std::vector<std::string> &tokens, Registry &registry,
                  Journal &journal);

}  // namespace engine
