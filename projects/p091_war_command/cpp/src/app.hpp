#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Unit {
    std::string id;
    std::string type;
    std::string terr;
    long long count;
};

struct Terr {
    std::string name;
    long long defense;
    long long base;
    bool owned;
};

struct State {
    bool inited;
    long long gold;
    long long cap;
    std::vector<Unit> units;
    std::vector<Terr> terrs;
};

struct Game {
    State cur;
    std::vector<State> undo;
};

const int UNIT_CAP = 48;
const int MAX_UNDO = 32;
const long long MAX_INT_ARG = 1000000000LL;

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &token, long long &value);
bool parse_non_negative(const std::string &token, long long &value);
bool valid_id(const std::string &token);
bool known_type(const std::string &token, std::string &code);
std::string err_line(const std::string &code);

/* store.cpp */
State empty_state();
State new_state(long long gold, long long cap);
int find_unit(const State &state, const std::string &id);
Terr *find_terr(State &state, const std::string &name);
const Terr *find_terr(const State &state, const std::string &name);
long long unit_supply(const std::string &type);
long long unit_cost(const std::string &type);
long long unit_attack(const std::string &type);
long long supply_used(const State &state);
long long owned_count(const State &state);
void remove_unit(State &state, int index);

/* history.cpp */
void push_snapshot(Game &game);
int history_depth(const Game &game);
void clear_history(Game &game);
std::vector<std::string> undo_command(Game &game);

/* mutations.cpp */
std::vector<std::string> cmd_init(Game &game, long long gold, long long cap);
std::vector<std::string> cmd_recruit(Game &game, const std::string &id,
                                     const std::string &type,
                                     const std::string &count_token);
std::vector<std::string> cmd_deploy(Game &game, const std::string &id,
                                    const std::string &terr_name);
std::vector<std::string> cmd_attack(Game &game, const std::string &id,
                                    const std::string &terr_name);
std::vector<std::string> cmd_disband(Game &game, const std::string &id);

/* query.cpp */
std::vector<const Unit *> filter_units(const State &state, bool filtered,
                                       const std::string &terr_name);
const Unit *strongest(const State &state, bool filtered,
                      const std::string &terr_name);

/* ranking.cpp */
long long unit_power(const Unit &unit);
std::vector<std::string> rank_units(const State &state, long long limit,
                                    bool filtered, const std::string &terr_name);

/* analytics.cpp */
std::vector<std::string> stats_report(const State &state);

/* main.cpp */
std::vector<std::string> handle_command(Game &game,
                                        const std::vector<std::string> &tokens);
std::vector<std::string> run_transcript(const std::string &text);

#endif
