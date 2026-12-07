#pragma once

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Player {
    std::string ident;
    int role = 0;
    int pos = 0;
    int res = 0;
    int goal = 0;
};

struct Advice {
    std::string action;
    std::string reason;
};

struct Ranked {
    Player player;
    i64 score = 0;
};

struct BoardResult {
    std::vector<Ranked> ranked;
    int total = 0;
};

struct Summary {
    int count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 max_score = 0;
    i64 used = 0;
};

constexpr int CAPACITY = 12;

std::vector<std::string> lex_split(const std::string &line);
bool lex_parse(const std::vector<std::string> &tokens, Fields &fields);
bool lex_int(const std::string &text, i64 low, i64 high, i64 &out);
bool lex_id(const std::string &text);
bool lex_keys(const Fields &fields, const std::vector<std::string> &required,
              const std::vector<std::string> &optional = {});

std::optional<Player> dom_make(const std::string &ident, int role, int pos, int res, int goal);
i64 dom_score(const Player &player, i64 target);
std::string dom_status(const Player &player, i64 target);
Advice dom_advise(const Player &player, i64 target);
Player dom_changed(const Player &player, int pos, int res, int goal);

class Registry {
public:
    void clear();
    const Player *find(const std::string &ident) const;
    bool add(const Player &player);
    void put(const Player &player);
    bool remove(const std::string &ident);
    std::vector<Player> values() const;
    i64 total_resources() const;
    int count() const;
private:
    std::map<std::string, Player> players_;
};

struct JournalRecord {
    std::string kind;
    bool has_before = false;
    bool has_after = false;
    Player before;
    Player after;
};

class Journal {
public:
    void clear();
    void log(const std::string &kind, const std::optional<Player> &before,
             const std::optional<Player> &after);
    int depth() const;
    int rollback(Registry &registry, int steps);
private:
    std::vector<JournalRecord> records_;
};

BoardResult srch_top_k(const std::vector<Player> &players, i64 target, int limit,
                       std::optional<int> role, i64 min_score);
Summary met_summarize(const BoardResult &board, i64 total_resources, i64 budget);
std::string met_header(int total, int shown, const Summary &summary);
std::vector<std::string> met_rows(const std::vector<Ranked> &ranked, i64 target);

class OperationEngine {
public:
    std::vector<std::string> init(const Fields &fields);
    std::vector<std::string> register_player(const Fields &fields);
    std::vector<std::string> update(const Fields &fields);
    std::vector<std::string> remove(const Fields &fields);
    std::vector<std::string> evaluate(const Fields &fields);
    std::vector<std::string> rollback(const Fields &fields);
    std::vector<std::string> leaderboard(const Fields &fields);
private:
    Registry registry_;
    Journal journal_;
    i64 budget_ = 0;
    i64 target_ = 0;
    bool active_ = false;
};

std::vector<std::string> ops_route(OperationEngine &engine, const std::string &command,
                                   const Fields &fields);

} // namespace engine
