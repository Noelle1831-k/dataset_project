#ifndef TEAMMANAGER_COMMON_HPP
#define TEAMMANAGER_COMMON_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    Duplicate,
    WageCap,
    Budget,
    Empty,
    NotFound,
    NoHistory,
    NoInit,
    Syntax,
    Unknown
};

std::string status_code(Status status);

struct Command {
    std::string name;
    std::map<std::string, std::string> fields;

    bool has(const std::string &key) const;
    std::string get(const std::string &key,
                    const std::string &fallback = "") const;
    bool only(std::initializer_list<const char *> allowed) const;
    bool require(std::initializer_list<const char *> required) const;
};

bool is_blank(const std::string &line);
bool parse_command(const std::string &line, Command &command);
bool parse_integer(const std::string &text, i64 &value);
bool valid_identity(const std::string &text);
std::string upper_text(const std::string &text);
std::string lower_text(const std::string &text);
bool choose(const std::string &text,
            std::initializer_list<const char *> choices,
            std::string &chosen);

struct Player {
    std::string id;
    std::string role;
    i64 rating = 0;
    i64 wage = 0;
    i64 form = 0;
    i64 trainings = 0;
};

struct GameState {
    bool initialized = false;
    i64 budget = 0;
    i64 wageCap = 0;
    std::map<std::string, Player> players;
    i64 tick = 0;
    i64 points = 0;
    i64 wins = 0;
    i64 draws = 0;
    i64 losses = 0;
};

GameState clone_state(const GameState &state);
// Bounded validation helpers.
bool in_range(i64 value, i64 low, i64 high);
Player make_player(const std::string &id, const std::string &role,
                   i64 rating, i64 wage, i64 form);

struct MatchOutcome {
    std::string result;
    i64 reward = 0;
    i64 points = 0;
};

MatchOutcome match_outcome(i64 margin);

class Registry {
public:
    explicit Registry(std::map<std::string, Player> &store);
    bool add(const Player &player);
    Player *get(const std::string &id);
    const Player *find(const std::string &id) const;
    bool has(const std::string &id) const;
    std::vector<Player> all() const;
    std::size_t size() const;
    i64 total_wage() const;
    void clear();

private:
    std::map<std::string, Player> *store_;
};

struct JournalEntry {
    std::string label;
    GameState state;
};

class Journal {
public:
    void clear();
    void record(const std::string &label, const GameState &state);
    std::size_t length() const;
    Status rewind(i64 steps, GameState &restored);
    std::string last_label() const;

private:
    std::vector<JournalEntry> entries_;
};

class Engine {
public:
    Engine();
    Status init(const Command &command, std::vector<std::string> &lines);
    Status sign(const Command &command, std::vector<std::string> &lines);
    Status train(const Command &command, std::vector<std::string> &lines);
    Status match(const Command &command, std::vector<std::string> &lines);
    Status rollback(const Command &command, std::vector<std::string> &lines);
    const GameState &state() const;
    Journal &journal();

private:
    Status init_guard() const;
    Status integer_field(const Command &command, const std::string &key,
                         i64 &value) const;
    void reset_registry();

    GameState state_;
    Registry registry_;
    Journal journal_;
};

std::vector<Player> filter_players(const std::vector<Player> &players,
                                   const std::string &role, i64 minRating);
std::vector<Player> sort_players(const std::vector<Player> &players,
                                 const std::string &field,
                                 const std::string &order);
std::vector<Player> top_players(const std::vector<Player> &players, i64 limit);

struct Summary {
    i64 count = 0;
    i64 wage = 0;
    i64 avgRating = 0;
    i64 medianRating = 0;
    i64 maxRating = 0;
    i64 minRating = 0;
    i64 avgForm = 0;
};

Summary summarize(const std::vector<Player> &players);
Status build_report(const GameState &state, const Command &command,
                    std::vector<std::string> &lines);

}  // namespace engine

#endif
