#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int MAX_TARGETS = 64;
const int MAX_HISTORY = 128;
const int ACTIVE = 0;
const int NEUTRALIZED = 1;

struct Target {
    std::string id;
    int priority;
    int distance;
    int value;
    int status;
};

struct State {
    bool initialized;
    int wind;
    int visibility;
    int ammo;
    int alert;
    int score;
    int shots;
    int hits;
    int failed;
    std::vector<Target> targets;
};

struct History {
    std::vector<State> snapshots;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, int &out);
bool valid_identifier(const std::string &text);
bool within(int value, int low, int high);

State create_state();
void reset_state(State &state);
int find_target(const State &state, const std::string &target_id);
int add_target(State &state, const std::string &target_id, int priority,
               int distance, int value);
int active_count(const State &state);
int neutralized_count(const State &state);
int value_total(const State &state);
int active_value(const State &state);

void history_clear(History &history);
void history_record(History &history, const State &state);
int history_depth(const History &history);
bool history_restore(History &history, State &state, int steps);

bool parse_target_args(const std::vector<std::string> &args, Target &parsed,
                       std::string &error);
std::vector<std::string> command_init(const std::vector<std::string> &args,
                                      State &state, History &history);
std::vector<std::string> command_add(const std::vector<std::string> &args,
                                     State &state, History &history);
std::vector<std::string> command_update(const std::vector<std::string> &args,
                                        State &state, History &history);
std::vector<std::string> command_shot(const std::vector<std::string> &args,
                                      State &state, History &history);

int rank_score(const Target &target);
bool target_less(const Target &left, const Target &right);
std::vector<Target> rank_targets(std::vector<Target> targets, int limit);
std::string best_active_id(const State &state);

std::vector<std::string> command_query(const std::vector<std::string> &args,
                                       const State &state);
int median_distance(const std::vector<Target> &targets);
std::vector<std::string> command_stats(const std::vector<std::string> &args,
                                       const State &state);

#endif
