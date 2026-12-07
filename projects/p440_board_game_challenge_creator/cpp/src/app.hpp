#ifndef P440_APP_HPP
#define P440_APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Mission {
    std::string id;
    int points;
    int cost;
    int required;
};

struct Play {
    std::string pid;
    int raw;
    int bonus;
    int total;
    int extra;
    int mission_cost;
    int spend;
    int valid;
    std::vector<std::string> claims;
};

struct Challenge {
    std::string id;
    std::string name;
    int minp;
    int maxp;
    int difficulty;
    std::string mode;
    int target;
    int budget;
    std::map<std::string, Mission> missions;
    std::vector<std::string> mission_order;
    std::map<std::string, Play> plays;
    std::vector<std::string> play_order;
};

struct Action {
    std::string kind;
    std::string mid;
    std::string pid;
    int old_budget;
};

struct State {
    std::map<std::string, Challenge> challenges;
    std::map<std::string, std::vector<Action> > history;
};

struct ParseError {
    std::string code;
    ParseError(const std::string &value);
};

std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &text, int low, int high);
std::string parse_id(const std::string &text);
int parse_flag(const std::string &text);
std::vector<std::string> parse_claim_list(
    const std::string &text, const std::map<std::string, Mission> &known);
void need_count(const std::vector<std::string> &tokens, int count);

State make_state();
Challenge make_challenge(const std::string &cid, const std::string &name,
    int minp, int maxp, int difficulty, const std::string &mode,
    int target, int budget);
void put_challenge(State &state, const Challenge &challenge);
Challenge *find_challenge(State &state, const std::string &cid);
Challenge &require_challenge(State &state, const std::string &cid);
void put_mission(Challenge &challenge, const Mission &mission);
void put_play(Challenge &challenge, const Play &play);
void remove_challenge(State &state, const std::string &cid);
void remove_mission(Challenge &challenge, const std::string &mid);
void remove_play(Challenge &challenge, const std::string &pid);
int play_count(const Challenge &challenge);

void record_action(State &state, const std::string &cid, const Action &action);
bool has_history(State &state, const std::string &cid);
std::string undo_last(State &state, const std::string &cid);

std::vector<std::string> create_challenge(State &state,
    const std::vector<std::string> &tokens);
std::vector<std::string> add_mission(State &state,
    const std::vector<std::string> &tokens);
std::vector<std::string> set_limit(State &state,
    const std::vector<std::string> &tokens);
std::vector<std::string> add_play(State &state,
    const std::vector<std::string> &tokens);

std::string info_line(const Challenge &challenge);
std::vector<std::string> mission_lines(const Challenge &challenge, bool required_only);
std::string play_line(const Play &play);
std::vector<std::string> select_plays(const Challenge &challenge,
    const std::string &view);
std::vector<std::string> answer(const Challenge &challenge,
    const std::string &view);

bool compare_plays(const Play &left, const Play &right);
std::vector<Play> ordered_plays(const Challenge &challenge);
std::vector<std::string> rank_lines(const Challenge &challenge, int limit);

void collect_totals(const Challenge &challenge, int &total_score,
    int &total_spend, int &valid_count, int &best, int &worst);
std::vector<std::string> stats_lines(const Challenge &challenge);

#endif
